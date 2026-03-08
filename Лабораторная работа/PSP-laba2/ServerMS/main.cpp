#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	try {
		HANDLE hmailslot;
		if ((hmailslot = CreateMailslot(
			L"\\\\.\\mailslot\\Box",
			500,
			//300,
			//MAILSLOT_WAIT_FOREVER,
			180000,
			NULL)) == INVALID_HANDLE_VALUE)
			{
			throw SetMailslotError("create: ", GetLastError());
		};
		clock_t start, end;
		bool is_first = true;


		while (true) {
			char rbuf[1000];
			DWORD rdB;

			if (!ReadFile(hmailslot, rbuf, sizeof(rbuf), &rdB, NULL)) {
				throw SetMailslotError("readFile: ", GetLastError());
			}
			else {
				if (is_first) {
					is_first = false;
					start = clock();
				}
			}
			if (strcmp(rbuf, "\0") == 0) {
				end = clock();
				printf("Time: %.5f\n", ((double)(end - start) / CLK_TCK));
				break;
			}
			printf("Received message: %s\n", rbuf);
		}

		CloseHandle(hmailslot);
	}
	catch (std::string errMsg) {
		printf("\n%s\n", errMsg.c_str());
	}
}