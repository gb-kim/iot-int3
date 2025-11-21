#ifndef MCMDRES_H_
#define MCMDRES_H_

#include "IOPacketBase.h"

class MCmdRes : public IOPacketBase
{
public:
    typedef enum tagMotorStatus
    {
        STATUS_IDLE,
        STATUS_BUSY,
    } MotorStatus;

public:
    MCmdRes();
    MCmdRes(uint8_t slaveID, uint8_t cmdType);
    virtual ~MCmdRes();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);

    void     SetStatus(uint8_t status)     { m_nStatus = status;     }
    uint8_t  GetStatus()                   { return m_nStatus;       }

    void     SetErrorCode(uint8_t errCode) { m_nErrorCode = errCode; }
    uint8_t  GetErrorCode()                { return m_nErrorCode;    }

private:
    uint8_t    m_nStatus;
    uint8_t    m_nErrorCode;
};

#endif // MCMDRES_H_
