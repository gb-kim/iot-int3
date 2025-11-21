#ifndef MCMDMOVEREQ_H_
#define MCMDMOVEREQ_H_

#include "IOPacketBase.h"

class MCmdMoveReq : public IOPacketBase
{
public:
    MCmdMoveReq();
    MCmdMoveReq(uint8_t slaveID, uint8_t dir);
    virtual ~MCmdMoveReq();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);

    void     SetDir(uint8_t dir) { m_nDir = dir;  }
    uint8_t  GetDir()            { return m_nDir; }

private:
    uint8_t    m_nDir;
};

#endif // MCMDMOVEREQ_H_
