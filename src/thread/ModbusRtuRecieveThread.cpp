#include "ModbusRtuRecieveThread.h"
#include "ConfigMngr.h"
#include "GlobalVariable.h"
#include "CRC16_MODBUS.h"
#include "CommonModel.h"
#include "AnalogInputModel.h"
#include "MonitorCommModel.h"

ModbusRtuRecieveThread::ModbusRtuRecieveThread()
{
    m_stCoeff.clear();

    for(int i=1;i<5;i++)
    {
        for(int j=0;j<E_MAP_MAX-1;j++)
        {
            st_coeff tmp;
            tmp.slaveId = i;
            tmp.channel = j;
            tmp.A = 0.0;
            tmp.B = 0.0;
            tmp.offset = 0.0;
            m_stCoeff.append(tmp);
        }
    }

    m_nProtocolType = CONFIG->getEtcValue("PROTOCOL").toInt();    // 0 : modbus, 1 : receive signal
    m_nBaudrate = CONFIG->getEtcValue("BAUDRATE").toInt();            // 0 : 9600, 1 : 115200
}

void ModbusRtuRecieveThread::setDevice(QString portName, int idx)
{
    m_sPortName = portName;
    m_nClientId = idx;
}

//void ModbusRtuRecieveThread::startSender(QString portName, int idx)
//{
//    m_sPortName = portName;
//    m_nClientId = idx;
//    if (!isRunning())
//        start();
//}

void ModbusRtuRecieveThread::getSlaveAddr()
{
    QString addr = ConfigMngr::getInstance()->getModbusAddress(m_nClientId-1);
    QStringList addrList = addr.split("|");
    if(addrList.length() != 4)
        addrList << "0" << "0" << "0"<< "0";

    m_nSlaveAddress.clear();
    foreach (auto a, addrList) {
        m_nSlaveAddress.append(a.toInt());
    }
}

bool ModbusRtuRecieveThread::open(QSerialPort *serial)
{
    bool ret = true;
    serial->close();
    serial->setPortName(m_sPortName);
    serial->setParity(QSerialPort::NoParity);
    if(m_nBaudrate == 0)
        serial->setBaudRate(QSerialPort::Baud9600);
    else
        serial->setBaudRate(QSerialPort::Baud115200);

    serial->setDataBits(QSerialPort::Data8);
    serial->setStopBits(QSerialPort::OneStop);

    if (!serial->open(QIODevice::ReadWrite)) {
//        qDebug() << Q_FUNC_INFO << __LINE__ << m_nClientId << m_nSlaveAddress << m_sPortName << "device not open!!";
        ret = false;
    }
    return ret;
}

QByteArray ModbusRtuRecieveThread::createInputRegisterCmd(int addr)
{
    // QModbus 쓰레기값이 전송됨.
    // 급한대로 강제로 Input Register 명령어 생성해서 날림.
    QByteArray ret;
    ret.append(addr);   //
    ret.append(CMD_INPUT_REGISTER);
    ret.append((char)0x00);
    ret.append((char)0x00); //  start addr
    ret.append((char)0x00);
    ret.append(E_MAP_MAX);  //  end addr

    unsigned short chkSum = dutil::getCRC16_MODBUS(ret.data(), ret.length());
    ret.append(chkSum & 0x00FF);
    ret.append((chkSum & 0xFFFF) >> 8);
    return ret;
}

