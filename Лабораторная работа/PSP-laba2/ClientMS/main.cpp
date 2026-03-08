#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>

int main(int argc, _TCHAR* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	try {
		HANDLE hmailslot;
		if ((hmailslot = CreateFile(
			L"\\\\*\\mailslot\\Box",
			GENERIC_WRITE,
			FILE_SHARE_READ,
			NULL,
			OPEN_EXISTING,
			NULL,
			NULL)) == INVALID_HANDLE_VALUE) {
			throw SetMailslotError("createFile: ", GetLastError());
		};

		char wbuf[1000] = "Hello from Mailslot-client\0";
		DWORD wrB;

		for (int i = 0; i < 1000; i++) {
			if (!WriteFile(hmailslot, wbuf, strlen(wbuf), &wrB, NULL)) {
				throw SetMailslotError("writeFile: ", GetLastError());
			}
		}

		if (!WriteFile(hmailslot, "\0", 1, &wrB, NULL)) {
			throw SetMailslotError("writeFile: ", GetLastError());
		}

		CloseHandle(hmailslot);
	}
	catch (std::string errMsg) {
		printf("\n%s\n", errMsg.c_str());
	}
}