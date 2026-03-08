#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include "../Functions/Functions.h"
#include <tchar.h>
#include "Threads.h"

CRITICAL_SECTION scListContact;
HANDLE hAcceptServer;
HANDLE hDispatchServer;
HANDLE hConsolePipe;
HANDLE hGarbageCleaner;
HANDLE hResponseServer;
HANDLE hClientConnectEvent;
HANDLE hbuf;

int main(int argc, char* argv[]) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	try {
		WSADATA wsaData;
		DWORD port;
		char libraryName[512] = "C:\\ФИТ\\Лабораторные работы\\5 сем\\ПСП\\Лабораторная работа 2-4\\PSP-laba2\\Release\\";
		char namePipe[25] = { 0 };

		if (argc < 2) {
			port = 2000;
			strcat(libraryName, "ServiceLibrary");
			strncpy(namePipe, "Tube", sizeof(namePipe) - 1);
		}
		else if(argc < 3){
			port = atoi(argv[1]);
			strcat(libraryName, "ServiceLibrary");
			strncpy(namePipe, "Tube", sizeof(namePipe) - 1);
		}
		else if (argc < 4) {
			port = atoi(argv[1]);
			strcat(libraryName, argv[2]);
			strncpy(namePipe, "Tube", sizeof(namePipe) - 1);
		}
		else{
			port = atoi(argv[1]);
			strcat(libraryName, argv[2]);
			strncpy(namePipe, argv[3], sizeof(namePipe) - 1);
		}

		printf("Server port: %ld\n", port);

		AcceptServerParms ASP;
		ASP.command = START;
		ASP.port = port;
		ASP.pipeName = namePipe;

		InitializeCriticalSection(&scListContact);

		if (WSAStartup(MAKEWORD(2, 0), &wsaData) != 0) {
			throw  SetErrorMsgText("WSAStartup:", WSAGetLastError());
		}

		HMODULE hdll = LoadLibraryA(libraryName);
		if (!hdll) {
			throw "LoadLibrary exit with error!";
		}

		SSS = (HANDLE (*)(char* id, LPVOID parms))GetProcAddress(hdll, "SSS");

		hClientConnectEvent = CreateEventA(
			NULL,
			FALSE,
			FALSE,
			CLIENT_CONNECT_EVENT_NAME
		);

		if (hClientConnectEvent == NULL) {
			throw "Error: CreateEvent exit with error";
		}

		HANDLES handles;
		handles.hAcceptServer = &hAcceptServer;
		handles.hDispatchServer = &hDispatchServer;
		handles.hConsolePipe = &hConsolePipe;
		handles.hGarbageCleaner = &hGarbageCleaner;
		handles.hResponseServer = &hResponseServer;
		handles.hClientConnectEvent = &hClientConnectEvent;
		handles.scListContact = &scListContact;

		hbuf = CreateThread(
			NULL,
			0,
			Buf,
			&handles,
			0,
			NULL
		);

		if (hbuf == NULL) {
			throw "Error: CreateThread for buf exit with error";
		}

		SetThreadPriority(hbuf, THREAD_PRIORITY_HIGHEST);

		Sleep(200);

		hAcceptServer = CreateThread(
			NULL,
			0,
			AcceptServer,
			&ASP,
			0,
			NULL
		);

		if (hAcceptServer == NULL) {
			throw "Error: CreateThread for AcceptServer exit with error";
		}

		SetThreadPriority(hAcceptServer, THREAD_PRIORITY_HIGHEST);

		hDispatchServer = CreateThread(
			NULL,
			0,
			DispatchServer,
			&(ASP.command),
			0,
			NULL
		);

		if (hDispatchServer == NULL) {
			throw "Error: CreateThread for DispatchServer exit with error";
		}

		hGarbageCleaner = CreateThread(
			NULL,
			0,
			GarbageCleaner,
			&(ASP.command),
			0,
			NULL
		);

		if (hGarbageCleaner == NULL) {
			throw "Error: CreateThread for GarbageCleaner exit with error";
		}

		SetThreadPriority(hAcceptServer, THREAD_PRIORITY_BELOW_NORMAL);

		hConsolePipe = CreateThread(
			NULL,
			0,
			ConsolePipe,
			&ASP,
			0,
			NULL
		);

		if (hConsolePipe == NULL) {
			throw "Error: CreateThread for ConsolePipe exit with error";
		}

		ResponseServerParams RSP;
		RSP.command = &(ASP.command);
		RSP.port = port;
		strncpy(RSP.serverName, "ConcurrentServer", 16);
		

		hResponseServer = CreateThread(
			NULL,
			0,
			ResponseServer,
			&RSP,
			0,
			NULL
		);

		if (hResponseServer == NULL) {
			throw "Error: CreateThread for ResponseServer exit with error";
		}


		WaitForSingleObject(hbuf, INFINITE);
		CloseHandle(hbuf);
		WaitForSingleObject(hAcceptServer, INFINITE);
		CloseHandle(hAcceptServer);
		WaitForSingleObject(hDispatchServer, INFINITE);
		CloseHandle(hDispatchServer);
		WaitForSingleObject(hGarbageCleaner, INFINITE);
		CloseHandle(hGarbageCleaner);
		WaitForSingleObject(hConsolePipe, INFINITE);
		CloseHandle(hConsolePipe);
		WaitForSingleObject(hResponseServer, INFINITE);
		CloseHandle(hResponseServer);

		DeleteCriticalSection(&scListContact);

		if (WSACleanup() == SOCKET_ERROR) {
			throw  SetErrorMsgText("WSACleanup:", WSAGetLastError());
		}
	}
	catch (std::string errMsg) {
		printf("\n%s\n", errMsg.c_str());
	}
}