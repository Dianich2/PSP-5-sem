#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define _WIN32_WINNT 0x0600
#include "Threads.h"

ListContact contacts;
SOCKET sS;
DWORD port;
DWORD timeForWorkBeforeDisconnect = 20;

volatile DWORD connectionCount = 0;
volatile DWORD countOfConnectionsWithTimeOut = 0;
volatile DWORD countOfGoodConnections = 0;
volatile DWORD countOfAbortConnections = 0;

HANDLE(*SSS)(char*, LPVOID) = nullptr;

HANDLES* handles = nullptr;

DWORD WINAPI Buf(LPVOID parms) {
  handles = (HANDLES*)parms;
  return 0;
}

DWORD WINAPI AcceptServer(LPVOID parms) {
  AcceptServerParms* ASP = (AcceptServerParms*)parms;
	//printf("Command: %s\n", TalkersCommandToString(ASP->command));
	//while (TRUE) {
	//	printf("AcceptServer\n");
	//	Sleep(5000);
	//}
  port = ASP->port;
  DWORD res = 0; 
  CommandsCycle(ASP->command);

  closesocket(sS);
  SetEvent(*(handles->hClientConnectEvent));
  ExitThread(res);
}


const char* TalkersCommandToString(TalkersCommand command) {
  switch (command) {
  case START: return "START";
  case STOP: return "STOP";
  case EXIT: return "EXIT";
  case STATISTICS: return "STATISTICS";
  case WAIT: return "WAIT";
  case SHUTDOWN: return "SHUTDOWN";
  case GETCOMMAND: return "GETCOMMAND";
  default: return "UNKNOWN";
  }
}

TalkersCommand StringToTalkersCommand(char* command) {
  if (strcmp("START", command) == 0) {
    return START;
  }
  if (strcmp("STOP", command) == 0) {
    return STOP;
  }
  if (strcmp("EXIT", command) == 0) {
    return EXIT;
  }
  if (strcmp("STATISTICS", command) == 0) {
    return STATISTICS;
  }
  if (strcmp("WAIT", command) == 0) {
    return WAIT;
  }
  if (strcmp("SHUTDOWN", command) == 0) {
    return SHUTDOWN;
  }
  if (strcmp("GETCOMMAND", command) == 0) {
    return GETCOMMAND;
  }
  return NOCMD;
}

void createSocket() {

  if ((sS = socket(AF_INET, SOCK_STREAM, NULL)) == INVALID_SOCKET) {
    throw  SetErrorMsgText("socket:", WSAGetLastError());
  }

  SOCKADDR_IN server;
  server.sin_family = AF_INET;
  server.sin_port = htons(port);
  server.sin_addr.s_addr = INADDR_ANY;

  if (bind(sS, (LPSOCKADDR)&server, sizeof(server)) == SOCKET_ERROR) {
    throw  SetErrorMsgText("bind:", WSAGetLastError());
  }

  if (listen(sS, SOMAXCONN) == SOCKET_ERROR) {
    throw  SetErrorMsgText("listen:", WSAGetLastError());
  }

  u_long nonblk = 1;
  if (ioctlsocket(sS, FIONBIO, &nonblk) == SOCKET_ERROR) {
    throw SetErrorMsgText("ioctlsocket:", WSAGetLastError());
  }

}

void closeSocket() {
  if (closesocket(sS) == SOCKET_ERROR) {
    throw  SetErrorMsgText("closesocket:", WSAGetLastError());
  }
}

void switchSocketMode(SOCKET s) {
  u_long nonblk = 0;
  if (ioctlsocket(s, FIONBIO, &nonblk) == SOCKET_ERROR) {
    throw SetErrorMsgText("ioctlsocket:", WSAGetLastError());
  }
}


