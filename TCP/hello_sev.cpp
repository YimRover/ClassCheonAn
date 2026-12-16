#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h> // linux system
#include <sys/socket.h> //socket 라이브러리
#include <arpa/inet.h> // BSD ip
#include <iostream>

const int PORT = 7777;
const int BUFFER_SIZE = 1024;

int main ()
{
    int server_fd {0};
    int client_fd {0};
    sockaddr_in sock_addr;
    int sock_addr_size = sizeof sock_addr;
    const char * message = "Message : Hi!!";

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0))== -1)
    {
        ::perror("socket error");
        exit(EXIT_FAILURE); // kernel 함수
    }
    sock_addr.sin_family = AF_INET;
    sock_addr.sin_addr.s_addr = INADDR_ANY;
    sock_addr.sin_port = htons (PORT);

    //TIME WAIT : NOPE
    int on = 1; // SO_REUSEADDR : ON  주소를 다시 바로 사용
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&on), sizeof on);
    if(bind(server_fd, reinterpret_cast<const sockaddr*>(&sock_addr), sock_addr_size) == -1)
    {
        ::perror ("bind error");
        return(EXIT_FAILURE);
    }

    if(listen(server_fd, 5) == -1)
    {
        ::perror ("listen error");
        return(EXIT_FAILURE);
    }
    std::cout << "Server is listening on PORT" << "\n";
    if ((client_fd = accept(server_fd,
        reinterpret_cast<sockaddr*>(&sock_addr),
        reinterpret_cast<socklen_t*>(&sock_addr_size))) == -1)
    {
        ::perror ("accept error");
        return EXIT_FAILURE;
    }

    send(client_fd, message, strlen(message), 0);
    std::cout << "Send Message to client" << "\n";

    close(client_fd);
    close(server_fd);

    return 0;
}
