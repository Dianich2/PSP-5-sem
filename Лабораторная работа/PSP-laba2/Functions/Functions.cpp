#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include "Functions.h"


// Для работы с сокетами
std::string GetErrorMsgTextByCode(int code) {
	switch (code) {
	case WSAEINTR:								return "Работа функции прервана"; break;
	case WSAEACCES:								return "Разрешение отвергнуто"; break;
	case WSAEFAULT:								return "Ошибочный адрес"; break;
	case WSAEINVAL:								return "Ошибка в аргументе"; break;
	case WSAEMFILE:								return "Слишком много файлов открыто"; break;
	case WSAEWOULDBLOCK:					return "Ресурс временно недоступен"; break;
	case WSAEINPROGRESS:					return "Операция в процессе развития"; break;
	case WSAEALREADY:							return "Операция уже выполняется"; break;
	case WSAENOTSOCK:							return "Сокет задан неправильно"; break;
	case WSAEDESTADDRREQ:					return "Требуется адрес расположения"; break;
	case WSAEMSGSIZE:							return "Сообщение слишком длинное"; break;
	case WSAEPROTOTYPE:						return "Неправильный тип протокола для сокета"; break;
	case WSAENOPROTOOPT:					return "Ошибка в опции протокола"; break;
	case WSAEPROTONOSUPPORT:			return "Протокол не поддерживается"; break;
	case WSAESOCKTNOSUPPORT:			return "Тип сокета не поддерживается"; break;
	case WSAEOPNOTSUPP:						return "Операция не поддерживается"; break;
	case WSAEPFNOSUPPORT:					return "Тип протоколов не поддерживается"; break;
	case WSAEAFNOSUPPORT:					return "Тип адресов не поддерживается протоколом"; break;
	case WSAEADDRINUSE:						return "Адрес уже используется"; break;
	case WSAEADDRNOTAVAIL:				return "Запрошенный адрес не может быть использован"; break;
	case WSAENETDOWN:							return "Сеть отключена"; break;
	case WSAENETUNREACH:					return "Сеть не достижима"; break;
	case WSAENETRESET:						return "Сеть разорвала соединение"; break;
	case WSAECONNABORTED:					return "Программный отказ связи"; break;
	case WSAECONNRESET:						return "Связь восстановлена"; break;
	case WSAENOBUFS:							return "Не хватает памяти для буферов"; break;
	case WSAEISCONN:							return "Сокет уже подключен"; break;
	case WSAENOTCONN:							return "Сокет не подключен"; break;
	case WSAESHUTDOWN:						return "Нельзя выполнить send : сокет завершил работу"; break;
	case WSAETIMEDOUT:						return "Закончился отведенный интервал  времени"; break;
	case WSAECONNREFUSED:					return "Соединение отклонено"; break;
	case WSAEHOSTDOWN:						return "Хост в неработоспособном состоянии"; break;
	case WSAEHOSTUNREACH:					return "Нет маршрута для хоста"; break;
	case WSAEPROCLIM:							return "Слишком много процессов"; break;
	case WSASYSNOTREADY:					return "Сеть не доступна"; break;
	case WSAVERNOTSUPPORTED:			return "Данная версия недоступна"; break;
	case WSANOTINITIALISED:				return "Не выполнена инициализация WS2_32.DLL"; break;
	case WSAEDISCON:							return "Выполняется отключение"; break;
	case WSATYPE_NOT_FOUND:				return "Класс не найден"; break;
	case WSAHOST_NOT_FOUND:				return "Хост не найден"; break;
	case WSATRY_AGAIN:						return "Неавторизированный хост не найден"; break;
	case WSANO_RECOVERY:					return "Неопределенная  ошибка"; break;
	case WSANO_DATA:							return "Нет записи запрошенного типа"; break;
	case WSA_INVALID_HANDLE:			return "Указанный дескриптор события  с ошибкой"; break;
	case WSA_INVALID_PARAMETER:		return "Один или более параметров с ошибкой"; break;
	case WSA_IO_INCOMPLETE:				return "Объект ввода - вывода не в сигнальном состоянии"; break;
	case WSA_IO_PENDING:					return "Операция завершится позже"; break;
	case WSA_NOT_ENOUGH_MEMORY:		return "Не достаточно памяти"; break;
	case WSA_OPERATION_ABORTED:		return "Операция отвергнута"; break;
	case WSAEINVALIDPROCTABLE:		return "Ошибочный сервис"; break;
	case WSAEINVALIDPROVIDER:			return "Ошибка в версии сервиса"; break;
	case WSAEPROVIDERFAILEDINIT:	return "Невозможно инициализировать сервис"; break;
	case WSASYSCALLFAILURE:				return "Аварийное завершение системного вызова"; break;
	}
	return "ERROR";
}


