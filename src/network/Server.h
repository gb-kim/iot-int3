#ifndef SERVER_H
#define SERVER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // 파일 관리 함수 헤더
#include <arpa/inet.h>
#include <sys/socket.h> // 소켓프로그래밍 함수선언

#include <QDebug>
#include <list>
#include <QByteArray>

#include "PacketReceiver.h"

using namespace std;

class Server
{
    enum { E_SOCKET_ERROR = 0 };
    enum { E_CONNECTION_LIMIT = 5 };
    enum { E_WRITE_BUFF_SIZE = 4096 };
    enum { E_TIMEOUT = 30 };


    enum {
        E_MODE_VPN = 0,
        E_MODE_DCS,
    };

public:
    Server();

    void setServerInfo(string ip, int port, int mode);

    bool isRunning();
    void startServer();

private:
    void stopServer();

private:
    string m_sIp;
    int m_nPort;
    bool m_bIsRunning;
    int m_nRunMode;

    int m_nServSock;
};

#endif // SERVER_H
