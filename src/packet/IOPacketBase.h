#ifndef IOPACKETBASE_H
#define IOPACKETBASE_H

#include <stdint.h>

#include "IOPacketType.h"

class IOPacketBase
{
public:
    IOPacketBase();
    IOPacketBase(uint8_t slaveID, uint8_t cmdType);
    virtual ~IOPacketBase();

    virtual int32_t  FromPacket(char *pData, int32_t nData);
    virtual bool     ToPacket(char *pData, int32_t &nData);

    void    SetSlaveID(uint8_t slaveID) { m_nSlaveID = slaveID; }
    uint8_t GetSlaveID()                { return m_nSlaveID;    }

    void    SetCmdType(uint8_t cmdType) { m_nCmdType = cmdType; }
    uint8_t GetCmdType()                { return m_nCmdType;    }

protected:
    uint8_t    m_nSlaveID; // rs485 slave id
    uint8_t    m_nCmdType;
    char       m_chk1;
    char       m_chk2;
};

#endif // IOPACKETBASE_H
