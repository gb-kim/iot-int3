#ifndef MCMDSTOPREQ_H_
#define MCMDSTOPREQ_H_

#include "IOPacketBase.h"

class MCmdStopReq : public IOPacketBase
{
public:
    MCmdStopReq();
    MCmdStopReq(uint8_t slaveID);
    virtual ~MCmdStopReq();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);
};

#endif // MCMDSTOPREQ_H_