void ModbusRtuRecieveThread::run()
{
    DPRINTF("ModbusRtuRecieveThread thread has been started. [%s] \r\n"
            , m_sPortName.toStdString().c_str());

    bool bStarted = false;
    QSerialPort serial;
#if (!F_RUN_ON_WINDOWS)
    bool isOpen = open(&serial);
#endif

    int nInterval = 3000;
    QByteArray requestData;

    while(!bStarted)
    {
#if (F_RUN_ON_WINDOWS)
#if 0
        // QMap<int, QVariant> qMap;
        QList<QVariant> qList;
        QByteArray tmpData;
//        tmpData.append(rand() % 20);
//        tmpData.append(rand() % 99);

//        tmpData.append(rand() % 20);
//        tmpData.append(rand() % 99);

//        tmpData.append(rand() % 20);
//        tmpData.append(rand() % 99);

//        tmpData.append(rand() % 20);
//        tmpData.append(rand() % 99);

//        tmpData.append(rand() % 20);
//        tmpData.append(rand() % 99);

//        tmpData.append(rand() % 20);
//        tmpData.append(rand() % 99);

//        tmpData.append(rand() % 20);
//        tmpData.append(rand() % 99);

//        tmpData.append(rand() % 20);
//        tmpData.append(rand() % 99);

        // RTD
//        tmpData.append(0x0A);
//        tmpData.append(0x5E);


        // 1.1
        tmpData.append((char)0x00);
        tmpData.append(0x6e);

        tmpData.append((char)0x00);
        tmpData.append(0x6e);

        tmpData.append((char)0x00);
        tmpData.append(0x6e);

        tmpData.append((char)0x00);
        tmpData.append(0x6e);

        tmpData.append((char)0x00);
        tmpData.append(0x6e);

        tmpData.append((char)0x00);
        tmpData.append(0x6e);

        tmpData.append((char)0x00);
        tmpData.append(0x6e);

        tmpData.append((char)0x00);
        tmpData.append(0x6e);

        tmpData.append((char)0x02);
        tmpData.append((char)0x00);

        tmpData.append((char)0x01);
        tmpData.append((char)0x00);

//        static int nnnn = 0;

//        nnnn += 20;

//        for(int i=0;i<20;i++)
//        {
//            if((i%2)==0)
//                tmpData.append((char)0x00);
//            else
//                tmpData.append(nnnn);
//        }


        m_stCoeff.clear();
        m_stCoeff = CONFIG->getSlaveCoefficient();

        int offset = 0;
        for(int i=0;i<8;i++)    //   RTD 값은 교정 진행 안함.
        {
            int recv;
            recv = tmpData.at(offset++) << 8;
            recv += tmpData.at(offset++);
    //        AnalogInputLinearity(i, recv);
//            if(i<dwtype::AI_CH_MAX)
//                AnalogInputLinearity(1, i, recv);

            // qMap[i] = (double)recv;
            qList[i] = (double)recv;
        }

        // 8
        uint16_t recv;
        recv = tmpData.at(offset++) << 8;
        recv += tmpData.at(offset++);

        QString tmp;
        if(recv & 0x8000)
        {
            recv -= 0x8000;
            tmp.push_front("-");
        }

        tmp.append(QString::number(recv));
        // qMap[8] = tmp;
        qList[8] = tmp;

        // 9
        recv = tmpData.at(offset++) << 8;
        recv += tmpData.at(offset++);
        tmp.clear();
        if(recv & 0x8000)
        {
            recv -= 0x8000;
            tmp.push_front("-");
        }

        tmp.append(QString::number(recv));
        // qMap[9] = tmp;
        qList[9] = tmp;

        // GVAR->setModbusData(m_nClientId, qMap);
        GVAR->setModbusData(m_nClientId, qList);

        // if(CommonModel::getInstance()->getPageName() == "analogSetting"
        //         || CommonModel::getInstance()->getPageName() == "hiddenDataMonitoringMenu"
        //         || CommonModel::getInstance()->getPageName() == "factoryAnalogSettingSlave"
        //         || CommonModel::getInstance()->getPageName() == "factorySlaveDiagram")
        if(CommonModel::getInstance()->isMonitored())
        {
            double modbusIn[dwtype::AI_CH_MAX] = {0.0, };
            for(int i=0;i<dwtype::AI_CH_MAX;i++)
            {
                // modbusIn[i] = qMap[i].toDouble()/100;
                modbusIn[i] = qList[i].toDouble()/100;
//                qDebug() << Q_FUNC_INFO << __LINE__ << modbusIn[i];
            }



            // AnalogInputModel::getInstance()->setAnalogInputValue(modbusIn);
            AnalogInputModel::getInstance()->setModbusInputValue(modbusIn);
            // AnalogInputModel::getInstance()->setSlaveCh8(qMap[8].toDouble()/100);
            // AnalogInputModel::getInstance()->setSlaveCh9(qMap[9].toDouble()/100);
            // AnalogInputModel::getInstance()->setSlaveCh8(qList[8].toDouble()/100);
            // AnalogInputModel::getInstance()->setSlaveCh9(qList[9].toDouble()/100);
        }

        if(CommonModel::getInstance()->getPageName() == "commSlaveView")
        {
            MonitorCommModel::getInstance()->recvSlaveData("1", tmpData);
        }

        usleep(1000 * nInterval);
#endif
#else
        if(!isOpen)
            isOpen = open(&serial);
        else
        {
            if(CONFIG->isChangedAnalogInput(m_nClientId))
            {
                m_stCoeff.clear();
                m_stCoeff = CONFIG->getSlaveCoefficient();
            }

            {
                nInterval = 100;
                if (serial.waitForReadyRead(1000))
                {
                    // read request
                    QByteArray requestData = serial.readAll();
                    while (serial.waitForReadyRead(1000))
                        requestData += serial.readAll();

                    int len = requestData.length();
                    int offset = 0;

                    while(len > 0)
                    {
                        QByteArray sepData = requestData.mid(offset, 25);

                        if(sepData.length() == 25)
                        {
                            if(sepData.at(0) == 0x04)
                                qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.zzz") << Q_FUNC_INFO << __LINE__ << sepData.toHex() << "\n";
                            else
                                qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.zzz") << Q_FUNC_INFO << __LINE__ << sepData.toHex();

                            if(CommonModel::getInstance()->getPageName() == "commSlaveView")
                            {
                                MonitorCommModel::getInstance()->recvSlaveData(QString::number(sepData.at(0)), sepData, 1);
                            }

                            parserRecvData(sepData);
                        }

                        len -= 25;
                        offset += 25;
                    }
                }
            }
        }
        usleep(1000 * nInterval);
#endif

    }
}

