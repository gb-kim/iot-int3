#ifndef PACKET_H
#define PACKET_H

#include <unistd.h> // 파일 관리 함수 헤더
#include <arpa/inet.h>
#include <sys/socket.h> // 소켓프로그래밍 함수선언

#include <QByteArray>

#include "PacketBase.h"
#include "PacketParser.h"
#include "PacketType.h"
#include "PSEP.h"
#include "PTIM.h"
#include "PUPG.h"
#include "PFST.h"
#include "PFCC.h"
#include "PAST.h"
#include "TFCR.h"
#include "PFRS.h"
#include "PRSI.h"
#include "PSET.h"

// V 2.8
#include "TOFH.h"
#include "TNOH.h"
#include "PDUH.h"
#include "PDAT.h"
#include "PODT.h"
#include "TCN2.h"
#include "PRBT.h"

class PacketReceiver : public PacketBase
{
public:
    PacketReceiver(int socket, char* recvData, int len, int mode = PacketBase::E_MODE_VPN);

private:
    void PacketProcRecvData(int sock, char* recvData, int len, int mode);

    void PacketProcPFST(int sock, PacketParser parser);
    void PacketProcPSEP(int sock, PacketParser parser);
    void PacketProcPTIM(int sock, PacketParser parser);
    void PacketProcPUPG(int sock, PacketParser parser);
    void PacketProcPVER(int sock, PacketParser parser);
    void PacketProcPSET(int sock, PacketParser parser);
    void PacketProcPFCC(int sock, PacketParser parser);
    void PacketProcPAST(int sock, PacketParser parser);
    void PacketProcPFCR(int sock, PacketParser parser);
    void PacketProcPFRS(int sock, PacketParser parser);
    void PacketProcPRSI(int sock, PacketParser parser);

    // V 3.0
    void PacketProcPDUH(int sock, PacketParser parser);
    void PacketProcPDAT(int sock, PacketParser parser);
    void PacketProcPODT(int sock, PacketParser parser);
    void PacketProcPCN2(int sock, PacketParser parser);
    void PacketProcPRBT(int sock);
};

#endif // PACKET_H

