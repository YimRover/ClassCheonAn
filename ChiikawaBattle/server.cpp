#include "socket_platform.hpp"

#include <array>
#include <atomic>
#include <charconv>
#include <csignal>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <cstring>
#include <iostream>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

// 교수님 예제의 TCP relay 구조와 길이 헤더 규격 유지.
constexpr std::uint32_t MAX_MESSAGE_SIZE = 1024U * 1024U;
constexpr std::size_t MAX_CLIENTS = 2;

std::vector<socket_t> client_fds;
std::mutex client_fds_mutex;
std::atomic<bool> stopping{false};
static_assert(std::atomic<bool>::is_always_lock_free);

void request_stop(int)
{
    stopping.store(true, std::memory_order_relaxed);
}

// 시작에 성공하면 main 종료 시 자동으로 소켓 라이브러리를 정리한다.
struct SocketRuntime
{
    bool ready = init_socket();
    ~SocketRuntime() { if (ready) cleanup_socket(); }
};

bool send_all(socket_t fd, const void* buffer, std::size_t length)
{
    const auto* ptr = static_cast<const char*>(buffer);
    std::size_t total = 0;
    while (total < length)
    {
        const auto bytes = socket_send(fd, ptr + total, length - total);
        if (bytes < 0 && socket_interrupted()) continue;
        if (bytes <= 0) return false;
        total += static_cast<std::size_t>(bytes);
    }
    return true;
}

bool recv_all(socket_t fd, void* buffer, std::size_t length)
{
    auto* ptr = static_cast<char*>(buffer);
    std::size_t total = 0;
    while (total < length)
    {
        const auto bytes = socket_recv(fd, ptr + total, length - total);
        if (bytes < 0 && socket_interrupted()) continue;
        if (bytes <= 0) return false;
        total += static_cast<std::size_t>(bytes);
    }
    return true;
}

bool send_variable_message(socket_t fd, const std::string& message)
{
    if (message.size() > MAX_MESSAGE_SIZE) return false;

    const std::uint32_t net_length =
        htonl(static_cast<std::uint32_t>(message.size()));
    return send_all(fd, &net_length, sizeof net_length) &&
           send_all(fd, message.data(), message.size());
}

std::optional<std::string> recv_variable_message(socket_t fd)
{
    std::uint32_t net_length = 0;
    if (!recv_all(fd, &net_length, sizeof net_length)) return std::nullopt;

    const std::uint32_t length = ntohl(net_length);
    if (length > MAX_MESSAGE_SIZE)
    {
        std::cerr << "[Error] Message too large: " << length << " bytes\n";
        return std::nullopt;
    }

    std::string message(length, '\0');
    if (!recv_all(fd, message.data(), length)) return std::nullopt;
    return message;
}

void broadcast_message(socket_t sender, const std::string& message)
{
    // 연결 목록과 메시지 단위 송신을 보호한다.
    std::scoped_lock lock(client_fds_mutex);
    for (socket_t fd : client_fds)
    {
        if (fd != sender && !send_variable_message(fd, message))
            shutdown_socket(fd);
    }
}

void handle_client(socket_t client_fd, std::atomic<bool>& finished)
{
    try
    {
        while (!stopping.load(std::memory_order_relaxed))
        {
            auto received = recv_variable_message(client_fd);
            if (!received.has_value()) break;
            broadcast_message(client_fd, *received);
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << "[Error] Client handler: " << error.what() << '\n';
    }

    {
        std::scoped_lock lock(client_fds_mutex);
        std::erase(client_fds, client_fd);
        shutdown_socket(client_fd);
        close_socket(client_fd);
        std::cout << "[Server] Client disconnected: " << client_fd
                  << " (connected: " << client_fds.size() << ")\n";
        finished.store(true, std::memory_order_release);
    }
}

// 분리된 스레드 대신 최대 2개의 작업 슬롯을 재사용한다.
// 종료 시 모든 스레드를 join하고 나서 WSACleanup을 호출할 수 있다.
struct Worker
{
    std::atomic<bool> finished{true};
    std::jthread thread;
};

int main(int argc, const char* argv[])
{
    std::cout << std::unitbuf;
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <port> (example: 9190)\n";
        return EXIT_FAILURE;
    }

    std::uint16_t port = 0;
    const char* last = argv[1] + std::strlen(argv[1]);
    const auto [ptr, ec] = std::from_chars(argv[1], last, port);
    if (ec != std::errc{} || ptr != last || port == 0)
    {
        std::cerr << "Invalid port (1-65535): " << argv[1] << '\n';
        return EXIT_FAILURE;
    }

    SocketRuntime runtime;
    if (!runtime.ready) return EXIT_FAILURE;

    std::signal(SIGINT, request_stop);
    std::signal(SIGTERM, request_stop);

    const socket_t server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_fd == INVALID_FD)
    {
        print_socket_error("socket failed");
        return EXIT_FAILURE;
    }
    if (!configure_listen_socket(server_fd))
    {
        print_socket_error("listen socket option failed");
        close_socket(server_fd);
        return EXIT_FAILURE;
    }