void ModbusRtuRecieveThread::AnalogInputLinearity(int slaveId, int channel, int &Value)
{

    foreach(auto coeff, m_stCoeff)
    {
        if((coeff.slaveId == slaveId) && (coeff.channel == channel))
        {
            Value = (coeff.A * 100) + (coeff.B * (Value - (coeff.offset*100)));
            break;
        }
    }
}


void ModbusRtuRecieveThread::parserRecvData(QByteArray recvData)
{
    QByteArray data = recvData.mid(0, recvData.length()-2);
    QByteArray recvChckSum = recvData.right(2);

    unsigned short chkSum = dutil::getCRC16_MODBUS(data.data(), data.length());

//    qDebug("%s %d [%02x:%02x][%02x:%02x]", Q_FUNC_INFO, __LINE__, recvChckSum.at(0)& 0x00FF, chkSum & 0x00FF
//           , recvChckSum.at(1)& 0x00FF, (chkSum & 0xFFFF) >> 8);

    if(((unsigned short)(recvChckSum.at(0)& 0x00FF) == (unsigned short)(chkSum & 0x00FF))
            && ((unsigned short)(recvChckSum.at(1)& 0x00FF) == (unsigned short)((chkSum & 0xFFFF) >> 8)))
    {
        int slaveId = data.at(0);
        QList<QVariant> qList;
        int len = data.at(2) / 2;
        int offset = 3;

        for(int i=0;i<len;i++)
        {
            int recv;
            recv = data.at(offset++) << 8;
            recv += data.at(offset++);
//            if(i<dwtype::AI_CH_MAX)
//                AnalogInputLinearity(slaveId, i, recv);
            qList[i] = (double)recv;
        }

        GVAR->setModbusData(slaveId, qList);
//        for(int i=0;i<qMap.size();i++)
//            qDebug() << m_nClientId << channel << i << qMap[i].toString();

        if(CommonModel::getInstance()->isMonitored())
        {
            double modbusIn[dwtype::AI_CH_MAX] = {0.0, };
            int modCh = AnalogInputModel::getInstance()->getCurIndex();
            if(slaveId == modCh)
            {
                for(int i=0;i<dwtype::AI_CH_MAX;i++)
                    modbusIn[i] = qList[i].toDouble()/100;

                AnalogInputModel::getInstance()->setModbusInputValue(modbusIn);
            }
        }
    }
}


