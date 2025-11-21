#ifndef CLIENT_H
#define CLIENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // 파일 관리 함수 헤더
#include <arpa/inet.h>
#include <sys/socket.h> // 소켓프로그래밍 함수선언
#include <mutex>


#include <QDebug>
#include <list>
#include <QByteArray>

#include <cstring>
#include <stropts.h>
#include <fcntl.h>
#include <stddef.h>
#include <sys/un.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <fstream>

#include "PacketSender.h"

using namespace std;

class Client
{
    enum { E_SOCKET_ERROR = 0 };
    enum { E_CONNECTION_LIMIT = 5 };
    enum { E_WRITE_BUFF_SIZE = 4096 };

public:
    Client();
    ~Client();

    void setDestInfo(string ip, int port, int mode);
    void updateDestIp(string ip);
    bool startClient(int count, int type, bool isDump, QString stackCode);

    string getIp();
    int getPort();
    int getRunMode();

private:
    mutex m_mtx;
    string m_sIp;
    int m_nPort;
    int m_nRunMode;
};

#endif // CLIENT_H
