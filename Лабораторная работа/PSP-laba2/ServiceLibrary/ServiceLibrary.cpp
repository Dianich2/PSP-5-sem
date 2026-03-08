#include "ServiceLibrary.h"

DWORD WINAPI EchoServer(LPVOID parms) {
  Contact* echo = (Contact*)parms;

  QueueUserAPCWrapper(ASStartMessage, echo);
  SleepEx(0, TRUE);

  char buf[1024];
  int wrB;

  while (TRUE) {
    wrB = recv(echo->s, buf, sizeof(buf) - 1, NULL);
    if (wrB == SOCKET_ERROR) {
      if (WSAGetLastError() != WSAEWOULDBLOCK) {
        break;
      }
      SleepEx(100, TRUE);
      continue;
    }

    if (wrB == 0) {
      break;
    }

    if (wrB > 0) {
      buf[wrB] = '\0';
      send(echo->s, buf, wrB, NULL);
    }
  }

  closesocket(echo->s);
  echo->type = Contact::EMPTY;
  echo->SetST(Contact::FINISH, "Echoserver completed");
  QueueUserAPCWrapper(ASFinishMessage, echo);
  CancelWaitableTimer(echo->htimer);
  ExitThread(0);
}


DWORD WINAPI TimeServer(LPVOID parms) {
  Contact* timeS = (Contact*)parms;
  
  QueueUserAPCWrapper(ASStartMessage, timeS);
  SleepEx(0, TRUE);

  char buf[1024];
  int wrB;

  while (TRUE) {
    wrB = recv(timeS->s, buf, sizeof(buf) - 1, NULL);
    if (wrB == SOCKET_ERROR) {
      if (WSAGetLastError() != WSAEWOULDBLOCK) {
        break;
      }
      SleepEx(100, TRUE);
      continue;
    }

    if (wrB == 0) {
      break;
    }

    if (wrB > 0) {
      buf[wrB] = '\0';
      if (strcmp(buf, "time") != 0) {
        break;
      }

      time_t now = time(0);

      char bufForTime[30];
      strftime(bufForTime, sizeof(bufForTime), "%d.%m.%Y %H:%M:%S", localtime(&now));

      send(timeS->s, bufForTime, strlen(bufForTime) + 1, NULL);
    }
  }

  closesocket(timeS->s);
  timeS->type = Contact::EMPTY;
  timeS->SetST(Contact::FINISH, "Timeserver completed");
  QueueUserAPCWrapper(ASFinishMessage, timeS);
  CancelWaitableTimer(timeS->htimer);
  ExitThread(0);
}


DWORD WINAPI RandServer(LPVOID parms) {
  Contact* randS = (Contact*)parms;

  QueueUserAPCWrapper(ASStartMessage, randS);
  SleepEx(0, TRUE);

  char buf[1024];
  int wrB;
  srand(time(NULL));

  while (TRUE) {
    wrB = recv(randS->s, buf, sizeof(buf) - 1, NULL);
    if (wrB == SOCKET_ERROR) {
      if (WSAGetLastError() != WSAEWOULDBLOCK) {
        break;
      }
      SleepEx(100, TRUE);
      continue;
    }

    if (wrB == 0) {
      break;
    }

    if (wrB > 0) {
      buf[wrB] = '\0';
      if (strcmp(buf, "rand") != 0) {
        break;
      }

      int num = rand();
      std::string numStr = std::to_string(num);
      send(randS->s, numStr.c_str(), numStr.size() + 1, NULL);
    }
  }

  closesocket(randS->s);
  randS->type = Contact::EMPTY;
  randS->SetST(Contact::FINISH, "Randserver completed");
  QueueUserAPCWrapper(ASFinishMessage, randS);
  CancelWaitableTimer(randS->htimer);
  ExitThread(0);
}


extern "C" __declspec(dllexport) HANDLE SSS(char* id, LPVOID parms) {
  Contact* contact = (Contact*)parms;
  HANDLE thread = NULL;
  auto service = TableService.find(id);
  if (service != TableService.end()) {
    u_long nonblk = 0;
    ioctlsocket(contact->s, FIONBIO, &nonblk);
    thread = CreateThread(
      NULL,
      0,
      service->second,
      contact,
      0,
      NULL
    );
  }
  else {
    send(contact->s, "ErrorInquiry", 12, 0);
    closesocket(contact->s);
    contact->type = Contact::EMPTY;
  }
  return thread;
}

const std::string currentDateTime()
{
  time_t now = time(0);
  tm tstruct;
  char buf[80];
  tstruct = *localtime(&now);
  strftime(buf, sizeof(buf), "%Y-%m-%d.%X", &tstruct);
  return buf;
}

void CALLBACK ASStartMessage(ULONG_PTR parms) {
  Contact* contact = (Contact*)parms;
  if (!contact) return;
  SYSTEMTIME st;
  GetLocalTime(&st);
  printf("Server %s started at %02d:%02d:%02d\n",
    contact->srvname, st.wHour, st.wMinute, st.wSecond);
  fflush(stdout);
}

void CALLBACK ASFinishMessage(ULONG_PTR parms) {
  Contact* contact = (Contact*)parms;
  if (!contact) return;
  SYSTEMTIME st;
  GetLocalTime(&st);
  printf("Server %s finished at %02d:%02d:%02d\n",
    contact->srvname, st.wHour, st.wMinute, st.wSecond);
  fflush(stdout);
  contact->finished = true;

  //if (contact->htimer) {
  //  CancelWaitableTimer(contact->htimer);
  //  CloseHandle(contact->htimer);
  //  contact->htimer = NULL;
  //}
}

void QueueUserAPCWrapper(PAPCFUNC functionName, Contact* contact)
{
  QueueUserAPC(functionName, contact->hthread, (ULONG_PTR)contact);
}