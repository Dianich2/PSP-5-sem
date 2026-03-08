#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	HANDLE hpipe;
	try {
		if ((hpipe = CreateNamedPipeA(
			"\\\\.\\pipe\\Tube",
			PIPE_ACCESS_DUPLEX,
			PIPE_TYPE_MESSAGE | PIPE_WAIT,
			1,
			NULL,
			NULL,
			INFINITE,
			NULL)) == INVALID_HANDLE_VALUE) {
			throw SetPipeError("create: ", GetLastError());
		};

		if (!ConnectNamedPipe(hpipe, NULL)) {
			throw SetPipeError("connect: ", GetLastError());
		}

		while (true) {
			char rbuf[1000];
			DWORD rdB;

			if (!ReadFile(hpipe, rbuf, sizeof(rbuf), &rdB, NULL)) {
				throw SetPipeError("readFile: ", GetLastError());
			}

			printf("Received message: %s\n", rbuf);

			char wbuf[1000] = "Test message from ServerNP";
			DWORD wrB;

			if (!WriteFile(hpipe, wbuf, sizeof(wbuf), &wrB, NULL)) {
				throw SetPipeError("writeFile: ", GetLastError());
			}
		}
		if (!DisconnectNamedPipe(hpipe)) {
			throw SetPipeError("disconnect: ", GetLastError());
		}

		CloseHandle(hpipe);
	}
	catch (std::string errMsg) {
		printf("\n%s\n", errMsg.c_str());
	}
}