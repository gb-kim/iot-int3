#include "ModbusSettingModel.h"
#include "ConfigMngr.h"
#include <unistd.h>

ModbusSettingModel::ModbusSettingModel(QObject *parent) : QObject(parent)
  , m_nProtocolType(0)
  , m_nBaudrate(0)
{
    loadModbusInfo();
}

ModbusSettingModel* ModbusSettingModel::getInstance()
{
    static ModbusSettingModel  obj;
    return &obj;
}

void ModbusSettingModel::loadModbusInfo()
{
    QStringList modbusList = CONFIG->getModbusAddress();

    m_nListmbChannel1.clear();
    m_nListmbChannel2.clear();

    for(int i=0;i<2;i++)
    {
        if(modbusList.length() > 0)
        {
            QStringList addrList = modbusList.at(i).split("|");
            for(int j=addrList.length();j<5;j++)
                addrList << "0";

            switch(i)
            {
            case 0:
                for(int j=0;j<addrList.length();j++)
                    m_nListmbChannel1.append(addrList.at(j).toInt());
                break;

            case 1:
                for(int j=0;j<addrList.length();j++)
                    m_nListmbChannel2.append(addrList.at(j).toInt());
                break;
            }
        }
    }

    m_nProtocolType = CONFIG->getEtcValue("PROTOCOL").toInt();
    m_nBaudrate = CONFIG->getEtcValue("BAUDRATE").toInt();
    m_nDelayTime = CONFIG->getEtcValue("MODBUS DELAY").toInt();
    if(m_nDelayTime == 0)
    {
        m_nDelayTime = 500;
        emit delayTimeChanged();
    }
}

void ModbusSettingModel::saveModbusInfo()
{
    QString ch1Info;
    QString ch2Info;

    for(int i=0;i<E_MODBUS_DEV_LIMIT;i++)
    {
        ch1Info.append(QString::number(m_nListmbChannel1[i]));
        ch2Info.append(QString::number(m_nListmbChannel2[i]));

        if(i != 4)
        {
            ch1Info.append("|");
            ch2Info.append("|");
        }
    }

    LOG_DATA("start MODBUSSetting");
    CONFIG->setModbusInfoToJson(0, ch1Info);
    CONFIG->setModbusInfoToJson(1, ch2Info);

    CONFIG->setEtcInfoToJson("PROTOCOL", QString::number(m_nProtocolType));
    CONFIG->setEtcInfoToJson("BAUDRATE", QString::number(m_nBaudrate));
    CONFIG->setEtcInfoToJson("MODBUS DELAY", QString::number(m_nDelayTime));

    usleep(1000 * 1000);

    // exit(0);
    CONFIG->loadModbusInfoFromJson();  // For m_cModbusChanged = 0x0F;
}

void ModbusSettingModel::setModbusAddr(int type, int ch, int addr)
{
    if(type == 0)
        m_nListmbChannel1[ch] = addr;
    else
        m_nListmbChannel2[ch] = addr;
}

QList<int> ModbusSettingModel::getMbChannel1()
{
    return m_nListmbChannel1;
}

void ModbusSettingModel::setMbChannel1(QList<int> val)
{
    m_nListmbChannel1 = val;
}

QList<int> ModbusSettingModel::getMbChannel2()
{
    return m_nListmbChannel2;
}

void ModbusSettingModel::setMbChannel2(QList<int> val)
{
    m_nListmbChannel2 = val;
}

int ModbusSettingModel::getCommType()
{
    return m_nProtocolType;
}

void ModbusSettingModel::setCommType(int val)
{
    m_nProtocolType = val;
    emit commTypeChanged();
}

int ModbusSettingModel::getBaudrate()
{
    return m_nBaudrate;
}

void ModbusSettingModel::setBaudrate(int val)
{
    m_nBaudrate = val;
    emit baudrateChanged();
}

int ModbusSettingModel::getDelayTime()
{
    return m_nDelayTime;
}

void ModbusSettingModel::setDelayTime(int val)
{
    m_nDelayTime = val;
    emit delayTimeChanged();
}

