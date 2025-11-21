#ifndef PACKETSENDER_H
#define PACKETSENDER_H

#include <unistd.h> // 파일 관리 함수 헤더
//#include <arpa/inet.h>
//#include <sys/socket.h> // 소켓프로그래밍 함수선언

#include <QByteArray>
#include <QMap>

#include "PacketBase.h"
#include "PacketParser.h"
#include "PacketType.h"
#include "TVER.h"
#include "TUPG.h"
#include "TTIM.h"
#include "TFCR.h"

#include "TDAH.h"
#include "TNOH.h"
#include "TOFH.h"
#include "TDDH.h"
#include "TCN2.h"


class PacketSender : public PacketBase
{
public:
    PacketSender(int socket, int type, int mode, bool isConnected, bool isDump, QString stackCode);

private:
    void PacketProcSendData(int sock, int type, bool isDump, QString stackCode);

    void PacketProcTTIM(int sock);
    void PacketProcTUPG(int sock);
    void PacketProcTVER(int sock, QString stackCode);
    void PacketProcTFCR(int sock, QString stackCode);

    void PacketProcTDAHtoTFDH();
    void PacketProcTDAH(int sock);
    void PacketProcTDAHForDisp(int sock);
    void PacketProcTNOH(int sock, QString stackCode);
    void PacketProcTOFH(int sock, bool isDump, QString stackCode);
    void PacketProcTDDH(int sock, bool isDump, QString stackCode);
    void PacketProcTFDH(int sock);
    void PacketProcTCN2(int sock, QString stackCode);

private:
    int m_nType;
    int m_nMode;
};

#endif // PACKETSENDER_H
