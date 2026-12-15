#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // linux system
#include <sys/socket.h> //socket 라이브러리
#include <arpa/inet.h> // BSD ip
/* hellow server 만들기*/

int main(int argc, const char * argv[])
{
    int server_socket = 0;
    int client_socket = 0;
    struct sockaddr_in server_addr; // 서버 세팅
    struct sockaddr_in client_addr; // 접속한 클라이언트
    socklen_t client_addr_size = 0ul;
    const char msg[] = "OH... Hi... do you want a play? boy?";
    if (argc != 2)
    {
        printf ("%s\\r\n", "./HELLOW_SERVER port num");
        return 1;
    }
    server_socket = socket (PF_INET/*IPv4*/, SOCK_STREAM/*TCP*/, 0);
    if (server_socket == -1)
    {
        printf ("%s\r\n", "socket() error");
        return 1;
    }
    printf ("SERVER FD : %d\r\n", server_socket);
    memset(&server_addr, 0, sizeof server_addr);
    memset(&client_addr, 0, sizeof client_addr); // memset 을 이용한 초기화
    server_addr.sin_family = AF_INET; //IPv4, IPv6 선택, IPv4를 선택함
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY); // NETWORK (빅엔디안으로 변환해주세요.)
    server_addr.sin_port = htons (atoi(argv[1])); // 문자열 -> 숫자 -> 빅엔디안 변환
    
    // bind()
    int bind_state = bind(server_socket,
        (const struct sockaddr*)&server_addr,
        sizeof server_addr);
    if (bind_state == -1)
    {
        printf ("%s\r\n", "bind() error");
        return 1;
    }
    
    // listen()
    int listen_state = listen(server_socket, 5);
    if (listen_state == -1)
    {
        printf ("%s\r\n", "listen() error");
        return 1;
    }

    //accpt()
    client_addr_size = sizeof client_addr;
    client_socket = accept(server_socket, (struct sockaddr*)&client_addr, (socklen_t*)&client_addr);
    if (client_socket == -1)
    {
        printf ("%s\r\n", "accept() error");
        return 1;
    }
    printf ("CLIENT FD : %d\r\n", client_socket);
    
    write(client_socket, msg, sizeof msg); // kernel 함수
    close(client_socket);
    return 0;
}