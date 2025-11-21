#include "HiddenInitModel.h"
#include "LogUtil.h"
#include "FileUtil.h"
#include "ConfigMngr.h"
#include "GlobalVariable.h"
#include "AnalogInputModel.h"
#include "AutoSettingModel.h"
#include "CommonModel.h"

HiddenInitModel::HiddenInitModel(QObject *parent) : QObject(parent)
{
    m_strPath = "";
    m_nDebuggingPort = CONFIG->getDebuggingPort();
    m_qProc = new QProcess;
    m_nFactoryUpdateStatus = 0;
    connect(m_qProc, SIGNAL(readyReadStandardOutput()), this, SLOT(slotReadyReadStandardOutput()));
    connect(m_qProc, SIGNAL(readyReadStandardError()), this, SLOT(slotReadyReadStandardError()));
    connect(m_qProc, SIGNAL(finished(int, QProcess::ExitStatus)), this, SLOT(slotFinished(int, QProcess::ExitStatus)));
    connect(m_qProc, SIGNAL(error(QProcess::ProcessError)), this, SLOT(slotError(QProcess::ProcessError)));
}

HiddenInitModel* HiddenInitModel::getInstance()
{
    static HiddenInitModel  obj;
    return &obj;
}

// invokable
void HiddenInitModel::initData(QString Type)
{
    LOG_DATA("start HiddenSetting initData");
    QString cmd = QString("/app/script/initData.sh %1 &").arg(Type);
    system(cmd.toUtf8());
}

void HiddenInitModel::commData(QString type)
{
    QString cmd;
    if(type == "SAVE")
    {
        if(createDir())
            cmd = QString("cp /app/log/vpn_* %1").arg(m_strPath);
    }
    else if(type == "DELETE")
    {
        cmd = QString("rm -rf /app/log/vpn_*");
    }
    system(cmd.toUtf8());
    system("sync");
}

void HiddenInitModel::setUpdateVersion(QString ver)
{
    m_sUpdateVersion = ver;
}

void HiddenInitModel::updateVersion()
{
    LOG_DATA("start HiddenSetting setUpdateVersion");
    qDebug() << m_strPath << m_sUpdateVersion;
#ifdef FEATURE_BOARD_ONLY
    ConfigMngr::getInstance()->setDbBlock();

    QString cmd = "";

    cmd = QString("rm /app/bin/IOT");
    system(cmd.toUtf8());

    cmd = QString("cp %1%2.app /app/bin/IOT").arg(m_strPath).arg(m_sUpdateVersion);
    system(cmd.toUtf8());


    system("chmod 755 /app/bin/*");
    system("sync");
    sleep(2);
    system("reboot");
#else
    exit(1);
#endif
}

bool HiddenInitModel::loadVersion()
{
    char destDir[256] = {0};
    char usbRootDir[256] = {0};
    bool ret = dutil::check_dongwoo_usb(usbRootDir);
    m_versionList.clear();
    if(ret)
    {
        sprintf(destDir, "%s/", usbRootDir);
        m_strPath = destDir;

        QDirIterator it(m_strPath, QDirIterator::Subdirectories);
        while (it.hasNext())
        {
            it.next();
            if((it.fileInfo().fileName() == ".") || (it.fileInfo().fileName() == ".."))
                continue;

            if((it.fileInfo().fileName().contains(".app") && it.fileInfo().fileName().contains("IOT")))
                m_versionList.append(it.fileInfo().fileName().remove(".app"));
        }

        emit versionsChanged();
    }
    return ret;
}

