#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	WSADATA wsaData;
	SOCKET  cC;
	SOCKADDR_IN sockParms;
	try {
		if (WSAStartup(MAKEWORD(2, 0), &wsaData) != 0) {
			throw  SetErrorMsgText("WSAStartup:", WSAGetLastError());
		}

		if ((cC = socket(AF_INET, SOCK_STREAM, NULL)) == INVALID_SOCKET) {
			throw  SetErrorMsgText("socket:", WSAGetLastError());
		}
			
		sockParms.sin_family = AF_INET;
		sockParms.sin_port = htons(2000);
		//sockParms.sin_addr.s_addr = inet_addr("127.0.0.1");
		sockParms.sin_addr.s_addr = inet_addr("192.168.56.1");

		// задание 12
		//sockParms.sin_addr.s_addr = inet_addr("192.168.56.102");

		if ((connect(cC, (sockaddr*)&sockParms, sizeof(sockParms))) == SOCKET_ERROR) {
			throw  SetErrorMsgText("connect:", WSAGetLastError());
		}
			
		// задание 12
		/*char ibuf[50],
			obuf[50] = "Hello from Client";
		int  libuf = 0,
			lobuf = 0;

		if ((lobuf = send(cC, obuf, strlen(obuf) + 1, NULL)) == SOCKET_ERROR) {
			throw  SetErrorMsgText("send:", WSAGetLastError());
		}*/

		// задание 13
	/*	char ibuf[50],
			obuf[50],
			num[5];
		int  libuf = 0,
			lobuf = 0;

		int colMessage = 1000;

		for (int i = 0; i < colMessage; i++) {
			sprintf(obuf, "Hello from Client%d", i + 1);
			if ((lobuf = send(cC, obuf, strlen(obuf) + 1, NULL)) == SOCKET_ERROR) {
				throw  SetErrorMsgText("send:", WSAGetLastError());
			}
			Sleep(10);
		}

		strcpy(obuf, "\0");
    if ((lobuf = send(cC, obuf, strlen(obuf) + 1, NULL)) == SOCKET_ERROR) {
        throw  SetErrorMsgText("send:", WSAGetLastError());
    }
		*/


		// задание 14
			char ibuf[50],
			obuf[50],
			num[5];
		int  libuf = 0,
			lobuf = 0;

		int colMessage;
		printf("Введите количество сообщений:\n");
		scanf("%d", &colMessage);

		clock_t begin = clock();

		for (int i = 0; i < colMessage; i++) {
			//sprintf(obuf, "Hello from Client%d", i + 1);
			//sprintf(obuf, "echo");
			//sprintf(obuf, "time");
			//sprintf(obuf, "rand");
			sprintf(obuf, "test");
			if ((lobuf = send(cC, obuf, strlen(obuf) + 1, NULL)) == SOCKET_ERROR) {
				throw  SetErrorMsgText("send:", WSAGetLastError());
			}
			printf("Send service name\n");
			recv(cC, ibuf, sizeof(ibuf), 0);
			printf("Received message: %s\n", ibuf);
			sprintf(obuf, "Test");
			//sprintf(obuf, "time");
			//sprintf(obuf, "rand");
			if ((lobuf = send(cC, obuf, strlen(obuf) + 1, NULL)) == SOCKET_ERROR) {
				throw  SetErrorMsgText("send:", WSAGetLastError());
			}
			printf("Send message\n");
			if ((libuf = recv(cC, ibuf, sizeof(ibuf), NULL)) == SOCKET_ERROR) {
				throw SetErrorMsgText("recv:", WSAGetLastError());
			}
			
			printf("Message from Server №%d: %s\n", i + 1, ibuf);
		}

		strcpy(obuf, "\0");
		if ((lobuf = send(cC, obuf, strlen(obuf) + 1, NULL)) == SOCKET_ERROR) {
			throw  SetErrorMsgText("send:", WSAGetLastError());
		}

		clock_t end = clock();

		double time = (double)(end - begin) / CLOCKS_PER_SEC;

		printf("Время обмена %d сообщениями: %.3f секунд\n", colMessage, time);

		if (closesocket(cC) == SOCKET_ERROR) {
			throw  SetErrorMsgText("closesocket:", WSAGetLastError());
		}

		if (WSACleanup() == SOCKET_ERROR) {
			throw  SetErrorMsgText("WSACleanup:", WSAGetLastError());
		}

	}
	catch (std::string errMsg) {
		printf("\n%s\n", errMsg.c_str());
	}
}