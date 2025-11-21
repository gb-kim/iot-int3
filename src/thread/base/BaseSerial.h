#ifndef BASESERIAL_H
#define BASESERIAL_H

#include <stdint.h>
#include "dw_features.h"
#include "dw_types.h"

#if (F_RUN_ON_WINDOWS)
    #include <QtSerialPort/QSerialPort>
#else
    #include <termio.h>
#endif

class BaseSerial
{
public:
    BaseSerial();

    void setSpeed(dwtype::COM_BPS bps)              { m_bps = bps;           }
    void setParity(dwtype::COM_PARITYBITS parity)   { m_parity = parity;     }
    void setDatabits(dwtype::COM_DATABITS databits) { m_databits = databits; }
    void setStopbits(dwtype::COM_STOPBITS stopbits) { m_stopbits = stopbits; }

    void    setDevPath(char* szPath);
    int32_t openPort();
    int32_t closePort();
    int32_t sendData(char* pData, int32_t nData);
    int32_t recvData(char* pData, int32_t nData, int32_t opt=0);
    void    clearPort();

private:
    char         m_devPath[30];
    int32_t      m_bps;
    int32_t      m_parity;
    int32_t      m_databits;
    int32_t      m_stopbits;

protected:
#if (F_RUN_ON_WINDOWS)
    QSerialPort  *m_pPort;
#else
    int32_t      m_ttyfd;
#endif
};

#endif // BASESERIAL_H
