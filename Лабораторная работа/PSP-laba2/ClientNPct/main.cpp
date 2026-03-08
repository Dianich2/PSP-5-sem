#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	try {
		char wbuf[1000] = "Test message from ClientNPñt";
		DWORD wrB;
		char rbuf[1000];
		DWORD rdB;

			if (!CallNamedPipeA(
				"\\\\.\\pipe\\Tube",
				wbuf,
				sizeof(wbuf),
				rbuf,
				sizeof(rbuf),
				&wrB,
				INFINITE
			)) {
				throw SetPipeError("callNamedPipe: ", GetLastError());
			}
			printf("Received message: %s\n", rbuf);

	}
	catch (std::string errMsg) {
		printf("%d\n", GetLastError());
		printf("\n%s\n", errMsg.c_str());
	}
}