void CommandsCycle(TalkersCommand& cmd){
  int  squirt = 0;
  while (cmd != EXIT){
    switch (cmd){
      case START: {
        cmd = GETCOMMAND;
        squirt = AS_SQUIRT;
        createSocket();
        break;
      }
      case STOP: {
        cmd = GETCOMMAND;
        squirt = 0;
        closeSocket();
        break;
      }
      case STATISTICS: {
        cmd = GETCOMMAND;
        PrintStatistics();
        break;
      }
      case WAIT: {
        squirt = 0;
        closeSocket();
        while (contacts.size() != 0) {
          SleepEx(1000, TRUE);
        }
        cmd = START;
        break;
      }
      case SHUTDOWN: {
        squirt = 0;
        closeSocket();
        while (contacts.size() != 0) {
          SleepEx(1000, TRUE);
        }
        cmd = EXIT;
        break;
      }
      case GETCOMMAND: {
        break;
      }
    };
    if (cmd != STOP && cmd != EXIT) {
      if (AcceptCycle(squirt))
      {
        cmd = GETCOMMAND;
        SetEvent(*(handles->hClientConnectEvent)); 
        SleepEx(0, TRUE);
      }
      else {
        SleepEx(0, TRUE);
      }
    }
  };
};

void PrintStatistics() {
  printf("Total count of connections = %ld\n", connectionCount);
  printf("Total count of active connections = %ld\n", contacts.size());
  printf("Total count of timeout connections = %ld\n\n", countOfConnectionsWithTimeOut);
  printf("Total count of success connections = %ld\n\n", countOfGoodConnections);
  printf("Total count of abort connections = %ld\n\n", countOfAbortConnections);
}


void CALLBACK ASWTimer(LPVOID parms, DWORD, DWORD)
{
  Contact* contact = (Contact*)(parms);
  if (!contact) return;
  EnterCriticalSection(handles->scListContact);
  if (contact->type == Contact::EMPTY || contact->sthread == Contact::FINISH) {
    LeaveCriticalSection(handles->scListContact);
    return;
  }
  PutAnswerToClient(contact->s, "TimeOUT", 8);
  contact->sthread = Contact::TIMEOUT;
  contact->type = Contact::EMPTY;
  InterlockedIncrement(&countOfConnectionsWithTimeOut);
  closesocket(contact->s);

  LeaveCriticalSection(handles->scListContact);
}


bool AcceptCycle(int squirt){
  DWORD res = 0;
  Contact c(Contact::ACCEPT, "EchoServer");

  while (squirt-- > 0 && !res){
    if ((c.s = accept(sS, (sockaddr*)&c.prms, &c.lprms)) == INVALID_SOCKET){
      if (WSAGetLastError() != WSAEWOULDBLOCK) {
        throw  SetErrorMsgText("accept:", WSAGetLastError());
      }
    }
    else
    {
      res = 1;
      u_long nonblk = 1;
      ioctlsocket(c.s, FIONBIO, &nonblk);

      EnterCriticalSection(handles->scListContact);
      contacts.push_front(c);
      auto i = contacts.begin();
      DuplicateHandle(
        GetCurrentProcess(),
        *(handles->hAcceptServer),
        GetCurrentProcess(),
        &i->hthread,
        0,
        FALSE,
        DUPLICATE_SAME_ACCESS
      );
      /*i->htimer = CreateWaitableTimer(NULL, FALSE, NULL);
      LARGE_INTEGER Li;
      Li.QuadPart = (10000000 * timeForWorkBeforeDisconnect);
      Li.QuadPart = -Li.QuadPart;
      SetWaitableTimer(i->htimer, &Li, 0, ASWTimer, (LPVOID) & (*i), FALSE);
      */
      InterlockedIncrement(&connectionCount);
      LeaveCriticalSection(handles->scListContact);
    }
  }
  return res;
};



