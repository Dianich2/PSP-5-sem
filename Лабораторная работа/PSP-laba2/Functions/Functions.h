#pragma once
#include "Winsock2.h"
#include <windows.h>
#include <string.h>
#include <iostream>
#include <stdio.h>
#pragma comment(lib, "WS2_32.lib")

std::string GetErrorMsgTextByCode(int code);
std::string SetErrorMsgText(std::string msgText, int code);
bool GetRequestFromClient(char* name, short port, struct sockaddr* from, int* flen);
bool PutAnswerToClient(char* name, short port, struct sockaddr* to, int* lto);
bool GetServer(char* call, short port, struct sockaddr* from, int* flen);
bool GetServerByName(char* name, char* call, struct sockaddr* from, int* flen);

std::string GetNamedPipeErrorTextByCode(DWORD code);
std::string SetPipeError(std::string msgText, int code);

std::string GetMailslotErrorTextByCode(DWORD code);
std::string SetMailslotError(std::string msgText, int code);