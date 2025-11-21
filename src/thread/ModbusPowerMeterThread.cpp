#include "ModbusPowerMeterThread.h"
#include "ConfigMngr.h"
#include "GlobalVariable.h"
#include "CRC16_MODBUS.h"

ModbusPowerMeterThread::ModbusPowerMeterThread()
{
    m_nSlaveAddress = 1;
}

void ModbusPowerMeterThread::setDevice(QString portName)
{
    m_sPortName = portName;
//    if (!isRunning())
//        start();
}

bool ModbusPowerMeterThread::open(QSerialPort *serial)
{
    bool ret = true;
    serial->close();
    serial->setPortName(m_sPortName);
    serial->setParity(QSerialPort::NoParity);
    serial->setBaudRate(QSerialPort::Baud38400);    //  GIMAC-1000 Default Value : 38400
    serial->setDataBits(QSerialPort::Data8);
    serial->setStopBits(QSerialPort::OneStop);

    if (!serial->open(QIODevice::ReadWrite)) {
        qDebug() << Q_FUNC_INFO << __LINE__ << m_nSlaveAddress << m_sPortName << "device not open!!";
        ret = false;
    }
    return ret;
}

QByteArray ModbusPowerMeterThread::createInputRegisterCmd(int addr, int len)
{
    // QModbus 쓰레기값이 전송됨.
    // 급한대로 강제로 Input Register 명령어 생성해서 날림.
    QByteArray ret;
    ret.append(m_nSlaveAddress);   //    dev addr
    ret.append(0x04);   //  input regesiter
    if(addr == E_ADDR_POWER_M)
    {
        ret.append((char)0x00);
        ret.append((char)0x20);
    }
    else
    {
        ret.append((char)0x02);
        ret.append((char)0x12);
    }

    ret.append((char)0x00);
    ret.append((char)len);

    unsigned short chkSum = dutil::getCRC16_MODBUS(ret.data(), ret.length());
    ret.append(chkSum & 0x00FF);
    ret.append((chkSum & 0xFFFF) >> 8);
    return ret;
}

void ModbusPowerMeterThread::run()
{
    bool bStarted = false;
    QSerialPort serial;
    bool isOpen = open(&serial);

    while(!bStarted)
    {
        if(!isOpen)
            isOpen = open(&serial);
        else
        {
            QByteArray requestData = createInputRegisterCmd(E_ADDR_POWER_G, 1);
            qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.zzz") << Q_FUNC_INFO << __LINE__ << requestData.toHex();
            serial.write(requestData);
            if (serial.waitForBytesWritten(300))
            {
                if (serial.waitForReadyRead(1000))
                {
                    // read request
                    QByteArray requestData = serial.readAll();
                    while (serial.waitForReadyRead(100))
                        requestData += serial.readAll();

                    qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.zzz") << Q_FUNC_INFO << __LINE__ << requestData.toHex();

                    parserRecvData(requestData, E_ADDR_POWER_G);
                }
            }

            requestData.clear();
            requestData = createInputRegisterCmd(E_ADDR_POWER_M, 2);
            qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.zzz") << Q_FUNC_INFO << __LINE__ << requestData.toHex();

            serial.write(requestData);
            if (serial.waitForBytesWritten(300))
            {
                if (serial.waitForReadyRead(1000))
                {
                    // read request
                    QByteArray requestData = serial.readAll();
                    while (serial.waitForReadyRead(100))
                        requestData += serial.readAll();

                    qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.zzz") << Q_FUNC_INFO << __LINE__ << requestData.toHex();

                    parserRecvData(requestData, E_ADDR_POWER_M);
                }
            }
        }

        usleep(1000 * 1000);
    }
}

void ModbusPowerMeterThread::parserRecvData(QByteArray recvData, int recvType)
{
    QByteArray data = recvData.mid(0, recvData.length()-2);
    QByteArray recvChckSum = recvData.right(2);

    unsigned short chkSum = dutil::getCRC16_MODBUS(data.data(), data.length());

    if(((unsigned short)(recvChckSum.at(0)& 0x00FF) == (unsigned short)(chkSum & 0x00FF))
            && ((unsigned short)(recvChckSum.at(1)& 0x00FF) == (unsigned short)((chkSum & 0xFFFF) >> 8))
            && ((unsigned short)(recvData.at(1)& 0x00FF) == (unsigned short)0x0004))
    {
        int offset = 3;
        unsigned int recv;
        memset(&recv,0x00,sizeof(recv));

//        qDebug() << Q_FUNC_INFO << __LINE__ << recvData.toHex();
        if(recvType == E_ADDR_POWER_M)   //  30033
        {
            recv = data.at(offset++) << 24;
            recv = recv | ((data.at(offset++) & 0x000000FF) << 16);
            recv = recv | ((data.at(offset++)& 0x000000FF) << 8);
            recv = recv | (data.at(offset++) & 0x000000FF);

//            qDebug("%s %d %x", Q_FUNC_INFO, __LINE__, recv);
            GVAR->SetPowerMeterValue(recv);
        }
        else    //  30531
        {
            recv = recv | data.at(offset++) << 8;
            recv = recv | data.at(offset++);
            recv = recv & 0x0000FFFF;
//            qDebug("%s %d %x", Q_FUNC_INFO, __LINE__, recv);
            GVAR->SetPowerMeterValueGiga(recv);
        }
    }
}

