#include "SystemSettingModel.h"
#include "ClientObject.h"

SystemSettingModel::SystemSettingModel(QObject *parent) : QObject(parent)
{
    m_SystemInfo = CONFIG->getSystemInfo();
    m_sUsbInfo = GVAR->GetUsbInfo();
}

SystemSettingModel* SystemSettingModel::getInstance()
{
    static SystemSettingModel  obj;
    return &obj;
}

/* INVOKABLE PUBLIC FUNCTION */
void SystemSettingModel::loadSystemInfo()
{
    m_SystemInfo = CONFIG->getSystemInfo();
}

void SystemSettingModel::loadUsbInfo()
{
    m_sUsbInfo = GVAR->GetUsbInfo();
    emit usbInfoChanged();
}

void SystemSettingModel::saveData()
{
    LOG_DATA("start SystemSetting");
    CONFIG->setSystemInfoToJson(m_SystemInfo);
    // CONFIG->loadSystemInfoFromJson(); // // Already declared "m_bSysInfoChanged = true;" in setSystemInfoToJson
    CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2);
}

/* PROPERTY GET FUNCTION */
QString SystemSettingModel::getCompanyCode()
{
    return m_SystemInfo.companyCode;
}

QString SystemSettingModel::getNtpIp()
{
    return m_SystemInfo.ntpIp;
}

QString SystemSettingModel::getNtpPort()
{
    return m_SystemInfo.ntpPort;
}

QString SystemSettingModel::getNtpTime()
{
    return m_SystemInfo.ntpTime;
}

QString SystemSettingModel::getGwModel()
{
    return m_SystemInfo.gwModel;
}

QString SystemSettingModel::getVersion()
{
    return m_SystemInfo.fwVer;
}

QString SystemSettingModel::getHash()
{
//    QString ret;
//    QString ret = m_SystemInfo.hashCode;//.toHex();
//    for(int i=0;i<hashCode.length(); i++)
//    {
//        ret.append(hashCode.at(i++));
//        ret.append(hashCode.at(i));
//        ret.append(" ");
//    }
    QString ret = dutil::getBianaryHashCode().toHex();
    return ret;
}

QString SystemSettingModel::getVerDate()
{
    QString ret = m_SystemInfo.verDate;
    ret = QString("%1/%2/%3 %4:%5")
            .arg(m_SystemInfo.verDate.left(4)).arg(m_SystemInfo.verDate.mid(4,2)).arg(m_SystemInfo.verDate.mid(6,2))
            .arg(m_SystemInfo.verDate.mid(8,2)).arg(m_SystemInfo.verDate.right(2));
    return ret;
}

QString SystemSettingModel::getManCode()
{
    return m_SystemInfo.manCode;
}

QString SystemSettingModel::getProtocol()
{
    return PROTOCOL_VER;
}

QStringList SystemSettingModel::getUsbInfo()
{
    return m_sUsbInfo;
}

void SystemSettingModel::setCompanyCode(QString val)
{
    m_SystemInfo.companyCode = val;
    emit companyCodeChanged();
}

void SystemSettingModel::setNtpIp(QString val)
{
    m_SystemInfo.ntpIp = val;
    emit ntpIpChanged();
}

void SystemSettingModel::setNtpPort(QString val)
{
    m_SystemInfo.ntpPort = val;
    emit ntpPortChanged();
}

void SystemSettingModel::setNtpTime(QString time)
{
    m_SystemInfo.ntpTime = time;
    emit ntpTimeChanged();
}

void SystemSettingModel::setGwModel(QString val)
{
    m_SystemInfo.gwModel = val;
    m_SystemInfo.fwVer = QString("%1-LUX-%2").arg(val).arg(SW_VER);
    emit gwModelChanged();
}

void SystemSettingModel::setUsbInfo(QStringList val)
{
    m_sUsbInfo = val;
    emit usbInfoChanged();
}
