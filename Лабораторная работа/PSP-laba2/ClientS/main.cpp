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
		std::string mess = "Hello";
		std::string name = "DESKTOP-MD31BP6";

		while (true) {

			if (GetServerByName((char*)name.c_str(), (char*)mess.c_str(), (SOCKADDR*)&from, &ls))
			{
				printf("GetServerByName exit successful\n");
				printf("Server IP: %s\n", inet_ntoa(from.sin_addr));
				printf("Server Port: %d\n\n", ntohs(from.sin_port));
			}
			else
			{
				printf("Error: GetServerByName exit with error\n\n");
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