#include "BaseSerial.h"
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <QDebug>
#include "dw_types.h"
#include "LogUtil.h"

BaseSerial::BaseSerial() :
    m_bps(dwtype::BPS_9600),
    m_parity(dwtype::PARITYBITS_NONE),
    m_databits(dwtype::DATABITS_CS_8),
    m_stopbits(dwtype::STOPBITS_A)
{
#if (F_RUN_ON_WINDOWS)
    m_pPort = nullptr;
    //strcpy(m_devPath, "\\\\.\\COM14");
    strcpy(m_devPath, "COM1");
#else
    m_ttyfd = -1;
    strcpy(m_devPath, "/dev/ttyLIN");
#endif
}

void BaseSerial::setDevPath(char* szPath)
{
#if (F_RUN_ON_WINDOWS)
    strcpy(m_devPath, szPath);
#else
    sprintf(m_devPath, "/dev/%s", szPath);
#endif
}

int32_t BaseSerial::openPort()
{
#if (F_RUN_ON_WINDOWS)
    m_pPort = new QSerialPort();
    if (!m_pPort) return -1;

    m_pPort->setPortName(m_devPath);

    m_pPort->setBaudRate(m_bps);

    switch (m_parity)
    {
    case dwtype::PARITYBITS_NONE: m_pPort->setParity(QSerialPort::NoParity)  ; break;
    case dwtype::PARITYBITS_EVEN: m_pPort->setParity(QSerialPort::EvenParity); break;
    case dwtype::PARITYBITS_ODD : m_pPort->setParity(QSerialPort::OddParity) ; break;
    }

    switch (m_databits)
    {
    case dwtype::DATABITS_CS_7: m_pPort->setDataBits(QSerialPort::Data7); break;
    case dwtype::DATABITS_CS_8: m_pPort->setDataBits(QSerialPort::Data8); break;
    }

    switch (m_stopbits)
    {
    case dwtype::STOPBITS_A: m_pPort->setStopBits(QSerialPort::OneStop); break;
    case dwtype::STOPBITS_B: m_pPort->setStopBits(QSerialPort::TwoStop); break;
    }

    m_pPort->setFlowControl(QSerialPort::NoFlowControl);

    if (m_pPort->open(QIODevice::ReadWrite) == false)
    {
        delete m_pPort;
        m_pPort = nullptr;
        return -2;
    }

    m_pPort->clear(); // discard all data from output or input buffer

    return 0;

#else

    struct termios  newtio, oldtio;

    m_ttyfd = open(m_devPath, O_RDWR | O_NOCTTY); // | O_NONBLOCK);
    if (m_ttyfd < 0)
    {
        LOG_ERR("error: fail to open serial port(dve path: %s)", m_devPath);
        m_ttyfd = -1;
        return -1;
    }

    tcgetattr(m_ttyfd, &oldtio);
    memset(&newtio, 0, sizeof(newtio));

    switch (m_bps)
    {
    case dwtype::BPS_9600  : newtio.c_cflag = B9600  ; break;
    case dwtype::BPS_19200 : newtio.c_cflag = B19200 ; break;
    case dwtype::BPS_38400 : newtio.c_cflag = B38400 ; break;
    case dwtype::BPS_57600 : newtio.c_cflag = B57600 ; break;
    case dwtype::BPS_115200: newtio.c_cflag = B115200; break;
    case dwtype::BPS_230400: newtio.c_cflag = B230400; break;
    case dwtype::BPS_460800: newtio.c_cflag = B460800; break;
    case dwtype::BPS_921600: newtio.c_cflag = B921600; break;
    default                : newtio.c_cflag = B115200; break;
    }

    switch (m_parity)
    {
    case dwtype::PARITYBITS_NONE: break;
    case dwtype::PARITYBITS_EVEN: newtio.c_cflag |= PARENB           ; break;
    case dwtype::PARITYBITS_ODD : newtio.c_cflag |= (PARENB | PARODD); break;
    }

    switch (m_databits)
    {
    case dwtype::DATABITS_CS_7: newtio.c_cflag |= CS7; break;
    case dwtype::DATABITS_CS_8: newtio.c_cflag |= CS8; break;
    default                   : newtio.c_cflag |= CS8; break;
    }

    switch (m_stopbits)
    {
    case dwtype::STOPBITS_A: break;
    case dwtype::STOPBITS_B: newtio.c_cflag |= CSTOPB; break;
    }

    newtio.c_cflag |= (CREAD | CLOCAL);
    newtio.c_iflag = IGNPAR;
    newtio.c_oflag = 0;
    newtio.c_lflag = 0;
    newtio.c_cc[VTIME] = 1;
    newtio.c_cc[VMIN] = 0;

    tcflush(m_ttyfd, TCIFLUSH);
    tcsetattr(m_ttyfd, TCSANOW, &newtio);

    return 0;
#endif
}

