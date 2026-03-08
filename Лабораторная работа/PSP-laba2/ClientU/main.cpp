#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	WSADATA wsaData;
	SOCKET  cC;
	SOCKADDR_IN to;
	SOCKADDR_IN from;
	try {
		if (WSAStartup(MAKEWORD(2, 0), &wsaData) != 0) {
			throw  SetErrorMsgText("WSAStartup:", WSAGetLastError());
		}

		if ((cC = socket(AF_INET, SOCK_DGRAM, NULL)) == INVALID_SOCKET) {
			throw  SetErrorMsgText("socket:", WSAGetLastError());
		}

		char bto[50];
		int lobuf = 0;
		to.sin_family = AF_INET;
		to.sin_port = htons(2000);
		//to.sin_addr.s_addr = inet_addr("127.0.0.1");
		to.sin_addr.s_addr = inet_addr("192.168.56.1");

		int colMessage = 0;
		printf("Введите количество сообщений:\n");
		scanf("%d", &colMessage);

		clock_t begin = clock();
		for (int i = 0; i < colMessage; i++) {
			//sprintf(bto, "Hello from Client%d", i + 1);
			sprintf(bto, "Hello");
			if ((lobuf = sendto(cC, bto, strlen(bto) + 1, NULL,
				(sockaddr*)&to, sizeof(to))) == SOCKET_ERROR) {
				throw  SetErrorMsgText("sendto:", WSAGetLastError());
			}

			char bfrom[50];
			int lc = sizeof(from);
			memset(&from, 0, lc);
			int  lb = 0;
			if ((lb = recvfrom(cC, bfrom, sizeof(bfrom), NULL,
				(sockaddr*)&from, &lc)) == SOCKET_ERROR) {
				throw  SetErrorMsgText("recv:", WSAGetLastError());
			}
			printf("Message from ServerU: %s\n", bfrom);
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