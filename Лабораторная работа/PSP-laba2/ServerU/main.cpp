#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	WSADATA wsaData;
	SOCKET  sS;
	SOCKADDR_IN sockParms;
	SOCKADDR_IN from;
	try {
		if (WSAStartup(MAKEWORD(2, 0), &wsaData) != 0) {
			throw  SetErrorMsgText("WSAStartup:", WSAGetLastError());
		}

		if ((sS = socket(AF_INET, SOCK_DGRAM, NULL)) == INVALID_SOCKET) {
			throw  SetErrorMsgText("socket:", WSAGetLastError());
		}

		sockParms.sin_family = AF_INET;
		sockParms.sin_port = htons(2000);
		sockParms.sin_addr.s_addr = INADDR_ANY;

		if (bind(sS, (LPSOCKADDR)&sockParms, sizeof(sockParms)) == SOCKET_ERROR) {
			throw  SetErrorMsgText("bind:", WSAGetLastError());
		}

		int i = 1;

		while (true) {

			int lc = sizeof(from);
			memset(&from, 0, lc);
			char ibuf[50];
			int  lb = 0;

			if ((lb = recvfrom(sS, ibuf, sizeof(ibuf), NULL,
				(sockaddr*)&from, &lc)) == SOCKET_ERROR) {
				throw  SetErrorMsgText("recv:", WSAGetLastError());
			}
			ibuf[lb] = '\0';
			Sleep(1000);
			printf("Message from ClientU ¹%d: %s\n", i++, ibuf);

			int lobuf = 0;

			if ((lobuf = sendto(sS, ibuf, lb, NULL,
				(sockaddr*)&from, sizeof(from))) == SOCKET_ERROR) {
				throw  SetErrorMsgText("sendto:", WSAGetLastError());
			}

		}


		if (closesocket(sS) == SOCKET_ERROR) {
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