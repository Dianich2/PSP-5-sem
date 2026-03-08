#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	WSADATA wsaData;
	SOCKET  sS;
	SOCKET  buf;
	SOCKADDR_IN sockParms;
	SOCKADDR_IN clnt;
	memset(&clnt, 0, sizeof(clnt));
	int lclnt = sizeof(clnt);

	try {
		if (WSAStartup(MAKEWORD(2, 0), &wsaData) != 0) {
			throw  SetErrorMsgText("WSAStartup:", WSAGetLastError());
		}

		if ((buf = socket(AF_INET, SOCK_DGRAM, NULL)) == INVALID_SOCKET) {
			throw  SetErrorMsgText("socket:", WSAGetLastError());
		}

		sockParms.sin_family = AF_INET;
		sockParms.sin_port = htons(2000);
		//sockParms.sin_addr.s_addr = INADDR_ANY;
		sockParms.sin_addr.s_addr = inet_addr("192.168.56.1");

		std::string mess = "Hello";


		if (GetServer((char*)mess.c_str(), buf, (SOCKADDR*)&clnt, &lclnt)) {
			char ip1[16], ip2[16];
			strcpy(ip1, inet_ntoa(clnt.sin_addr));
			strcpy(ip2, inet_ntoa(sockParms.sin_addr));
			int s = strcmp(ip1, ip2);
			if (s != 0) {
				throw  (std::string)"Error: server already exists";
			}
		}

		if (closesocket(buf) == SOCKET_ERROR) {
			throw  SetErrorMsgText("closesocket:", WSAGetLastError());
		}

		if ((sS = socket(AF_INET, SOCK_DGRAM, NULL)) == INVALID_SOCKET) {
			throw  SetErrorMsgText("socket:", WSAGetLastError());
		}

		sockParms.sin_family = AF_INET;
		sockParms.sin_port = htons(2000);
		//sockParms.sin_addr.s_addr = INADDR_ANY;
		sockParms.sin_addr.s_addr = inet_addr("192.168.56.1");

		if (bind(sS, (LPSOCKADDR)&sockParms, sizeof(sockParms)) == SOCKET_ERROR) {
			throw  SetErrorMsgText("bind:", WSAGetLastError());
		}

		char hostname[30];

		while (true) {
			if (GetRequestFromClient((char*)mess.c_str(), sS, (SOCKADDR*)&clnt, &lclnt)) {
				gethostname(hostname, sizeof(hostname));
				printf("Server name: %s\n", hostname);
				printf("Client name: %s\n", gethostbyaddr((const char*)&clnt.sin_addr, 4, AF_INET)->h_name);
				printf("Client IP: %s\n", inet_ntoa(clnt.sin_addr));
				printf("Client Port: %d\n", ntohs(clnt.sin_port));
				if (PutAnswerToClient((char*)mess.c_str(), sS, (SOCKADDR*)&clnt, &lclnt)) {
					printf("Good!\n\n");
				}
				else {
					throw (std::string)"Error: PutAnswerToClient exit with error!";
				}
			}
			else {
				throw (std::string)"Error: GetRequestFromClient exit with error!";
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