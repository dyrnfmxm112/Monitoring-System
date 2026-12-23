#include <stdio.h>
#include <WinSock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

int main(void)
{
	WSADATA wsa;
	SOCKET client_socket;
	struct sockaddr_in server_addr = { 0 };
	// WinSock 초기화
	int result = WSAStartup(MAKEWORD(2, 2), &wsa);
	if (result != 0)
	{
		printf("WSAStartup failed: %d\n", result);
		return 1;
	}
	// 소켓 생성
	client_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (client_socket == INVALID_SOCKET)
	{
		printf("Socket creation failed: %d\n", WSAGetLastError());
		WSACleanup();
		return 1;
	}

	// 서버 주소 설정
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(12345);
	server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

	// 서버에 연결
	if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR)
	{
		printf("Connection failed: %d\n", WSAGetLastError());
		closesocket(client_socket);
		WSACleanup();
		return 1;
	}

	printf("Connected to server.\n");

	// 서버로부터 데이터 수신
	char buffer[1024];

	while (1)
	{
		int recv_result = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
		if (recv_result == SOCKET_ERROR)
		{
			printf("Receive failed: %d\n", WSAGetLastError());
			break;
		}
		else if (recv_result == 0)
		{
			printf("Connection closed by server.\n");
			break;
		}
		buffer[recv_result] = '\0';
		printf("%s", buffer);
	}


	closesocket(client_socket);
	WSACleanup();
	return 0;

}