DWORD WINAPI DispatchServer(LPVOID parms) {
  TalkersCommand* command = (TalkersCommand*)parms;
  /*printf("Command: %s\n", TalkersCommandToString(*command));
  while (TRUE) {
  	printf("DispatchServer\n");
  	Sleep(5000);
  }*/

  DWORD res = 0;
  while (*command != EXIT) {
    if (*command == STOP) {
      continue;
    }
    WaitForSingleObjectEx(*(handles->hClientConnectEvent), INFINITE, TRUE);
    EnterCriticalSection(handles->scListContact);
    for (auto contact = contacts.begin(); contact != contacts.end(); contact++) {
      if (contact->type != Contact::ACCEPT)
        continue;

        char buf[50];
        int wrB = GetRequestFromClient(contact->s, buf, sizeof(buf) - 1);

        if (wrB > 0) {
          buf[wrB] = '\0';

          if (contact->htimer != NULL) {
            CancelWaitableTimer(contact->htimer);
            CloseHandle(contact->htimer);
            contact->htimer = NULL;
          }

          contact->hserverthread = SSS(buf, &(*contact));

          if (contact->hserverthread != NULL) {
            //switchSocketMode(contact->s);
            contact->type = Contact::CONTACT;
            strncpy(contact->srvname, buf, sizeof(contact->srvname) - 1);
            contact->srvname[sizeof(contact->srvname) - 1] = '\0';
            contact->SetST(Contact::WORK);
            PutAnswerToClient(contact->s, "OK", 3);
            
            contact->htimer = CreateWaitableTimer(NULL, FALSE, NULL);
            if (contact->htimer != NULL) {
              LARGE_INTEGER Li;
              Li.QuadPart = -1 * 10000000LL * timeForWorkBeforeDisconnect; 
              SetWaitableTimer(contact->htimer, &Li, 0, ASWTimer, (LPVOID) & (*contact), FALSE);
            }
            continue;
          }
          else {
            contact->SetST(Contact::ABORT, "Failed to create server thread");
            closesocket(contact->s);
            contact->type = Contact::EMPTY;
          }
        }
        else if (wrB == 0) {
          continue;
        }
        else if (wrB == SOCKET_ERROR) {
          if (WSAGetLastError() != WSAEWOULDBLOCK) {
            contact->SetST(Contact::ABORT, "Socket error");
            closesocket(contact->s);
            contact->type = Contact::EMPTY;
          }
        }
    }
    //if (contacts.size() != 0) {
    //  SetEvent(*(handles->hClientConnectEvent));
    //}
    LeaveCriticalSection(handles->scListContact);
  }
  ExitThread(res);
}

DWORD WINAPI GarbageCleaner(LPVOID parms) {
  TalkersCommand* command = (TalkersCommand*)parms;
  /*printf("Command: %s\n", TalkersCommandToString(*command));
  while (TRUE) {
    printf("GarbageCleaner\n");
    Sleep(5000);
  }*/

  DWORD res = 0;
  while (*command != EXIT) {
    if (contacts.size() != 0) {
      for (auto i = contacts.begin(); i != contacts.end();)
      {
        if (i->type == i->EMPTY)
        {
          EnterCriticalSection(handles->scListContact);
          if (i->hserverthread != NULL) {
            CloseHandle(i->hserverthread);
            i->hserverthread = NULL;
          }
          if (i->hthread != NULL) {
            CloseHandle(i->hthread);
            i->hthread = NULL;
          }
          if (i->htimer != NULL) {
            CancelWaitableTimer(i->htimer);
            CloseHandle(i->htimer);
            i->htimer = NULL;
          }
          if (i->sthread == i->FINISH) {
            InterlockedIncrement(&countOfGoodConnections);
          }
          if (i->sthread == i->ABORT) {
            InterlockedIncrement(&countOfAbortConnections);
          }
          i = contacts.erase(i);
          LeaveCriticalSection(handles->scListContact);
        }
        else ++i;
      }
    }
    SleepEx(1000, TRUE);
  }
  ExitThread(res);
}


DWORD WINAPI ConsolePipe(LPVOID parms) {
  AcceptServerParms* p = (AcceptServerParms*)parms;
  DWORD res = 0;
  char buf[100];
  DWORD wrB, rdB;
  HANDLE hPipe;
  char pipeName[50];
  try {
    sprintf(pipeName, "\\\\.\\pipe\\%s", p->pipeName);
    if ((hPipe = 
      CreateNamedPipeA(
        pipeName, 
        PIPE_ACCESS_DUPLEX,
        PIPE_TYPE_MESSAGE | PIPE_WAIT,
        1,
        NULL,
        NULL,
        INFINITE,
        NULL)) == INVALID_HANDLE_VALUE) {
        throw SetPipeError("create: ", GetLastError());
    }
    while (p->command != EXIT)
    {
      ConnectNamedPipe(hPipe, NULL);
      while (ReadFile(hPipe, buf, sizeof(buf), &rdB, NULL))
      {
        printf("%s\n", buf);
        p->command = StringToTalkersCommand(buf);
        if (p->command != NOCMD) {
          WriteFile(hPipe, buf, strlen(buf) + 1, &wrB, NULL);
        }
        else {
          WriteFile(hPipe, "nocmd", 5, &wrB, NULL);
        }

        if (p->command == EXIT || p->command == SHUTDOWN)
        {
          break;
        }
      }
      DisconnectNamedPipe(hPipe);
      break;
    }
  }
  catch (std::string errMsg) {
    printf("\n%s\n", errMsg.c_str());
  }
}


