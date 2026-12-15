#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // linux system
#include <sys/socket.h> //socket 라이브러리
#include <arpa/inet.h> // BSD ip

int main(int argc, const char* argv[])
{
    int socket_fd =0;
    struct sockaddr_in server_addr;
    char msg[BUFSIZ] = {0, };
    if (argc != 3)
    {
        printf ("%s\r\n", "./HELLO_CLIENT 127.0.0.1 port num");
        return 1;
    }
    socket_fd = socket(PF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1)
    {
        printf ("%s\r\n", "socket() error");
        return 1;
    }
    memset(&server_addr, 0, sizeof server_addr);
    server_addr.sin_family = AF_INET; // PF_INET 으로 사용해도 됨 IPv4로 사용
    server_addr.sin_addr.s_addr = inet_addr(argv[1]); // 127.0.0.1 <-을 알아서 자동으로 바꿔줌
    server_addr.sin_port = htons(atoi(argv[2])); // port num을 자동으로 바꿔줌 LE
    int connect_state = connect(socket_fd, (const struct sockaddr*)&server_addr, sizeof server_addr);
    if (connect_state == -1)
    {
        printf ("%s\r\n", "connect() error");
        return 1;
    }
    int msg_size = read(socket_fd, msg, sizeof msg -1);
    if (msg_size == -1)
    {
        printf ("%s\r\n", "read() error");
        close(socket_fd);
    }
    printf ("Message from SERVER : %s\r\n", msg);
    close(socket_fd);
    return 0;
}