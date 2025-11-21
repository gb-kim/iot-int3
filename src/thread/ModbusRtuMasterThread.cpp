#include "ModbusRtuMasterThread.h"
#include "ConfigMngr.h"
#include "AnalogInputModel.h"
#include "CommonModel.h"
#include "GlobalVariable.h"
#include "MonitorCommModel.h"
#include "MonitorSystemLogModel.h"


#ifdef FEATURE_NEW_BOARD_INT_3
typedef struct _TData {
    unsigned int size;
    void* data;

} TData;

#define SERIAL_MAGIC 's' //8bit=0~0xff
#define TIOC_SIGNALLEVEL _IOW(SERIAL_MAGIC, 1, TData)
#endif

ModbusRtuMasterThread::ModbusRtuMasterThread()
{
    m_bIsStarted = true;
    m_nRtuSlaveAddrList.clear();
    m_nDelayTime = 500;
    m_bIsFirst = false;
}

ModbusRtuMasterThread::~ModbusRtuMasterThread()
{

}

void ModbusRtuMasterThread::setDevice(QString portName, int idx)
{
    m_sPortName = portName;
    m_nClientId = idx;
}

void ModbusRtuMasterThread::getRtuSlaveAddr()
{
    QString addr = ConfigMngr::getInstance()->getModbusAddress(m_nClientId-1);
    QStringList addrList = addr.split("|");

    m_nRtuSlaveAddrList.clear();

    m_nDelayTime = CONFIG->getEtcValue("MODBUS DELAY").toInt();

    foreach (auto a, addrList) {
        if(a != "0")
            m_nRtuSlaveAddrList.append(a.toInt());
    }
}

void ModbusRtuMasterThread::run()
{
    DPRINTF("ModbusRtuMasterThread thread has been started. [%s] \r\n"
            , m_sPortName.toStdString().c_str());

#ifdef FEATURE_NEW_BOARD_INT_3
    TData tdata;
    int32_t  fd;
    int mode = 2;
    tdata.size = sizeof(mode);
    tdata.data = &mode;
#endif

    while(true)
    {
        if(CONFIG->isChangedModbus(m_nClientId))
            getRtuSlaveAddr();

        modbus_t *ctx;
        ctx = modbus_new_rtu(m_sPortName.toStdString().c_str(), 9600, 'N', 8, 1);
        if (ctx == NULL) {
            qDebug("Unable to create the libmodbus context\n");
            continue;
        }

        if (modbus_connect(ctx) == -1) {
            qDebug("Connection failed: %s\n", modbus_strerror(errno));
            modbus_free(ctx);
            continue;
        }

        timeval tval;
        tval.tv_usec = 1000 * m_nDelayTime;
        modbus_set_response_timeout(ctx, &tval);

#ifdef FEATURE_NEW_BOARD_INT_3
//        modbus_set_debug(ctx,true);
        if(!m_bIsFirst)
        {
            m_bIsFirst = true;
            fd = modbus_get_socket(ctx);
            if (ioctl(fd, TIOC_SIGNALLEVEL, &tdata) < 0)
            {
                close(fd);
                continue;
            }
        }
#endif

        foreach(auto addr, m_nRtuSlaveAddrList)
        {
            if(addr != 0)
            {
                int portNum = E_SLAVE_CHANNEL_CNT_OLD;
                int slaveType = CONFIG->getSlaveType(QString::number(addr)).toInt();

                if (slaveType != dwtype::E_SLAVE_TYPE_CT8AI2)
                    portNum = E_SLAVE_CHANNEL_CNT;

                uint16_t tab_reg[portNum];
                memset(tab_reg, 0xFFFF, sizeof(tab_reg));
                modbus_set_slave(ctx, addr);

//                LOG_DATA("%s [send] addr : %d" , m_sPortName.toStdString().c_str(), addr);
//                qDebug("%s [send] addr : %d" , m_sPortName.toStdString().c_str(), addr);

                int rc = modbus_read_registers(ctx, 0, portNum, tab_reg);
                if(rc != -1)
                {
                    // if (portNum == E_SLAVE_CHANNEL_CNT_OLD)
                    // {
                    //     qDebug("%s, %d : [%d][%d][%d][%d][%d][%d][%d][%d][%d][%d]", m_sPortName.toStdString().c_str(), addr
                    //             , tab_reg[0], tab_reg[1], tab_reg[2], tab_reg[3], tab_reg[4]
                    //             , tab_reg[5], tab_reg[6], tab_reg[7], tab_reg[8], tab_reg[9]);
    
                    //     LOG_DATA("%s, [recv] addr : %d"
                    //             ", %d, %d, %d, %d, %d, %d, %d, %d, %d, %d"
                    //             , m_sPortName.toStdString().c_str(), addr
                    //             , tab_reg[0], tab_reg[1], tab_reg[2], tab_reg[3], tab_reg[4]
                    //             , tab_reg[5], tab_reg[6], tab_reg[7], tab_reg[8], tab_reg[9]);
                    // }
                    // else
                    // {
                    //     qDebug("%s, %d : [%d][%d][%d][%d][%d][%d][%d][%d][%d][%d][%d][%d][%d][%d][%d][%d]"
                    //             , m_sPortName.toStdString().c_str(), addr
                    //             , tab_reg[0], tab_reg[1], tab_reg[2], tab_reg[3]
                    //             , tab_reg[4], tab_reg[5], tab_reg[6], tab_reg[7]
                    //             , tab_reg[8], tab_reg[9], tab_reg[10], tab_reg[11]
                    //             , tab_reg[12], tab_reg[13], tab_reg[14], tab_reg[15]);
    
                    //     LOG_DATA("%s, [recv] addr : %d"
                    //             ", %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d"
                    //             , m_sPortName.toStdString().c_str(), addr
                    //             , tab_reg[0], tab_reg[1], tab_reg[2], tab_reg[3]
                    //             , tab_reg[4], tab_reg[5], tab_reg[6], tab_reg[7]
                    //             , tab_reg[8], tab_reg[9], tab_reg[10], tab_reg[11]
                    //             , tab_reg[12], tab_reg[13], tab_reg[14], tab_reg[15]);
                    // }


                    if(CommonModel::getInstance()->getPageName() == "commSlaveView")
                        showRecvModbusLog(addr, slaveType, portNum, tab_reg);

                    if(tab_reg[0] == 0xFFFF)
                        continue;

                    bool bTempLog = false;
                    QList<QVariant> qList;

                    double inputValue[E_SLAVE_CHANNEL_CNT] = {0x00,};
                    for(int i=0;i<portNum;i++)
                    {
                        double dVal = (double)tab_reg[i];
                        inputValue[i] = dVal;
                        if(dVal > 10000)
                            bTempLog = true;
                    }

                    appendOffset(addr, inputValue);

                    for(int i=0;i<portNum;i++)
                    {
                        double dVal = inputValue[i];
                        qList.append(dVal);
                    }

                    if(bTempLog)
                    {
                        if (portNum == E_SLAVE_CHANNEL_CNT_OLD)
                        {
                            LOG_DATA("[addr : %d]"
                                    ", %d, %d, %d, %d, %d, %d, %d, %d, %d, %d"
                                    , addr
                                    , tab_reg[0], tab_reg[1], tab_reg[2], tab_reg[3], tab_reg[4]
                                    , tab_reg[5], tab_reg[6], tab_reg[7], tab_reg[8], tab_reg[9]);
                            }
                        else
                        {
                            LOG_DATA("[addr : %d]"
                                    ", %d, %d, %d, %d, %d, %d, %d, %d"
                                    ", %d, %d, %d, %d, %d, %d, %d, %d"
                                    , addr
                                    , tab_reg[0], tab_reg[1], tab_reg[2], tab_reg[3], tab_reg[4]
                                    , tab_reg[5], tab_reg[6], tab_reg[7], tab_reg[8], tab_reg[9]
                                    , tab_reg[10], tab_reg[11], tab_reg[12], tab_reg[13], tab_reg[14]
                                    , tab_reg[15]);
                                    
                        }

                        MonitorSystemLogModel::getInstance()->setErrAlarm(MonitorSystemLogModel::E_ERR_CT_OVER_VOLTAGE);
                    }

                    // padding
                    for (int i=0; i<E_SLAVE_CHANNEL_CNT; i++)
                        qList.append(0);
                    
                    GVAR->setModbusData(addr, qList);
//                    for(int i=0;i<qMap.size();i++)
//                        qDebug() << m_nClientId << addr << i << qMap[i].toString();

                    if(CommonModel::getInstance()->isMonitored())
                    {
                        double modbusIn[dwtype::SLAVE_CH_MAX] = {0.0, };
                        int modCh = AnalogInputModel::getInstance()->getCurIndex();
                        if(addr == modCh)
                        {
                            for(int i=0;i<portNum;i++)
                                modbusIn[i] = qList[i].toDouble()/100;

                            AnalogInputModel::getInstance()->setModbusInputValue(modbusIn);
                        }
                    }
                }
            }
            usleep(1000 * m_nDelayTime);
        }
        modbus_close(ctx);
        modbus_free(ctx);
        usleep (1000 * 100);
    }
}

