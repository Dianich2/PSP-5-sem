#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	WSADATA wsaData;
	SOCKET  sS;
	SOCKADDR_IN sockParms;
	SOCKET cS;	    
	SOCKADDR_IN clnt;
	memset(&clnt, 0, sizeof(clnt));
	int lclnt = sizeof(clnt);

	try {
		if (WSAStartup(MAKEWORD(2, 0), &wsaData) != 0) {
			throw  SetErrorMsgText("WSAStartup:", WSAGetLastError());
		}
			
		if ((sS = socket(AF_INET, SOCK_STREAM, NULL)) == INVALID_SOCKET) {
			throw  SetErrorMsgText("socket:", WSAGetLastError());
		}

		sockParms.sin_family = AF_INET;
		sockParms.sin_port = htons(2000);
		sockParms.sin_addr.s_addr = INADDR_ANY;

		if (bind(sS, (LPSOCKADDR)&sockParms, sizeof(sockParms)) == SOCKET_ERROR) {
			throw  SetErrorMsgText("bind:", WSAGetLastError());
		}

		if (listen(sS, SOMAXCONN) == SOCKET_ERROR) {
			throw  SetErrorMsgText("listen:", WSAGetLastError());
		}

		while (true) {
			if ((cS = accept(sS, (sockaddr*)&clnt, &lclnt)) == INVALID_SOCKET) {
				throw  SetErrorMsgText("accept:", WSAGetLastError());
			}

			printf("Client IP = %s\nClient Port = %u\n", inet_ntoa(clnt.sin_addr), htons(clnt.sin_port));

			// задание 12

			/*char ibuf[50],
				obuf[50];
			int  libuf = 0,
				lobuf = 0;

			if ((libuf = recv(cS, ibuf, sizeof(ibuf), NULL)) == SOCKET_ERROR) {
				throw SetErrorMsgText("recv:", WSAGetLastError());
			}

			printf("Message from Client: %s\n", ibuf);*/


			// задание 13

			/*char ibuf[50],
				obuf[50];
			int  libuf = 0,
				lobuf = 0;
			int i = 1;

			while(true){

				if ((libuf = recv(cS, ibuf, sizeof(ibuf), NULL)) == SOCKET_ERROR) {
					throw SetErrorMsgText("recv:", WSAGetLastError());
				}

				if (strcmp(ibuf, "\0") == 0) {
					break;
				}
				printf("Message from Client №%d: %s\n", i++, ibuf);
			}*/

			// задание 14-15
			char ibuf[50],
				obuf[50];
			int  libuf = 0,
				lobuf = 0;
			int i = 1;

			while (true) {

				if ((libuf = recv(cS, ibuf, sizeof(ibuf), NULL)) == SOCKET_ERROR) {
					throw SetErrorMsgText("recv:", WSAGetLastError());
				}

				if (strcmp(ibuf, "\0") == 0) {
					break;
				}
				printf("Message from Client №%d: %s\n", i++, ibuf);

				if ((lobuf = send(cS, ibuf, strlen(ibuf) + 1, NULL)) == SOCKET_ERROR) {
					throw  SetErrorMsgText("send:", WSAGetLastError());
				}
			}
			printf("Client IP = %s\nClient Port = %u exit\n", inet_ntoa(clnt.sin_addr), htons(clnt.sin_port));

			if (closesocket(cS) == SOCKET_ERROR) {
				throw  SetErrorMsgText("closesocket:", WSAGetLastError());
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