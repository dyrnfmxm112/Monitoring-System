#include <stdio.h>
#include "server.h"
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

/// 서버 초기화 및 클라이언트 연결 대기
SOCKET init_server(void)
{
    WSADATA wsa;

    int result = WSAStartup(MAKEWORD(2, 2), &wsa);

    if (result != 0)
    {
        printf("WSAStartup failed: %d\n", result);
        return INVALID_SOCKET;
    }

    SOCKET server_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    // 소켓 생성 오류 처리
    if (server_socket == INVALID_SOCKET)
    {
        printf("Socket creation failed: %d\n", WSAGetLastError());
        WSACleanup();
        return INVALID_SOCKET;
    }

    struct sockaddr_in server_addr = { 0 };

    // 서버 주소 설정
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(12345);
    server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR)
    {
        printf("Bind failed: %d\n", WSAGetLastError());
        closesocket(server_socket);
        WSACleanup();
        return INVALID_SOCKET;
    }

	// 연결 대기
    if (listen(server_socket, SOMAXCONN) == SOCKET_ERROR)
    {
        printf("Listen failed: %d\n", WSAGetLastError());
        closesocket(server_socket);
        WSACleanup();
        return INVALID_SOCKET;
    }

    printf("Server is listening...\n");

    return server_socket;
}