#define WIN32_LEAN_AND_MEAN

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <WinSock2.h>
#include <Windows.h>
#include "device.h"
#include "server.h"
#include "log.h"

int main(void)
{
    int device_count;
	printf("Enter the number of devices: ");
    scanf_s("%d", &device_count);

	/******************서버 초기화, 클라이언트 연결 대기********************/
	SOCKET server_socket = init_server();
	if (server_socket == INVALID_SOCKET)
	{
		return 1;
	}
	SOCKET client_socket = INVALID_SOCKET;
	printf("Waiting for client connection...\n");

	client_socket = accept(server_socket, NULL, NULL);
	if (client_socket == INVALID_SOCKET)
	{
		printf("Client connection failed.\n");
		closesocket(server_socket);
		WSACleanup();
		return 1;
	}
	printf("Client connected.\n");

	// 로그 파일 열기
    FILE* fp = open_log();

    if (fp == NULL)
    {
        closesocket(client_socket);
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

	Device* device = (Device*)malloc(sizeof(Device) * device_count);
	if (device == NULL)
	{
		printf("Memory allocation failed for devices.\n");
		fclose(fp);
		closesocket(client_socket);
		closesocket(server_socket);
		WSACleanup();
		return 1;
	}
    Status status;
    srand((unsigned int)time(NULL));
    for (int i = 0; i < device_count; i++)
    {
        init_device(&device[i],i+1);
    }
	char message[1024];

    while (is_device_running(device, device_count))
    {
        SYSTEMTIME st;
		GetLocalTime(&st);

        for (int i = 0; i < device_count; i++)
        {
            if (device[i].run)
            {
                update_device(&device[i]);
                status = check_status(&device[i]);
                if (status == DANGER)
                {
                    device[i].run = 0;
                }
              
            }
            else
            {
				status = STOPPED;
            }
			// 메시지 포맷팅
            int length =
            sprintf_s(message, sizeof(message), "| Device %4d | Temperature: %5.1f C | Voltage: %5.1f V | Current: %5.2f A | Status: %-7s | \n"
                , device[i].device_id, device[i].temp, device[i].volt, device[i].curr, status_string(status));

			if (length < 0)
			{
				printf("Error formatting message for device %d\n", device[i].device_id);
				continue;
			}
			printf("%s", message);
			
			int send_result = send(client_socket, message, length, 0); // sizeof(message) 대신 length 

			// 메시지 전송 오류 처리
			if (send_result == SOCKET_ERROR)
			{
				printf("Failed to send message for device %d. Error: %d\n", device[i].device_id, WSAGetLastError());
				free(device);
				fclose(fp);
				closesocket(client_socket);
				closesocket(server_socket);
				WSACleanup();

                return 1;

			}
            // 로그 파일에 기록
            write_log(fp, &device[i], status, &st);

          
        }
        printf("\n");
        fflush(fp);
		send(client_socket, "\n", 1, 0); // 메시지 구분
        Sleep(1000);
    }

	free(device);
    fclose(fp);
    closesocket(client_socket);
    closesocket(server_socket);
    WSACleanup();
    return 0;
}