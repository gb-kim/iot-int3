#ifndef IOCMDRES_H_
#define IOCMDRES_H_

#include "packet/IOPacketBase.h"

class IOCmdRes : public IOPacketBase
{
public:
    enum { AI_CHANNEL_MAX = 16 };
    enum { DI_CHANNEL_MAX = 16 };

public:
    IOCmdRes();
    IOCmdRes(double ma[AI_CHANNEL_MAX], double rtd, double tc, uint32_t digitalIn, uint8_t errCode);
    virtual ~IOCmdRes();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);

    ////////////////////////////////////////////////////////////////////////////////
    void     SetAnalogIn(int8_t ch, double ma);
    double   GetAnalogIn(int8_t ch);

    void     SetAnalogIn(double ma[AI_CHANNEL_MAX]);
    void     GetAnalogIn(double ma[AI_CHANNEL_MAX]);

    void     SetRtdTemperature(double temp)  { m_fRtdTemperature = temp; }
    double   GetRtdTemperature()             { return m_fRtdTemperature; }

    void     SetTcTemperature(double temp)   { m_fTcTemperature = temp;  }
    double   GetTcTemperature()              { return m_fTcTemperature;  }

    void     SetUVLampStatus(uint8_t status) { m_nUVLampStatus = status; }
    uint8_t  GetUVLampStatus()               { return m_nUVLampStatus;   }

    ////////////////////////////////////////////////////////////////////////////////
    void     SetDigitalIn(uint32_t val)      { m_nDigitalIn = val;       }
    uint32_t GetDigitalIn()                  { return m_nDigitalIn;      }

    void     SetDigitalInBit(int8_t ch, bool bVal);
    bool     GetDigitalInBit(int8_t ch);

    ////////////////////////////////////////////////////////////////////////////////
    void     SetErrorCode(uint8_t errCode)   { m_nErrorCode = errCode;   }
    uint8_t  GetErrorCode()                  { return m_nErrorCode;      }

private:
    double     m_fMA[AI_CHANNEL_MAX];
    double     m_fRtdTemperature; // rtd temperature
    double     m_fTcTemperature;  // thermocouple temperature
    uint8_t    m_nUVLampStatus;   // 0: off, 1: on
    uint32_t   m_nDigitalIn;
    uint8_t    m_nErrorCode;
};

#endif // IOCMDRES_H_
