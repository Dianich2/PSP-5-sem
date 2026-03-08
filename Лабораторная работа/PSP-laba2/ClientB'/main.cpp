#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	WSADATA wsaData;
	SOCKET  cC;
	SOCKADDR_IN from;
	int ls = sizeof(from);

	try {
		if (WSAStartup(MAKEWORD(2, 0), &wsaData) != 0) {
			throw  SetErrorMsgText("WSAStartup:", WSAGetLastError());
		}

		if ((cC = socket(AF_INET, SOCK_DGRAM, NULL)) == INVALID_SOCKET) {
			throw  SetErrorMsgText("socket:", WSAGetLastError());
		}
		//std::string mess = "Hello";
		std::string mess = "ConcurrentServer";

		while (true) {

			if (GetServer((char*)mess.c_str(), cC, (SOCKADDR*)&from, &ls))
			{
				printf("GetServer exit successful\n");
				printf("Server IP: %s\n", inet_ntoa(from.sin_addr));
				printf("Server Port: %d\n\n", ntohs(from.sin_port));
			}
			else
			{
				printf("Error: GetServer exit with error\n\n");
			}
			Sleep(5000);
		}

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