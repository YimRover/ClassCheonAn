#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <thread>

int main()
{
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        std::cerr << "Winsock initialization failed\n";
        return 1;
    }

    std::jthread worker([]()
    {
        std::cout << "C++20 Thread OK\n";
    });

    worker.join();

    std::cout << "Winsock OK\n";

    WSACleanup();

    return 0;
}