bool HiddenInitModel::loadFactoryVersion()
{
    char destDir[256] = {0};
    char usbRootDir[256] = {0};
    bool ret = dutil::check_dongwoo_usb(usbRootDir);
    m_versionList.clear();
    if(ret)
    {
        sprintf(destDir, "%s/", usbRootDir);
        m_strPath = destDir;

        QDirIterator it(m_strPath, QDirIterator::Subdirectories);
        while (it.hasNext())
        {
            it.next();
            if((it.fileInfo().fileName() == ".") || (it.fileInfo().fileName() == ".."))
                continue;

            if(it.fileInfo().fileName().contains("XGATE.fac"))
            {
                ret = true;
                break;
            }
            else
            {
                ret = false;
            }
        }
    }
    return ret;
}


void HiddenInitModel::slotReadyReadStandardOutput()
{
    QByteArray newData = m_qProc->readAllStandardOutput();
    qDebug() << Q_FUNC_INFO << __LINE__ << newData;

}

void HiddenInitModel::slotReadyReadStandardError()
{
    QByteArray newData = m_qProc->readAllStandardError();
    qDebug() << Q_FUNC_INFO << __LINE__ << newData;
}

void HiddenInitModel::slotFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    qDebug() << Q_FUNC_INFO << __LINE__ << exitCode << exitStatus;

    m_nFactoryUpdateStatus++;

    factoryUpdateStatus();
}

void HiddenInitModel::slotError(QProcess::ProcessError error)
{
    qDebug() << Q_FUNC_INFO << __LINE__ << error;
    m_qProc->kill();
}

void HiddenInitModel::factoryUpdateStatus()
{
    LOG_DATA("start HiddenSetting factoryUpdateStatus");
    QString cmd;
    switch(m_nFactoryUpdateStatus)
    {
    case 0:
        cmd = QString("cp %1XGATE.fac /app/").arg(m_strPath);
        break;
    case 1:
        cmd = QString("unzip -o /app/XGATE.fac -d /");
        break;
    case 2:
        cmd = QString("chmod 755 /usr/lib/lftp/4.7.3/* ");
        break;
    case 3:
        cmd = QString("chmod 755 /app/* -R");
        break;
    case 4:
        cmd = QString("chmod 755 /etc/init.d/*");
        break;
    case 5:
        cmd = QString("rm -rf /app/XGATE.fac");
        break;
    case 6:
        cmd = QString("reboot");
        break;
    }
    qDebug() << cmd << m_nFactoryUpdateStatus;
    m_qProc->start(cmd);
    m_qProc->waitForFinished();
}

int HiddenInitModel::currentPrograme()
{
    int ret = 0;
    QString curModelName = CONFIG->getSystemInfo().gwModel;
    qDebug() << curModelName;
    if(curModelName == "XGATE-D04")
        ret = 1;
    else if(curModelName == "XGATE-D06")
        ret = 2;

    return ret;
}

int HiddenInitModel::getVersionStatus()
{
    int ret = 0;
    QString curVer = CONFIG->getEtcValue("VER");
    qDebug() << curVer;
    if(curVer.toDouble() >= 5.65)  // Add 'Alternation drive' version when XGATE-D04 >= 5.65, XGATE-D06 >= 6.00
        ret = 1;

    return ret;
}

void HiddenInitModel::changePrograme(QString type)
{
    ConfigMngr::getInstance()->setDbBlock();
    st_system_info sysInfo = CONFIG->getSystemInfo();
    if(type == "0")
        sysInfo.gwModel = "XGATE";
    else if (type == "1")
        sysInfo.gwModel = "XGATE-D04";
    else if (type == "2")
        sysInfo.gwModel = "XGATE-D06";  // Support Alt Drive

    CONFIG->setSystemInfoToJson(sysInfo);

    sleep(2);
#ifdef FEATURE_BOARD_ONLY
    system("reboot");
#else
    exit(1);
#endif
}

bool HiddenInitModel::powermeterStatus()
{
    bool ret = CONFIG->getEtcValue("POWER METER").toInt();
    return ret;
}