std::string SetErrorMsgText(std::string msgText, int code) {
	return msgText + GetErrorMsgTextByCode(code);
}

bool GetRequestFromClient(char* name, short port, struct sockaddr* from, int* flen) {
	int  lb = 0;
	char ibuf[50];
	while (true) {
		memset(from, 0, *flen);
		if ((lb = recvfrom(port, ibuf, sizeof(ibuf), NULL, from, flen)) == SOCKET_ERROR) {
			if (WSAGetLastError() == WSAETIMEDOUT) {
				return false;
			}
			throw  SetErrorMsgText("recv:", WSAGetLastError());
		}
		ibuf[lb] = '\0';
		return strcmp(ibuf, name) == 0;
	}
}


bool PutAnswerToClient(char* name, short port, struct sockaddr* to, int* lto) {
	int lobuf = 0;
	bool trying;
	if ((trying = sendto(port, name, strlen(name) + 1, NULL, to, *lto)) == SOCKET_ERROR) {
		throw  SetErrorMsgText("sendto:", WSAGetLastError());
	}
	return trying;
}

bool GetServer(char* call, short port, struct sockaddr* from, int* flen) {
	char buf[200];
	int optval = 1;
	int sendlen = 0;
	int recvlen = 0;
	DWORD timeout = 5000;

		((SOCKADDR_IN*)from)->sin_family = AF_INET;
		((SOCKADDR_IN*)from)->sin_port = htons(2000);
		((SOCKADDR_IN*)from)->sin_addr.s_addr = INADDR_BROADCAST;


		if (setsockopt(port, SOL_SOCKET, SO_BROADCAST, (char*)&optval, sizeof(int)) == SOCKET_ERROR) {
			throw  SetErrorMsgText("opt:", WSAGetLastError());
		}
		if (setsockopt(port, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(int)) == SOCKET_ERROR)
			throw  SetErrorMsgText("setsocketopt:", WSAGetLastError());

		if ((sendlen = sendto(port, call, strlen(call) + 1, NULL, from, *flen)) == SOCKET_ERROR) {
			throw  SetErrorMsgText("sendto:", WSAGetLastError());
		}

		while (true) {
			memset(buf, 0, sizeof(buf));
			if ((recvlen = recvfrom(port, buf, sizeof(buf), NULL, from, flen)) == SOCKET_ERROR) {
				if (WSAGetLastError() == WSAETIMEDOUT) {
					return false;
				}
				else {
					throw SetErrorMsgText("recvfrom: ", WSAGetLastError());
				}
			}
			buf[recvlen] = '\0';
			return strstr(buf, call) != nullptr;
			//return strcmp(call, buf) == 0;
		}
}

bool GetServerByName(char* name, char* call, struct sockaddr* from, int* flen) {
	hostent* serv = gethostbyname(name);
	if (serv == NULL) {
		return false;
	}
	SOCKET sS;
	if ((sS = socket(AF_INET, SOCK_DGRAM, NULL)) == INVALID_SOCKET) {
		throw  SetErrorMsgText("socket:", WSAGetLastError());
	}

	SOCKADDR_IN server;
	server.sin_family = AF_INET;
	server.sin_port = htons(2000);
	server.sin_addr = *(in_addr*)(serv->h_addr);
	memcpy(from, &server, sizeof(server));
	*flen = sizeof(server);

	bool res = GetServer(call, sS, (SOCKADDR*)&server, flen);

	closesocket(sS);

	return res;
}