int32_t BaseSerial::closePort()
{
#if (F_RUN_ON_WINDOWS)
    if (m_pPort)
    {
        m_pPort->close();
        delete m_pPort;
        m_pPort = nullptr;
    }
    return 0;
#else
    if (m_ttyfd != -1)
    {
        close(m_ttyfd);
        m_ttyfd = -1;
        DPRINTF("close serial port (dev: %s)\r\n", m_devPath);
    }
    return 0;
#endif
}

int32_t BaseSerial::sendData(char* pData, int32_t nData)
{
    clearPort(); // flush in/out buffer

#if (F_RUN_ON_WINDOWS)
    char     *ptr   = pData;
    int32_t  remain = nData;
    int32_t  len = 0;

    while (0 < remain)
    {
        len = static_cast<int32_t>(m_pPort->write(ptr, static_cast<qint64>(remain)));
        if (len == -1)
        {
            qDebug() << "serial write error...";
            break;
        }

        remain -= len;
        ptr    += len;
    }
    return 0;
#else
    char     *ptr   = pData;
    int32_t  remain = nData;
    int32_t  len = 0;

    while (0 < remain)
    {
        len = write(m_ttyfd, ptr, static_cast<uint32_t>(remain));
        while (1)
        {
            int  lsrstate;
            ioctl(m_ttyfd, TIOCSERGETLSR, &lsrstate);
            if (lsrstate)
            {
                break;
            }
        }

        remain -= len;
        ptr    += len;
    }
    return 0;
#endif
}

int32_t BaseSerial::recvData(char* pData, int32_t nData, int32_t opt)
{
#if (F_RUN_ON_WINDOWS)
    qint64   len = 0;
    int32_t  idx = 0;

    if (opt == 0)
    {
        len = m_pPort->read(pData, nData);
    }
    else if (opt == 1)
    {
        m_pPort->waitForReadyRead(200);
        while (1)
        {
            if (idx >= nData)
            {
                return idx;
            }

            len = m_pPort->read(&pData[idx], 1);

            if (len != 1)
            {
                //qDebug("[dbg] len: %d", static_cast<int32_t>(len));
                break;
            }
            idx++;
        }
        len = idx;
    }
    else if (opt == 2)
    {
        QByteArray rdata = m_pPort->readAll();
        while(m_pPort->waitForReadyRead(200))
        {
            rdata.append(m_pPort->readAll());
            if (rdata.length() >= 1)
                break;
        }

        len = rdata.length();
        if (len > nData)
        {
            qDebug("[warning] recv buffer is not enough (len: %d)", static_cast<int32_t>(len));
            return -1;
        }
        memcpy(pData, rdata.constData(), static_cast<size_t>(len));
    }

    return static_cast<int32_t>(len);
#else
    int32_t  len = 0;
    int32_t  idx = 0;

    if (opt == 0)
    {
        len = read(m_ttyfd, pData, nData);
    }
    else if (opt == 1)
    {
        while (1)
        {
            if (idx >= nData)
            {
                return idx;
            }

            len = read(m_ttyfd, &pData[idx], 1);

            if (len != 1)
            {
                //DPRINTF("[dbg] len: %d\r\n", len);
                break;
            }
            idx++;
        }
        len = idx;
    }
    else if (opt == 2)
    {
        fd_set   readfds;
        struct   timeval timeout;
        int32_t  remain = nData;

        while (remain > 0)
        {
            timeout.tv_sec = 0;
            timeout.tv_usec = 1000 * 50;

            FD_ZERO(&readfds);
            FD_SET(m_ttyfd , &readfds);

            switch (select(m_ttyfd + 1, &readfds, nullptr, nullptr, &timeout))
            {
            case -1:
                DPRINTF("select error (fd: %d)\r\n", m_ttyfd);
                return idx;
            case 0:
                //DPRINTF("serial read timeout (fd: %d)\r\n", m_ttyfd);
                return idx;
            default:
                len = read(m_ttyfd, &pData[idx], remain);
                break;
            }

            idx    += len;
            remain -= len;
        }
        len = idx;
    }

    return len;
#endif
}

void BaseSerial::clearPort()
{
#if (F_RUN_ON_WINDOWS)
    m_pPort->clear();
#else
    //tcflush(m_ttyfd, TCIFLUSH);
    tcflush(m_ttyfd, TCIOFLUSH);
#endif
}
