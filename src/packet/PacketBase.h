#ifndef PACKETBASE_H
#define PACKETBASE_H

#include <unistd.h> // 파일 관리 함수 헤더
#include <arpa/inet.h>
#include <sys/socket.h> // 소켓프로그래밍 함수선언

#include <QByteArray>

#include "DBMngr.h"

#include "PacketParser.h"
#include "PacketType.h"

class PacketBase
{
public:
    enum { E_READ_BUFF_SIZE = 4096 };
    // 공단 통신규격서에서는 30초 대기 하라고 되어있지만
    // 서버 과부화로 무응답일 때 30초 Blocking 되고
    // 만약 밀린 TDAH, TFDH, TOFH 명령어로
    // 2개 클라이언트가 둘 다 점유중(Blocking)일 때는
    // P계열 명령에 대한 T계열 응답도 막히기 때문에
    // 접속 됐다 안됐다 하는 상황에서 유연성이 떨어짐
    // 10초로 임시 수정 => LTE Router 무선 지연이 긴 환경을 고려하여 다시 30초로 변경
#if FEATURE_KECO_AUTHENTICATION_MODE
    enum { E_SOCKET_TIMEOUT = 30 };
#else
    enum { E_SOCKET_TIMEOUT = 30 };
#endif
    enum { E_RETRY_CNT = 2 };

    enum {
        E_ERROR = -3,
        E_NOT_RECV,
        E_SOCKET_CLOSED,
        E_NORMAL,   //  0
        E_NAK
    };

public:
    enum {
        E_MODE_VPN = 0,
        E_MODE_DCS,
    };
public:
    PacketBase() { m_dbMngr = new DBMngr(); };
    ~PacketBase() {m_dbMngr->close();delete m_dbMngr;};

    int PacketProcBase(int sock, QByteArray sendData, int id = -1);
    int PacketProcBaseDisp(int sock, QByteArray sendData, int id = -1);

    void SendEOT(int sock);
    void SendEOTDisp(int sock);

public:
    int m_nSocketFD;
    char m_cRecvData[PacketBase::E_READ_BUFF_SIZE] = {0x00, };

    DBMngr *m_dbMngr;
};

#endif // PACKETBASE_H
