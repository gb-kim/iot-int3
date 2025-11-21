#ifndef IOCMDREQ_H
#define IOCMDREQ_H

#include "packet/IOPacketBase.h"

class IOCmdReq : public IOPacketBase
{
public:
    enum { AO_CHANNEL_MAX = 16 };
    enum { DO_CHANNEL_MAX = 16 };
    enum { DLOOP_CHANNEL_MAX = 2 };

public:
    IOCmdReq();
    IOCmdReq(double ma[AO_CHANNEL_MAX], uint32_t digitalOut, uint32_t digitalLoop);
    virtual ~IOCmdReq();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);

    ////////////////////////////////////////////////////////////////////////////////
    void     SetAnalogOut(int8_t ch, double ma);
    double   GetAnalogOut(int8_t ch);

    void     SetAnalogOut(double ma[AO_CHANNEL_MAX]);
    void     GetAnalogOut(double ma[AO_CHANNEL_MAX]);

    ////////////////////////////////////////////////////////////////////////////////
    void     SetDigitalOut(uint32_t val)  { m_nDigitalOut = val;   }
    uint32_t GetDigitalOut()              { return m_nDigitalOut;  }

    void     SetDigitalLoop(uint32_t val) { m_nDigitalLoop = val;  }
    uint32_t GetDigitalLoop()             { return m_nDigitalLoop; }

    void     SetDigitalOutBit(int8_t ch, bool bVal);
    bool     GetDigitalOutBit(int8_t ch);

    void     SetDigitalLoopBit(int8_t ch, bool bVal);
    bool     GetDigitalLoopBit(int8_t ch);

    ////////////////////////////////////////////////////////////////////////////////
    void     SetUVLamp(uint8_t val)       { m_nUVLamp = val;       }
    uint8_t  GetUVLamp()                  { return m_nUVLamp;      }

private:
    double     m_fMA[AO_CHANNEL_MAX]; // ma range: 0.000ma ~ 24.000ma
    uint32_t   m_nDigitalOut;
    uint32_t   m_nDigitalLoop;
    uint8_t    m_nUVLamp; // uv lamp on/off cmd (0: off, 1: on)
};

#endif // IOCMDREQ_H