int GetRequestFromClient(SOCKET s, char* buf, int len) {
  int result = recv(s, buf, len, 0);
  if (result == SOCKET_ERROR) {
    int err = WSAGetLastError();
    if (err == WSAEWOULDBLOCK) {
      SleepEx(10, TRUE);
      return 0;
    }
    if (err == WSAECONNRESET || err == WSAENOTCONN) {
      return -1;
    }
    throw SetErrorMsgText("recv:", err);
  }
  return result;
}

int PutAnswerToClient(SOCKET s, const char* buf, int len) {
  int result = send(s, buf, len, 0);
  if (result == SOCKET_ERROR) {
    int err = WSAGetLastError();
    if (err == WSAEWOULDBLOCK) {
      SleepEx(10, TRUE);
      return 0;
    }
    if (err == WSAECONNRESET || err == WSAENOTCONN) {
      return -1;
    }
    throw SetErrorMsgText("send:", err);
  }
  return result;
}


DWORD WINAPI ResponseServer(LPVOID parms) {
  ResponseServerParams* rsp = (ResponseServerParams*)parms;
  if (!rsp) return 1;

  SOCKET s = INVALID_SOCKET;
  try {
    if ((s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) == INVALID_SOCKET) {
      throw SetErrorMsgText("socket:", WSAGetLastError());
    }

    SOCKADDR_IN addr;
    ZeroMemory(&addr, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(rsp->port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(s, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
      throw SetErrorMsgText("bind:", WSAGetLastError());
    }

    u_long nonblk = 1;
    ioctlsocket(s, FIONBIO, &nonblk);

    char ibuf[256];
    SOCKADDR_IN from;
    int fromlen = sizeof(from);

    const char invitation[] = "ServerInvite; addr=%s;port=%u;name=%s;DNS=%s";
    char buf[256];

    while (*(rsp->command) != EXIT) {
      int rc = recvfrom(s, ibuf, sizeof(ibuf) - 1, 0, (sockaddr*)&from, &fromlen);
      if (rc == SOCKET_ERROR) {
        int err = WSAGetLastError();
        if (err == WSAEWOULDBLOCK) {
          SleepEx(100, TRUE);
          continue;
        }
        else {
          printf("ResponseServer recvfrom error: %s\n", GetErrorMsgTextByCode(err).c_str());
          break;
        }
      }

      if (rc > 0) {
        ibuf[rc] = '\0';
        if (strcmp(ibuf, rsp->serverName) == 0) {
          char addrStr[64] = "";
          inet_ntop(AF_INET, &from.sin_addr, addrStr, sizeof(addrStr));
          sprintf(buf, invitation, addrStr, (unsigned)ntohs(from.sin_port), rsp->serverName, "DESKTOP-MD31BP6");

          int sendRc = sendto(s, buf, (int)strlen(buf) + 1, 0, (sockaddr*)&from, fromlen);
          if (sendRc == SOCKET_ERROR) {
            int serr = WSAGetLastError();
            printf("ResponseServer sendto error: %s\n", GetErrorMsgTextByCode(serr).c_str());
          }
          else {
            printf("ResponseServer: answered to %s:%u\n", addrStr, ntohs(from.sin_port));
          }
        }
      }
    } 

    closesocket(s);
    return 0;
  }
  catch (std::string errMsg) {
    if (s != INVALID_SOCKET) closesocket(s);
    printf("ResponseServer exception: %s\n", errMsg.c_str());
    return 1;
  }
}