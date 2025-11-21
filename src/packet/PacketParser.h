#ifndef PACKETPARSER_H_
#define PACKETPARSER_H_

#include <QDebug>
#include <stdint.h>
#include <string>
#include <list>
#include "CRC16.h"
#include "PacketType.h"

using namespace std;

typedef struct{
    int cmd;
    string companyCode;
    string stackCode;
    int len;
} PacketHeader;

typedef struct{
    char beginDateTime[10];
    char endDateTime[10];
} st_PDUM;

typedef struct{
    char type[3];
    char beginDateTime[10];
    char endDateTime[10];
} st_PDUH;

typedef struct{
    char password[16];
} st_PSEP;

typedef struct{
    char serverTime[12];
} st_PTIM_PSET;

typedef struct{
    char bodyData[144];
//    char type;
//    char ip_domain[40];
//    char port[5];
//    char path[50];
//    char id[10];
//    char pw[10];
//    char erverIp[15];
} st_PUPG;

typedef struct{
    char prevFacCode[5];
    char setFacCode[5];
} st_PFCC;

typedef struct{
    char facCode[5];
    char itemCode;
    double min;
    double max;
    double stdMin;
} st_PAST;

typedef struct{
    char dischargeCode[5];
    char preventionCode[5];
} st_PFRS;

typedef struct{
    char serverIp[16];
} st_PRSI;

// V 2.8
typedef struct{
    char sendType;
} st_PDAT;

typedef struct{
    char disWaitTime[3];
    char prevWaitTime[3];
} st_PODT;

class PacketParser
{
public:
    enum{
        E_NONE_ERROR = -1,
        E_CHECKSUM_ERROR = 0,
        E_LENGTH_ERROR,
        E_INVALID_DATE_ERROR,
        E_CMD_PERMISSION_DENIED_ERROR,
    };

public:
    PacketParser(char* recvData, int len, int mode);
    ~PacketParser() {}

    int isOk();
    PacketHeader getHeader();
    string getStack();
    st_PDUM getPDUM();
    st_PDUH getPDUH();
    st_PSEP getPSEP();
    st_PTIM_PSET getPTIM_PSET();
    st_PUPG getPUPG();
    st_PFCC getPFCC();
    list<st_PAST> getPAST();
    list<st_PFRS> getPFRS();
    st_PRSI getPRSI();

    st_PDAT getPDAT();
    st_PODT getPODT();

    char* getBodyData();

private:
    bool checkSum(char* recvData, int len);
    void parserRecvData(char* recvData, int len, int mode);

private:
    char* m_pBuf;
    int m_nErrCode = -1;

    PacketHeader recvHeader;
    st_PDUM m_PDUM;
    st_PDUH m_PDUH;
    st_PSEP m_PSEP;
    st_PTIM_PSET m_PTIM_PSET;
    st_PUPG m_PUPG;
    st_PFCC m_PFCC;

    list<st_PAST> m_PAST;
    list<st_PFRS> m_PFRS;

    st_PRSI m_PRSI;

    // V 3.0
    st_PDAT m_PDAT;
    st_PODT m_PODT;

    char bodyData[4];

};

#endif // PACKETPARSER_H_
