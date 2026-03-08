#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include "Winsock2.h"
#include <iostream>
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include "../Functions/Functions.h"
#include <tchar.h>
#include <conio.h>

#define BUFFER_SIZE 100

bool GetServer2(char* call, short port, struct sockaddr* from, int* flen) {
  SOCKET sS;

  if ((sS = socket(AF_INET, SOCK_DGRAM, NULL)) == INVALID_SOCKET) {
    throw SetErrorMsgText("socket:", WSAGetLastError());
  }

  u_long mode = 1;
  if (ioctlsocket(sS, FIONBIO, &mode) == SOCKET_ERROR)
    throw SetErrorMsgText("ioctlsocket:", WSAGetLastError());

  int opt = 1;
  setsockopt(sS, SOL_SOCKET, SO_BROADCAST, (char*)&opt, sizeof(opt));

  SOCKADDR_IN all;
  memset(&all, 0, sizeof(all));
  all.sin_family = AF_INET;
  all.sin_port = htons(port);
  all.sin_addr.s_addr = inet_addr("192.168.56.1");

  int libuf = 0;
  if ((libuf = sendto(sS, call, strlen(call) + 1, 0, (sockaddr*)&all, sizeof(all))) == SOCKET_ERROR) {
    throw SetErrorMsgText("send:", WSAGetLastError());
  }

  char ibuf[200];
  memset(ibuf, 0, sizeof(ibuf));

  for (;;) {
    int result = recvfrom(sS, ibuf, sizeof(ibuf), 0, from, flen);
    if (result == SOCKET_ERROR) {
      int error = WSAGetLastError();
      if (error == WSAEWOULDBLOCK) {
        Sleep(50);
        continue;
      }
      else if (error == WSAETIMEDOUT) {
        closesocket(sS);
        return false;
      }
      else {
        throw SetErrorMsgText("recv:", error);
      }
    }

    printf("%s\n", ibuf);

    if (strstr(ibuf, call) == 0) {
      closesocket(sS);
      return true;
    }
    else {
      closesocket(sS);
      exit(0);
    }
    //else {
    //  memset(from, 0, sizeof(*from));
    //  closesocket(sS);
    //  return false;
    //}
  }

  if (closesocket(sS) == SOCKET_ERROR)
    throw SetErrorMsgText("closesocket:", WSAGetLastError());

  return true;
}

int main()
{
  SetConsoleCP(1251);
  SetConsoleOutputCP(1251);

  SOCKET clientSocket;
  char buffer[1024];
  int result;

  try {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 0), &wsaData) != 0) {
      throw  SetErrorMsgText("WSAStartup:", WSAGetLastError());
    }

    SOCKADDR_IN serv;
    memset(&serv, 0, sizeof(serv));
    int lserv = sizeof(serv);
    char inputParms[BUFFER_SIZE];

    printf("\n ---------- Доступные команды ---------- \n");
    printf("1 - поиск с помощью широковещательного запроса\n");
    printf("2 - подключение по заданному IP-адресу\n");
    printf("3 - подключение по DNS\n");
    int code = 0;
    printf("Команда: ");
    scanf("%d", &code);
    getchar();
    if (code > 0 && code < 4) {
      if (code == 1) {
        printf("Введите позывной сервера\n");
        fgets(inputParms, sizeof(inputParms), stdin);
        inputParms[strcspn(inputParms, "\n")] = '\0';
        if (GetServer2(inputParms, (short)2000, (sockaddr*)&serv, &lserv)) {
          printf("Сервер найден\n");
          printf("%s:%lu\n", inet_ntoa(serv.sin_addr), htons(serv.sin_port));
        }
        else {
          printf("Сервер с таким позывным не найден\n");
          return 0;
        }
      }
      else if (code == 2) {
        printf("Введите IP-адрес сервера\n");
        fgets(inputParms, sizeof(inputParms), stdin);
        inputParms[strcspn(inputParms, "\n")] = '\0';
        if (strcmp(inputParms, "192.168.56.1") != 0) {
          printf("Неверный IP-адрес\n");
          return 0;
        }
        serv.sin_addr.s_addr = inet_addr(inputParms);
      }
      else if (code == 3) {
        hostent* he;
        printf("Введите символьное имя сервера\n");
        fgets(inputParms, sizeof(inputParms), stdin);
        inputParms[strcspn(inputParms, "\n")] = '\0';
        if (strcmp(inputParms, "DESKTOP-MD31BP6") != 0) {
          printf("Неверное символьное имя сервера\n");
          return 0;
        }
        if ((he = gethostbyname(inputParms)) == NULL) {
          throw SetErrorMsgText("gethostbyname: ", WSAHOST_NOT_FOUND);
        }
        memcpy(&serv.sin_addr.s_addr, he->h_addr_list[0], he->h_length);
      }
    }

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == INVALID_SOCKET) {
      printf("Не удалось создать сокет\n");
    }

    serv.sin_family = AF_INET;
    serv.sin_port = htons(2000);


    if (connect(clientSocket, (sockaddr*)&serv, sizeof(serv)) == SOCKET_ERROR) {
      printf("Не удалось подключиться к серверу\n");
    }

    char msg[1000] = "rand";

    result = send(clientSocket, msg, strlen(msg) + 1, 0);
    if (result == SOCKET_ERROR) {
      printf("Не удалось отправить сообщение\n");
    }

    result = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (result > 0) {
      printf("Сообщение от сервера: %s\n", buffer);
    }

    u_long mode = 1;
    ioctlsocket(clientSocket, FIONBIO, &mode);

    printf("Введите rand для генерации рандомного числа или что-то другое для выхода\n");

    while (true)
    {
      if (_kbhit()) {
        fgets(msg, sizeof(msg), stdin);
        msg[strcspn(msg, "\n")] = 0;

        if (strcmp(msg, "exit") == 0) {
          send(clientSocket, "", 1, 0);
          break;
        }

        int sent = send(clientSocket, msg, strlen(msg) + 1, 0);
        if (sent == SOCKET_ERROR) {
          printf("Ошибка send(): %d\n", WSAGetLastError());
          break;
        }
      }

      int result = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

      if (result > 0) {
        buffer[result] = 0;


        if (strcmp(buffer, "TimeOUT") == 0) {
          printf("Сервер прислал TimeOUT. Соединение закрыто.\n");
          break;
        }

        printf("Рандомное число от сервера: %s\n", buffer);
      }
      else if (result == 0) {
        printf("Сервер закрыл соединение\n");
        break;
      }
      else {
        int err = WSAGetLastError();

        if (err != WSAEWOULDBLOCK) {
          break;
        }

      }

      Sleep(10);
    }

    closesocket(clientSocket);

    if (WSACleanup() == SOCKET_ERROR) {
      throw SetErrorMsgText("Cleanup: ", WSAGetLastError());
    }

  }
  catch (std::string errorMsgText) {
    printf("\nWSAGetLastError: %s\n", errorMsgText);
  }


  return 0;
}