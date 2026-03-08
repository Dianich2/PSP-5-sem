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

#define AS_SQUIRT 10
#define CLIENT_CONNECT_EVENT_NAME "ClientConnectEvent"

enum TalkersCommand {
	START,
	STOP,
	EXIT,
	STATISTICS,
	WAIT,
	SHUTDOWN,
	GETCOMMAND,
  NOCMD
};

typedef struct AcceptServerParms {
	TalkersCommand command;
	DWORD port;
  char* pipeName;
};

typedef struct ResponseServerParams {
  TalkersCommand* command; 
  char serverName[64];           
  DWORD port;     
};

typedef struct HANDLES {
	HANDLE* hAcceptServer;
	HANDLE* hDispatchServer;
	HANDLE* hConsolePipe;
	HANDLE* hGarbageCleaner;
  HANDLE* hResponseServer;
	HANDLE* hClientConnectEvent;
	CRITICAL_SECTION* scListContact;
};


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

typedef std::list<Contact> ListContact;


extern ListContact contacts;
extern SOCKET sS;
extern DWORD port;
extern DWORD timeForWorkBeforeDisconnect;
extern HANDLES* handles;

extern volatile DWORD connectionCount;
extern volatile DWORD countOfConnectionsWithTimeOut;
extern volatile DWORD countOfGoodConnections;
extern volatile DWORD countOfAbortConnections;

extern HANDLE (*SSS)(char*, LPVOID);


DWORD WINAPI AcceptServer(LPVOID parms);
const char* TalkersCommandToString(TalkersCommand command);
void CommandsCycle(TalkersCommand& cmd);
bool AcceptCycle(int squirt);
void createSocket();
void closeSocket();
void CALLBACK ASWTimer(LPVOID parms, DWORD, DWORD);
DWORD WINAPI DispatchServer(LPVOID parms);
DWORD WINAPI Buf(LPVOID parms);
void switchSocketMode(SOCKET s);
void PrintStatistics();
DWORD WINAPI GarbageCleaner(LPVOID parms);
DWORD WINAPI ConsolePipe(LPVOID parms);

int GetRequestFromClient(SOCKET s, char* buf, int len);
int PutAnswerToClient(SOCKET s, const char* buf, int len);

DWORD WINAPI ResponseServer(LPVOID parms);