void HiddenInitModel::changePowermeterStatus(bool val)
{
    LOG_DATA("start HiddenSetting changePowermeterStatus " + val);
    ConfigMngr::getInstance()->setDbBlock();
    CONFIG->setEtcInfoToJson("POWER METER", (val)?"1":"0");
    sleep(2);
#ifdef FEATURE_BOARD_ONLY
    system("reboot");
#else
    exit(1);
#endif
}

void HiddenInitModel::setDebuggingIpPort(int type)
{
    if( type == 0)
    {
        ConfigMngr::getInstance()->createInterfaceFile();
        ConfigMngr::getInstance()->createRouteTable();
    }
    else
    {
        system("rm -rf ./interfaces");
        system("rm -rf ./routeTable.sh");
        system("sync");

        QFile *pFile1 = new QFile("./interfaces");
        if(pFile1->open(QIODevice::ReadWrite))
        {
            QTextStream out1(pFile1);
            out1 << "auto lo" << "\n";
            out1 << "iface lo inet loopback" << "\n";
            out1 << "\n";

            if(type == 1)
            {
                out1 << "auto eth0\n";
                out1 << "iface eth0 inet static\n";
            }
            else
            {
                out1 << "auto eth1\n";
                out1 << "iface eth1 inet static\n";
            }
            out1 << "address 192.168.2.102\n";
            out1 << "netmask 255.255.255.0\n";
            out1 << "gateway 192.168.2.1\n";
            out1 << "broadcast 192.168.1.255\n\n";

            pFile1->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                                          | QFile::ReadGroup|QFile::ExeGroup
                                          | QFile::ReadOther|QFile::ExeOther);
        }

        pFile1->close();
        delete pFile1;

        QFile *pFile2 = new QFile("./routeTable.sh");
        if(pFile2->open(QIODevice::ReadWrite))
        {
            QTextStream out2(pFile2);
            out2 << "route add default gw 192.168.2.1 dev eth0\n";
            out2 << "route add -net 192.168.2.0 netmask 255.255.255.0 gw 192.168.2.1 eth0\n";

            pFile2->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                                          | QFile::ReadGroup|QFile::ExeGroup
                                          | QFile::ReadOther|QFile::ExeOther);
        }
        pFile2->close();
        delete pFile2;
    }

    system("./ethernet.sh &");
}

void HiddenInitModel::setAnalogInputOffset()
{
    LOG_DATA("start HiddenSetting setAnalogInputOffset");
    QList<st_analog_info> analog_info = ConfigMngr::getInstance()->getAnalogInfo();

    double AnalogIn[dwtype::AI_CH_MAX] = {0.0, };
    GVAR->GetAnalogInput(AnalogIn);
    for(int i=0;i<dwtype::AI_CH_MAX;i++)
    {
        if(analog_info[i].addr == 0)
            analog_info[i].offset = AnalogIn[i];
    }

//    for(int i=1;i<5;i++)
//    {
//        double SlaveInput[dwtype::SLAVE_CH_MAX] = {0.0, };
//        QMap<int, QVariant> value = GVAR->getModbusData(i);

//        for(int j=0;j<value.size();j++)
//        {
//            SlaveInput[j] = value[j].toDouble()/100;
//        }

//        if(value.size() > 0)
//        {
//            for(int j=0;j<analog_info.length();j++)
//            {
//                if(analog_info[j].addr == i)
//                {
//                    int channel = (j-8)%10;
//                    if((channel < 8) && (SlaveInput[channel] >= 1.1) )
//                        analog_info[j].offset = SlaveInput[channel] - 1.1;  //   1.1 Slave Board channel Default value.
//                }
//            }
//        }
//    }

    CONFIG->setAnalogInfoToJson(analog_info);
}

void HiddenInitModel::initAnalogInputOffset()
{
    LOG_DATA("start HiddenSetting initAnalogInputOffset");
    QList<st_analog_info> analog_info = ConfigMngr::getInstance()->getAnalogInfo();

    for(int i=0;i<analog_info.length();i++)
        analog_info[i].offset = 0;

    CONFIG->setAnalogInfoToJson(analog_info);
}

