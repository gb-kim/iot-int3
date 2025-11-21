#ifndef MCMDSTATUSREQ_H_
#define MCMDSTATUSREQ_H_

#include "IOPacketBase.h"

class MCmdStatusReq : public IOPacketBase
{
public:
    MCmdStatusReq();
    MCmdStatusReq(uint8_t slaveID);
    virtual ~MCmdStatusReq();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);
};

#endif // MCMDSTATUSREQ_H_
