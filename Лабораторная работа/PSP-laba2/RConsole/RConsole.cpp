#pragma once
#pragma warning(disable : 4996)
#include "../Functions/Functions.h"
#include <tchar.h>
#include <stdio.h>
#include<list>
#include <map>
#include <ctime>
#include <cstdlib>
#include <winsock2.h>
#include <ws2tcpip.h>

#define BUFFER_SIZE 100

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	char buf[1000];

	DWORD rdB, wrB;
	HANDLE hPipe;
	try
	{
		if ((hPipe = CreateFileA(
			"\\\\.\\pipe\\Tube",
			GENERIC_READ | GENERIC_WRITE,
			FILE_SHARE_READ | FILE_SHARE_WRITE,
			NULL, 
			OPEN_EXISTING, 
			NULL,
			NULL)) == INVALID_HANDLE_VALUE)
			throw  SetPipeError("createfile:", GetLastError());
	}
	catch (std::string pipeError)
	{
		printf("\n%s\n", pipeError.c_str());
		return -1;
	}

	char inputParms[BUFFER_SIZE];
	while (TRUE){
		int serverSendCommand = 0;
		puts("¬ведите одну из следующих команд дл€ сервера\n" \
			"START\n" \
			"STOP\n" \
			"EXIT\n" \
			"STATISTICS\n" \
			"WAIT\n" \
			"SHUTDOWN\n");
		fgets(inputParms, sizeof(inputParms), stdin);
		inputParms[strcspn(inputParms, "\n")] = '\0';
		WriteFile(hPipe, inputParms, sizeof(inputParms), &wrB, NULL);

		printf("send:  %s\n", inputParms);
		if (strcmp(inputParms, "SHUTDOWN") == 0) {
			break;
		}
		ReadFile(hPipe, inputParms, sizeof(inputParms), &rdB, NULL);
		if (!strcmp(inputParms, "error"))
		{
			printf("send:  nocmd");
		}
		else
			printf("get:  %s\n", inputParms);
	}
	CloseHandle(hPipe);
	return 0;
}