// private
bool HiddenInitModel::createDir()
{
    std::string  timeStamp;
    char         destDir[256] = {0};
    char         usbRootDir[256] = {0};
    bool         ret = dutil::check_dongwoo_usb(usbRootDir);
    if(ret)
    {
        timeStamp = LogUtil::GetInstance()->GetTimeStamp(4);
        sprintf(destDir, "%s/log/IOT/%s/", usbRootDir, timeStamp.c_str());

        m_strPath = destDir;
    }
    return ret;
}

// slot
QStringList HiddenInitModel::getVersions()
{
    return m_versionList;
}

int HiddenInitModel::getDebuggingPort()
{
    return m_nDebuggingPort;
}

void HiddenInitModel::setDebuggingPort(int val)
{
    m_nDebuggingPort = val;
    setDebuggingIpPort(m_nDebuggingPort);
    emit debuggingPortChanged();
}

bool HiddenInitModel::getExhibitionMode()
{
    return CONFIG->getExhibitionMode();
}

void HiddenInitModel::setExhibitionMode(bool mode)
{
    LOG_DATA("start HiddenSetting setExhibitionMode " + mode);
    ConfigMngr::getInstance()->setDbBlock();
    CONFIG->setEtcInfoToJson("EXHIBITION MODE", (mode)?"1":"0");
    if(mode)
        AutoSettingModel::getInstance()->setSettingData("exhibition_cfg.dxg");
    else
        system("rm -rf /app/bin/*.bat");

    system("sync");
    sleep(2);
#if FEATURE_BOARD_ONLY
    system("reboot");
#else
    exit(1);
#endif
}

int HiddenInitModel::getBaudrate()
{
    return CONFIG->getEtcValue("BAUDRATE").toInt();
}

void HiddenInitModel::setBaudrate(int baudrate)
{
    CONFIG->setEtcInfoToJson("BAUDRATE", QString::number(baudrate));
#if FEATURE_BOARD_ONLY
    exit(1);
#endif
}

int HiddenInitModel::getSlaveBoardType()
{
    QString baudrate = CONFIG->getEtcValue("BAUDRATE");
    QString protocol = CONFIG->getEtcValue("PROTOCOL");

    if((baudrate == 1) && (protocol == 0))
        return 0;
    else if ((baudrate == 0) && (protocol == 0))
        return 1;
    else if ((baudrate == 0) && (protocol == 1))
        return 2;
    else
        return 1;
}

void HiddenInitModel::setSlaveBoardType(int type)
{
    LOG_DATA("start HiddenSetting MODBUS");
    if(type == 0)   //  V0 : MODBUS - 115200
    {
        CONFIG->setEtcInfoToJson("PROTOCOL","0");
        CONFIG->setEtcInfoToJson("BAUDRATE","1");

    }
    else if(type == 1)  //  V1 : MODBUS - 9600
    {
        CONFIG->setEtcInfoToJson("PROTOCOL","0");
        CONFIG->setEtcInfoToJson("BAUDRATE","0");
    }
    else if((type == 2) || (type == 3))
    {
        //  V2 : SIGNAL - 9600, default value 1.1
        //  V3 : SIGNAL - 9600, default value 0.0
        CONFIG->setEtcInfoToJson("PROTOCOL","1");
        CONFIG->setEtcInfoToJson("BAUDRATE","0");
    }

#if FEATURE_BOARD_ONLY
    exit(1);
#endif
}


int HiddenInitModel::getMonitoringType()
{
    return CONFIG->getMonitoringMode();
}

void HiddenInitModel::setMonitoringType(int type)
{
    CONFIG->setMonitoringMode(type);
}

void HiddenInitModel::terminate()
{
    CONFIG->setDbBlock();
    sleep(2);
#if FEATURE_BOARD_ONLY
    system("poweroff");
#else
    exit(1);
#endif
}

