#include <stdio.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    SOCKET s;
    struct sockaddr_in server;
    char *message = "Hello by C!";
    char server_reply[2000];

    WSAStartup(MAKEWORD(2,2), &wsa);
    s = socket(AF_INET, SOCK_STREAM, 0);
    
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    if (connect(s, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Ошибка подключения\n");
        return 1;
    }

    send(s, message, strlen(message), 0);
    recv(s, server_reply, 2000, 0);
    printf("Ответ сервера: %s\n", server_reply);
    
    closesocket(s);
    WSACleanup();
    return 0;
}