void ModbusRtuMasterThread::showRecvModbusLog(int addr, int slaveType, int len, uint16_t* data)
{
    QByteArray txt;
    QString curAddr = QString::number(addr);

    txt.append("Addr : " + curAddr + "\n");
    for (int i=0;i<len;i++)
    {
        QString value = QString::number(double(data[i])/100);
        int silkCh = i+1;

        if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI2)
        {
            if (i < 8)
                txt.append("CT-" + QString::number(i) + " : " + value);
            else if (i == 8)
                txt.append("Rtd(mA)-" + QString::number(i) + " : " + value);
            else if (i == 9)
                txt.append("CT(mA)-" + QString::number(i) + " : " + value);
        }
        else if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI8)
        {
            if (i < 8)
                txt.append("CT-" + QString::number(silkCh) + " : " + value);
            else
                txt.append("AI-" + QString::number(silkCh - 8) + " : " + value);
        }
        else if (slaveType == dwtype::E_SLAVE_TYPE_CT12AI4)
        {
            if (i < 12)
                txt.append("CT-" + QString::number(silkCh) + " : " + value);
            else
                txt.append("AI-" + QString::number(silkCh - 12) + " : " + value);
        }
        else if (slaveType == dwtype::E_SLAVE_TYPE_AI16)
        {
            txt.append("AI-" + QString::number(silkCh) + " : " + value);
        }

        if (silkCh != len)
        {
            if (silkCh % 6)
                txt.append(", ");
            else
                txt.append("\n");
        }
    }

    MonitorCommModel::getInstance()->recvSlaveData(curAddr, txt);
}



void ModbusRtuMasterThread::appendOffset(int ch, double *data)
{
    QList<st_analog_info> analogInfo = CONFIG->getAnalogInfo(ch);

    for (uint8_t i = 0; i < analogInfo.length(); i++)
    {
        data[i] = data[i] + (analogInfo.at(i).offset * 100);
    }
}
