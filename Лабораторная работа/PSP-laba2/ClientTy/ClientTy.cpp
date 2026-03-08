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

		int colMessage;
		printf("Введите количество подключений:\n");
		scanf("%d", &colMessage);

		for (int i = 0; i < colMessage; i++) {
			if ((cC = socket(AF_INET, SOCK_STREAM, NULL)) == INVALID_SOCKET) {
				throw  SetErrorMsgText("socket:", WSAGetLastError());
			}

			sockParms.sin_family = AF_INET;
			sockParms.sin_port = htons(2000);
			sockParms.sin_addr.s_addr = inet_addr("192.168.56.1");

			if ((connect(cC, (sockaddr*)&sockParms, sizeof(sockParms))) == SOCKET_ERROR) {
				throw  SetErrorMsgText("connect:", WSAGetLastError());
			}

			char ibuf[50],
			obuf[50],
			num[5];
			int  libuf = 0,
			lobuf = 0;

			//sprintf(obuf, "Hello from Client%d", i + 1);
			sprintf(obuf, "echo");
			//sprintf(obuf, "time");
			//sprintf(obuf, "rand");
			//sprintf(obuf, "test");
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
			strcpy(obuf, "\0");
			if ((lobuf = send(cC, obuf, strlen(obuf) + 1, NULL)) == SOCKET_ERROR) {
				throw  SetErrorMsgText("send:", WSAGetLastError());
			}

			if (closesocket(cC) == SOCKET_ERROR) {
				throw  SetErrorMsgText("closesocket:", WSAGetLastError());
			}
		}

		if (WSACleanup() == SOCKET_ERROR) {
			throw  SetErrorMsgText("WSACleanup:", WSAGetLastError());
		}

	}
	catch (std::string errMsg) {
		printf("\n%s\n", errMsg.c_str());
	}
}