#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ws2tcpip.h>
#include <winsock2.h>
#include <Windows.h>
#pragma comment(lib, "ws2_32.lib")

//변수
typedef struct
{
    int device_id;
    float temp;
    float volt;
    float curr;
    int run;

} Device;

//상태
typedef enum
{
	NORMAL, WARNING, DANGER, STOPPED
} Status;

//초기화
void init_device(Device *dev, int id)
{
    dev->device_id = id;
    dev->temp = 30.0f;
    dev->volt = 12.0f;
    dev->curr = 1.50f;
    dev->run = 1;
}

//가상 데이터(난수)
void update_device(Device* dev)
{
    dev->temp += (rand() % 21 - 10) / 10.0f;
    dev->volt += (rand() % 3 - 1) / 10.0f;
    dev->curr += (rand() % 21 - 10) / 100.0f;
}
/*
Temperature
위험 : 0도 이하 또는 70도 이상
경고 : 10도 이하 또는 50도 이상

Voltage
위험 : 10V 이하 또는 14V 이상
경고 : 11V 이하 또는 13V 이상

Current
위험 : 0.5A 이하 또는 5A 이상
경고 : 1A 이하 또는 3A 이상
*/
Status check_status(const Device* dev)
{
    //DANGER
    if (dev->temp >= 70.0f || dev->temp <= 0.0f)
        return DANGER;
    if (dev->volt >= 14.0f || dev->volt <= 10.0f)
        return DANGER;
    if (dev->curr >= 5.00f || dev->curr <= 0.50f)
        return DANGER;

    //WARNING
    if (dev->temp >= 50.0f || dev->temp <= 10.0f)
        return WARNING;
    if (dev->volt >= 13.0f || dev->volt <= 11.0f)
        return WARNING;
    if (dev->curr >= 3.00f || dev->curr <= 1.00f)
        return WARNING;

    //NORMAL
    return NORMAL;
}
const char* status_string(Status status)
{
    switch (status)
    {
    case DANGER:
        return "DANGER";
    case WARNING:
        return "WARNING";
    case NORMAL:
        return "NORMAL";
    case STOPPED:
        return "STOPPED";
    default:
        return "ERROR";

    }
}
/*****************************************서버********************************************/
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

int main(void)
{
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


    FILE* fp = NULL;
	
    if (fopen_s(&fp, "monitoring_log.log", "a") != 0)
	{
		printf("Failed to open log file.\n");
		closesocket(client_socket);
		closesocket(server_socket);
		WSACleanup();
		return 1;
	}
    Device device[5];
    Status status;
    srand((unsigned int)time(NULL));
    for (int i = 0; i < 5; i++)
    {
        init_device(&device[i],i+1);
    }
	char message[1024];

    while (device[0].run || device[1].run || device[2].run || device[3].run || device[4].run)
    {
        SYSTEMTIME st;
		GetLocalTime(&st);

        for (int i = 0; i < 5; i++)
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
            sprintf_s(message, sizeof(message), "| Device %d | Temperature: %5.1f C | Voltage: %5.1f V | Current: %5.2f A | Status: %-7s | \n"
                , device[i].device_id, device[i].temp, device[i].volt, device[i].curr, status_string(status));

			if (length < 0)
			{
				printf("Error formatting message for device %d\n", device[i].device_id);
				continue;
			}
			printf("%s", message);
			fprintf(fp, "%s", message);
			int send_result = send(client_socket, message, length, 0); // sizeof(message) 대신 length 

			// 메시지 전송 오류 처리
			if (send_result == SOCKET_ERROR)
			{
				printf("Failed to send message for device %d. Error: %d\n", device[i].device_id, WSAGetLastError());
				fclose(fp);
				closesocket(client_socket);
				closesocket(server_socket);
				WSACleanup();

                return 1;

			}
			// 로그 파일에 기록
			fprintf(fp, "[%04d-%02d-%02d %02d:%02d:%02d.%03d] | Device %d | Temperature: %5.1f C | Voltage: %5.1f V | Current: %5.2f A | Status: %-7s | \n"
				, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds
				, device[i].device_id, device[i].temp, device[i].volt, device[i].curr, status_string(status));

          
        }
        printf("\n");
        fflush(fp);
		send(client_socket, "\n", 1, 0); // 메시지 구분
        Sleep(1000);
    }

    fclose(fp);
    closesocket(client_socket);
    closesocket(server_socket);
    WSACleanup();
    return 0;
}