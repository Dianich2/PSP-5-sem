#pragma once
#pragma warning(disable : 4996)
#include "../Functions/Functions.h"
#include <tchar.h>
#include <stdio.h>
#include<list>
#include <map>
#include <ctime>
#include <cstdlib>
#include <string>
#include <conio.h>

struct Contact
{
  enum TE {               // состояние  сервера подключения  
    EMPTY,              // пустой элемент списка подключений 
    ACCEPT,             // подключен (accept), но не обслуживается
    CONTACT             // передан обслуживающему серверу  
  } type;               // тип элемента списка подключений 

  enum ST {             // состояние обслуживающего сервера  
    WORK,               // идет обмен данными с клиентом
    ABORT,              // обслуживающий сервер завершился не нормально 
    TIMEOUT,            // обслуживающий сервер завершился по времени 
    FINISH              // обслуживающий сервер завершился  нормально 
  } sthread;            // состояние  обслуживающего сервера (потока)

  SOCKET      s;         // сокет для обмена данными с клиентом
  SOCKADDR_IN prms;      // параметры  сокета 
  int         lprms;     // длина prms 
  HANDLE      hthread = NULL;   // handle потока (или процесса) 
  HANDLE      htimer = NULL;    // handle таймера
  HANDLE      hserverthread = NULL;    // handle серверного потока
  bool finished = false;

  char msg[50];           // сообщение 
  char srvname[15];       // наименование обслуживающего сервера 

  Contact(TE t = EMPTY, const char* namesrv = "") // конструктор 
  {
    memset(&prms, 0, sizeof(SOCKADDR_IN));
    lprms = sizeof(SOCKADDR_IN);
    type = t;
    strcpy(srvname, namesrv);
    msg[0] = 0;
  };

  void SetST(ST sth, const char* m = "")
  {
    sthread = sth;
    strcpy(msg, m);
  }
};

DWORD WINAPI EchoServer(LPVOID parms);
DWORD WINAPI TimeServer(LPVOID parms);
DWORD WINAPI RandServer(LPVOID parms);
extern "C" __declspec(dllexport) HANDLE SSS(char* id, LPVOID parms);

std::map<std::string, LPTHREAD_START_ROUTINE> TableService = {
  {"echo", EchoServer},
  {"time", TimeServer},
  {"rand", RandServer},
};


void CALLBACK ASStartMessage(ULONG_PTR parms);
void CALLBACK ASFinishMessage(ULONG_PTR parms);
void QueueUserAPCWrapper(PAPCFUNC functionName, Contact* contact);
const std::string currentDateTime();