#ifndef _WIN32
    // select의 fd_set 범위 밖에서 FD_SET을 호출하면 안 된다.
    if (server_fd >= FD_SETSIZE)
    {
        std::cerr << "Listening socket exceeds FD_SETSIZE\n";
        close_socket(server_fd);
        return EXIT_FAILURE;
    }
#endif

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(port);

    if (bind(server_fd, reinterpret_cast<const sockaddr*>(&address),
             sizeof address) != 0)
    {
        print_socket_error("bind failed");
        close_socket(server_fd);
        return EXIT_FAILURE;
    }
    if (listen(server_fd, SOMAXCONN) != 0)
    {
        print_socket_error("listen failed");
        close_socket(server_fd);
        return EXIT_FAILURE;
    }

    client_fds.reserve(MAX_CLIENTS);
    std::array<Worker, MAX_CLIENTS> workers{};
    std::cout << "[Server] Listening on port " << port << " (max 2 clients)\n";
    int result = EXIT_SUCCESS;

    while (!stopping.load(std::memory_order_relaxed))
    {
        const int ready = wait_for_connection(server_fd);
        if (ready == 0) continue;
        if (ready < 0)
        {
            if (socket_interrupted()) continue;
            print_socket_error("select failed");
            result = EXIT_FAILURE;
            break;
        }
        if (stopping.load(std::memory_order_relaxed)) break;

        sockaddr_in client_addr{};
        socket_length_t client_length = sizeof client_addr;
        const socket_t client_fd = accept(
            server_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_length);

        if (client_fd == INVALID_FD)
        {
            if (!socket_interrupted()) print_socket_error("accept failed");
            continue;
        }

        // 타임아웃 설정 실패 시 느린 클라이언트가 전체 relay를 막지 않도록 거절한다.
        if (!set_send_timeout(client_fd, 1000))
        {
            print_socket_error("SO_SNDTIMEO failed");
            close_socket(client_fd);
            continue;
        }
        if (!set_tcp_nodelay(client_fd))
            print_socket_error("TCP_NODELAY failed");

        Worker* worker = nullptr;
        {
            std::scoped_lock lock(client_fds_mutex);
            for (auto& slot : workers)
            {
                if (slot.finished.load(std::memory_order_acquire))
                {
                    worker = &slot;
                    break;
                }
            }
            if (client_fds.size() >= MAX_CLIENTS || worker == nullptr)
            {
                std::cout << "[Server] Full: connection rejected\n";
                close_socket(client_fd);
                continue;
            }
            client_fds.push_back(client_fd);
            std::cout << "[Server] Client connected: " << client_fd
                      << " (connected: " << client_fds.size() << ")\n";
        }

        if (worker->thread.joinable()) worker->thread.join();
        worker->finished.store(false, std::memory_order_relaxed);
        try
        {
            worker->thread = std::jthread([client_fd, worker]
            {
                handle_client(client_fd, worker->finished);
            });
        }
        catch (const std::exception& error)
        {
            std::scoped_lock lock(client_fds_mutex);
            std::erase(client_fds, client_fd);
            close_socket(client_fd);
            worker->finished.store(true, std::memory_order_release);
            std::cerr << "[Error] Could not create client thread: " << error.what() << '\n';
        }
    }

    stopping.store(true, std::memory_order_relaxed);
    close_socket(server_fd);
    {
        std::scoped_lock lock(client_fds_mutex);
        for (socket_t fd : client_fds) shutdown_socket(fd);
    }
    // mutex를 해제한 뒤 join해야 handle_client가 목록을 정리할 수 있다.
    for (auto& worker : workers)
        if (worker.thread.joinable()) worker.thread.join();

    std::cout << "[Server] Stopped.\n";
    return result;
}