// Для работы с именованными каналами
std::string GetNamedPipeErrorTextByCode(DWORD code) {
	switch (code) {
	case ERROR_SUCCESS:                   return "Операция завершена успешно";
	case ERROR_FILE_NOT_FOUND:            return "Именованный канал не найден";
	case ERROR_PATH_NOT_FOUND:            return "Путь к каналу не найден";
	case ERROR_ACCESS_DENIED:             return "Доступ запрещен";
	case ERROR_INVALID_HANDLE:            return "Неверный дескриптор";
	case ERROR_BROKEN_PIPE:               return "Канал разорван";
	case ERROR_PIPE_BUSY:                 return "Канал занят";
	case ERROR_NO_DATA:                   return "Канал закрыт";
	case ERROR_PIPE_NOT_CONNECTED:        return "Канал не подключен";
	case ERROR_PIPE_CONNECTED:            return "Канал уже подключен";
	case ERROR_PIPE_LISTENING:            return "Канал в режиме прослушивания";
	case ERROR_SEM_TIMEOUT:               return "Таймаут операции";
	case ERROR_IO_INCOMPLETE:             return "Асинхронная операция не завершена";
	case ERROR_IO_PENDING:                return "Асинхронная операция выполняется";
	case ERROR_INVALID_PARAMETER:         return "Неверный параметр";
	case ERROR_INSUFFICIENT_BUFFER:       return "Недостаточно буфера";
	case ERROR_MORE_DATA:                 return "Доступно больше данных";
	case ERROR_OPERATION_ABORTED:         return "Операция прервана";
	case ERROR_NO_MORE_ITEMS:             return "Нет больше элементов";
	case ERROR_NOT_ENOUGH_MEMORY:         return "Недостаточно памяти";
	case ERROR_OUTOFMEMORY:               return "Недостаточно памяти";
	case ERROR_HANDLE_EOF:                return "Достигнут конец файла/канала";
	case ERROR_CONNECTION_REFUSED:        return "Подключение отклонено";
	case ERROR_BAD_PIPE:                  return "Неверный канал";
	}
	return "ERROR";
}

std::string SetPipeError(std::string msgText, int code) {
	return msgText + GetNamedPipeErrorTextByCode(code);
}


// Для работы с Mailslot
std::string GetMailslotErrorTextByCode(DWORD code) {
	switch (code) {
	case ERROR_SUCCESS:                   return "Операция завершена успешно";
	case ERROR_FILE_NOT_FOUND:            return "Mailslot не найден";
	case ERROR_PATH_NOT_FOUND:            return "Путь к Mailslot не найден";
	case ERROR_ACCESS_DENIED:             return "Доступ запрещен";
	case ERROR_INVALID_HANDLE:            return "Неверный дескриптор";
	case ERROR_INVALID_NAME:              return "Неверное имя Mailslot";
	case ERROR_BAD_PATHNAME:              return "Неверный путь";
	case ERROR_FILENAME_EXCED_RANGE:      return "Имя файла слишком длинное";
	case ERROR_NO_DATA:                   return "Нет данных в Mailslot";
	case ERROR_HANDLE_EOF:                return "Достигнут конец Mailslot";
	case ERROR_SEM_TIMEOUT:               return "Таймаут операции";
	case ERROR_IO_INCOMPLETE:             return "Асинхронная операция не завершена";
	case ERROR_IO_PENDING:                return "Асинхронная операция выполняется";
	case ERROR_INVALID_PARAMETER:         return "Неверный параметр";
	case ERROR_INSUFFICIENT_BUFFER:       return "Недостаточно буфера";
	case ERROR_MORE_DATA:                 return "Доступно больше данных";
	case ERROR_OPERATION_ABORTED:         return "Операция прервана";
	case ERROR_NOT_ENOUGH_MEMORY:         return "Недостаточно памяти";
	case ERROR_OUTOFMEMORY:               return "Недостаточно памяти";
	case ERROR_CONNECTION_REFUSED:        return "Подключение отклонено";
	case ERROR_BAD_NETPATH:               return "Неверный сетевой путь";
	case ERROR_NETWORK_ACCESS_DENIED:     return "Доступ к сети запрещен";
	case ERROR_BAD_NET_NAME:              return "Неверное сетевое имя";
	case ERROR_NETNAME_DELETED:           return "Сетевое имя удалено";
	case ERROR_NETWORK_BUSY:              return "Сеть занята";
	case ERROR_REQ_NOT_ACCEP:             return "Запрос не принят";
	case ERROR_PIPE_BUSY:                 return "Mailslot занят";
	case ERROR_NO_SYSTEM_RESOURCES:       return "Недостаточно системных ресурсов";
	case ERROR_TOO_MANY_OPEN_FILES:       return "Слишком много открытых файлов";
	case ERROR_SHARING_VIOLATION:         return "Нарушение совместного доступа";
	case ERROR_INVALID_ADDRESS:           return "Неверный адрес";
	case ERROR_BAD_COMMAND:               return "Неверная команда";
	case ERROR_WRITE_FAULT:               return "Ошибка записи";
	case ERROR_READ_FAULT:                return "Ошибка чтения";
	case ERROR_GEN_FAILURE:               return "Общая ошибка устройства";
	case ERROR_OPEN_FAILED:               return "Не удалось открыть Mailslot";
	case ERROR_CANNOT_MAKE:               return "Не удалось создать Mailslot";
	case ERROR_CANT_ACCESS_FILE:          return "Не удалось получить доступ к файлу";
	}
	return "ERROR";
}

std::string SetMailslotError(std::string msgText, int code) {
	return msgText + " - " + GetMailslotErrorTextByCode(code);
}