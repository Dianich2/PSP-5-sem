#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	HANDLE hpipe;

	try {
		if ((hpipe = CreateFileA(
			"\\\\192.168.56.1\\pipe\\Tube",
			GENERIC_READ | GENERIC_WRITE,
			FILE_SHARE_READ | FILE_SHARE_WRITE,
			NULL,
			OPEN_EXISTING,
			NULL,
			NULL)) == INVALID_HANDLE_VALUE) {
			throw SetPipeError("createFile: ", GetLastError());
		};

		char wbuf[1000] = "Test message from ClientNP";
		DWORD wrB;

		while (true) {
			if (!WriteFile(hpipe, wbuf, sizeof(wbuf), &wrB, NULL)) {
				throw SetPipeError("writeFile: ", GetLastError());
			}

			char rbuf[1000];
			DWORD rdB;

			if (!ReadFile(hpipe, rbuf, sizeof(rbuf), &rdB, NULL)) {
				throw SetPipeError("readFile: ", GetLastError());
			}

			printf("Received message: %s\n", rbuf);
			Sleep(300);
		}

		CloseHandle(hpipe);
	}
	catch (std::string errMsg) {
		printf("%d\n", GetLastError());
		printf("\n%s\n", errMsg.c_str());
	}
}