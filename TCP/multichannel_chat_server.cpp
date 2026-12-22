#include <iostream>
#include <thread>
#include <arpa/inet.h>
#include <mutex>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>
#include <format>
#include <print>
#include <optional>
#include <csignal>


std::vector<int> client_fds; // 클라이언트 fd 저장
std::mutex client_fds_mutex; // mutex 키
constexpr std::uint32_t MAN_MESSAGE_SIZE = 1024U;

bool send_all(int fd, const void* buffer, std::size_t length)
{
    const auto* ptr = static_cast<const char*>(buffer);
    std::size_t total_send = 0;
    while (total_send < length)
    {
        ssize_t bytes = send(fd,ptr + total_send, length - total_send, 0);
        if (bytes <= 0) return false;
        total_send += static_cast <std::size_t>(bytes);
    }
    return true;
}
bool send_varable_message(int fd, const std::string&message)
{
    std::uint32_t net_length = htonl(static_cast<std::uint32_t>(message.size()));

    if(not send_all(fd, &net_length, sizeof net_length))
    {
        return false;
    }
    if (not message.empty() and not send_all(fd, message.data(), message.size()))
    {
        return false;
    }
    return true;
}


void broadcast_message(int senders, const std::string & message)
{
    std::scoped_lock lock(client_fds_mutex);
    for (int fd : client_fds)
    {
        if (fd != senders)
        {
            send_variable_message(fd, message);
        }
    }
}

std::string recv_variable_message(int client_fd)
{
    std::string message;
    return message;
}

bool recv_all(int fd, void* buffer, std::size_t length)
{
    auto* ptr = static_cast<char*>(buffer);
    std::size_t total_received = 0;
    while (total_received < length)
    {
        ssize_t bytes = recv(fd, ptr + total_received, length - total_received, 0);
        if (bytes <= 0) return false;
        total_received += static_cast<std::size_t>(bytes);
    }
    return true;
}

std::optional<std::string> recv_variable_message(int client_fd)
{
    std::unit32_t net_length = 0;
    if (not recv_all (client_fd, &net_length, sizeof net_length))
    {
        return std::nullopt;
    }
    std::uint32_t length = ntohl(net_length);
    if (length > MAX_MESSAGE_SIZE)
    {
        std::cerr << " [Error] 메세지 크기 초과 (fd :" << client_fd << ", length: " << length << "bytes)\n";
        return std::nullopt;
    }
    std::string message(length, '\0');
    if (length > 0 and not recv_all(client_fd, message.data(), length))
    {
        return std::nullopt;
    }
    return message;
}

void handle_client(int client_fd)
{
    std::cout << "클라이언트 접속" << client_fd << "\r\n";
    for (;;)
    {
        auto recevied = recv_variable_message(client_fd);
        if (not received.value()) break;
        std::string chat_message = std::format("[Client {}]  :  {}", client_fd, *recevied);
        std::cout << chat_message << "\r\n";
        broadcast_message(client_fd, chat_message);
    }
    {
        std::scoped_lock lock(client_fds_mutex);
        std::erase(client_fds, client_fd);
        std::cout << "클라이언트 퇴장 : " << client_fd << "\r\n";
        std::cout << "현재 접속자 수 : " << client_fds.size() << "\r\n";
    }
    close(client_fd);
}


int main (int argc, const char *argv[])
{
    if(argc != 2)
    {
        std::cout << "Chat Server 7777" << "\n";
        return EXIT_FAILURE;
    }
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1)
    {
        ::perror("socket failed");
        return EXIT_FAILURE;
    }
    // 서버 재시작시 재 사용 가능하게 만들기

    int option = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &option, sizeof option) == -1)
    {
        perror("setsockopt error");
        close(server_fd);
        return EXIT_FAILURE;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    const int pasrsed = std::stoi(argv[1]);
    uint16_t port = static_cast<uint16_t> (pasrsed);
    address.sin_port = htons(port);

    if ((bind(server_fd, reinterpret_cast<const sockaddr*>(&address), sizeof address)) < 0)
    {
        perror("bind error");
        close(server_fd);
        return EXIT_FAILURE;
    }
    if ((listen(server_fd, SOMAXCONN)) == -1)
    {
        perror("listen error");
        close(server_fd);
        return EXIT_FAILURE;
    }
    std:: cout << "Chat server is listen on port" << port << "\r\n";
    for (;;)
    {
        sockaddr_in client_addr{};
        socklen_t client_length = sizeof client_addr;
        int client_fd = accept(server_fd, reinterpret_cast<sockaddr*>(&client_addr), &client_length);
        if (client_fd == -1)
        {
            perror("accept error");
            continue;
        }
        {
            std::scoped_lock lock(client_fds_mutex);
            ::client_fds.push_back(client_fd);
            // std::unique_lock unlock(client_fds_mutex);
            std::cout << "[Server] 새 클라이언트 등록 : " << client_fd << "(현재 접속자 수 : " << client_fds.size() << ")\r\n";
        }
        std::jthread(handle_client, client_fd).datach();
    }
    close(server_fd);
    return 0;
}