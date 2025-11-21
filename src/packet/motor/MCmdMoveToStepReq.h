#ifndef MCMDMOVETOSTEPREQ_H_
#define MCMDMOVETOSTEPREQ_H_

#include "IOPacketBase.h"

class MCmdMoveToStepReq : public IOPacketBase
{
public:
    MCmdMoveToStepReq();
    MCmdMoveToStepReq(uint8_t slaveID, uint8_t dir, uint32_t stepCount);
    virtual ~MCmdMoveToStepReq();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);

    void     SetDir(uint8_t dir) { m_nDir = dir;  }
    uint8_t  GetDir()            { return m_nDir; }

    void     SetStepCount(uint32_t stepCount) { m_nStepCount = stepCount; }
    uint32_t GetStepCount()                   { return m_nStepCount;      }

private:
    uint8_t    m_nDir;
    uint32_t   m_nStepCount;
};

#endif // MCMDMOVETOSTEPREQ_H_
