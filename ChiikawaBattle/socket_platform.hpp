#pragma once

// OS별 소켓 API 차이를 이 파일에서만 처리한다.
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
using socket_t = SOCKET;
using socket_length_t = int;
constexpr socket_t INVALID_FD = INVALID_SOCKET;
#else
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/time.h>
#include <unistd.h>
#include <csignal>
using socket_t = int;
using socket_length_t = socklen_t;
constexpr socket_t INVALID_FD = -1;
#endif

#include <algorithm>
#include <cerrno>
#include <climits>
#include <cstddef>
#include <cstdio>

inline bool init_socket()
{
#ifdef _WIN32
    WSADATA wsa{};
    const int error = WSAStartup(MAKEWORD(2, 2), &wsa);
    if (error != 0)
        std::fprintf(stderr, "WSAStartup failed (%d)\n", error);
    return error == 0;
#else
    return std::signal(SIGPIPE, SIG_IGN) != SIG_ERR;
#endif
}

inline void cleanup_socket()
{
#ifdef _WIN32
    WSACleanup();
#endif
}

inline void close_socket(socket_t fd)
{
#ifdef _WIN32
    closesocket(fd);
#else
    close(fd);
#endif
}

inline void shutdown_socket(socket_t fd)
{
#ifdef _WIN32
    shutdown(fd, SD_BOTH);
#else
    shutdown(fd, SHUT_RDWR);
#endif
}

inline void print_socket_error(const char* context)
{
#ifdef _WIN32
    const int error = WSAGetLastError();
    std::fprintf(stderr, "%s (Winsock error: %d)\n", context, error);
#else
    std::perror(context);
#endif
}

inline bool socket_interrupted()
{
#ifdef _WIN32
    return WSAGetLastError() == WSAEINTR;
#else
    return errno == EINTR;
#endif
}

// Windows에서는 DWORD(밀리초), Linux에서는 timeval(초/마이크로초).
inline bool set_send_timeout(socket_t fd, unsigned milliseconds)
{
#ifdef _WIN32
    DWORD timeout = milliseconds;
    return setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO,
                      reinterpret_cast<const char*>(&timeout), sizeof timeout) == 0;
#else
    timeval timeout{};
    timeout.tv_sec = milliseconds / 1000;
    timeout.tv_usec = (milliseconds % 1000) * 1000;
    return setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof timeout) == 0;
#endif
}

inline bool configure_listen_socket(socket_t fd)
{
    int option = 1;
#ifdef _WIN32
    // WinSock SO_REUSEADDR는 다른 프로세스의 중복 바인딩을 허용할 수 있다.
    return setsockopt(fd, SOL_SOCKET, SO_EXCLUSIVEADDRUSE,
                      reinterpret_cast<const char*>(&option), sizeof option) == 0;
#else
    return setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &option, sizeof option) == 0;
#endif
}

inline bool set_tcp_nodelay(socket_t fd)
{
    int option = 1;
#ifdef _WIN32
    return setsockopt(fd, IPPROTO_TCP, TCP_NODELAY,
                      reinterpret_cast<const char*>(&option), sizeof option) == 0;
#else
    return setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &option, sizeof option) == 0;
#endif
}

// send/recv의 길이 및 반환형을 통일한다. Windows는 int 길이를 받는다.
inline std::ptrdiff_t socket_send(socket_t fd, const char* data, std::size_t size)
{
    const int chunk = static_cast<int>(std::min(size, static_cast<std::size_t>(INT_MAX)));
    return send(fd, data, chunk, 0);
}

inline std::ptrdiff_t socket_recv(socket_t fd, char* data, std::size_t size)
{
    const int chunk = static_cast<int>(std::min(size, static_cast<std::size_t>(INT_MAX)));
    return recv(fd, data, chunk, 0);
}

// Ctrl+C 종료를 주기적으로 확인할 수 있도록 accept 전에 select 사용.
inline int wait_for_connection(socket_t fd)
{
    fd_set readable;
    FD_ZERO(&readable);
    FD_SET(fd, &readable);
    timeval timeout{};
    timeout.tv_usec = 200000;
#ifdef _WIN32
    return select(0, &readable, nullptr, nullptr, &timeout);
#else
    return select(fd + 1, &readable, nullptr, nullptr, &timeout);
#endif
}
