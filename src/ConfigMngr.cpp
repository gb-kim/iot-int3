#include "ConfigMngr.h"

#include "ClientObject.h"
#include "ServerObject.h"

#include "SystemSettingModel.h"
#include "StackSettingModel.h"
#include "ItemSettingModel.h"
#include "NetworkSettingModel.h"
#include "AutoSettingModel.h"

ConfigMngr::ConfigMngr(QObject *parent) : QObject(parent)
{
    m_dbMngr = new DBMngr();
//    m_dbMngr->init();

    m_nBlockLoop = 2;
    m_stackInfo.clear();
    m_itemInfo.clear();
    m_itemInfoAlt.clear();
    m_networkInfo.clear();
    m_analogInfo.clear();
    m_modbusAddr.clear();
    m_slaveType.clear();

    m_bSysInfoChanged = true;
    m_cItemInfoChanged = 0xFF;
    m_bNetInfoChanged = true;
    m_cModbusChanged = 0x0F;
    m_cAnalogInputChanged = 0x0F;

    m_bVpnPopupStatus = false;
    m_nExhibitionMode = false;
    m_nProtocolType = 0;
    m_bFactoryStatus = false;
    m_nBaudRate = 1;
    m_bModbusTcpStatus = false;

    m_bIsDbBlocked = false;

    readSystemInfo();
    readStackInfo();
    readItemInfo();
    readNetworkInfo();
    readAnalogInfo();
    readModbusAddr();
    readEtc();
}

ConfigMngr::~ConfigMngr()
{
    m_dbMngr->close();
    delete m_dbMngr;
}

ConfigMngr* ConfigMngr::getInstance()
{
    static ConfigMngr  obj;
    return &obj;
}

void ConfigMngr::checkConfigFile(QString path)
{
    // 1. db & config init
    if (dutil::IsFileExist(path.toStdString().c_str()))
        CONFIG->loadConfig(path);
    else if (dutil::IsFileExist(QString("%1.bak").arg(path).toStdString().c_str()))
        CONFIG->loadConfig(QString("%1.bak").arg(path));
    else if (dutil::IsFileExist(QString("%1_daily.bak").arg(path).toStdString().c_str()))
        CONFIG->loadConfig(QString("%1_daily.bak").arg(path));
    else
    {
        bool existData = false;
        if(path == JSON_CFG_FILE_PATH)
        {
            if(m_systemInfo.companyCode != "")
                existData = true;
        }
        else if(path == JSON_STACK_CFG_FILE_PATH)
        {
            if(m_stackInfo.length() > 0)
                existData = true;
        }
        else if(path == JSON_ITEM_CFG_FILE_PATH)
        {
            if(m_itemInfo.length() > 0)
                existData = true;
        }
        else if(path == JSON_AI_CFG_FILE_PATH)
        {
            if(m_analogInfo.length() > 0)
                existData = true;
        }

        if(existData)
            CONFIG->copyConfig(path);
        else
        {
            if (path == JSON_TEMP_ETC_CFG_FILE_PATH)
            {
                initConfig(JSON_TEMP_ETC_CFG_FILE_PATH);
                system("cp /app/bin/TempEtcConfig.bat /app/bin/TempEtcConfig.bat.bak");
            }
            else
            {
                bool isExists = false;
                isExists = makeConfig();

                if(!isExists)
                    CONFIG->initConfig(path);
            }

        }
    }
}

void ConfigMngr::initConfig(QString path)
{
    if(path == JSON_CFG_FILE_PATH)
    {
        m_systemInfo.pw = "111111";
        m_systemInfo.manCode = "DX";
        m_systemInfo.gwModel = "XGATE";
        m_systemInfo.fwVer = QString("%1-LUX-%2").arg(m_systemInfo.gwModel).arg(SW_VER);
        m_systemInfo.verDate = RELEASE_DATE;
        setSystemInfoToJson(m_systemInfo);
        setNetworkInfoToJson(m_networkInfo, false);

        m_modbusAddr.append("1|2|0|0|0");
        m_modbusAddr.append("3|4|0|0|0");
        for(int i=0;i<m_modbusAddr.length();i++)
            setModbusInfoToJson(i, m_modbusAddr.at(i));

        setEtcInfoToJson("BAUDRATE", "0");
        setEtcInfoToJson("CONFIG", "");
        setEtcInfoToJson("DEBUGGING PORT", "0");
        setEtcInfoToJson("EXHIBITION MODE", "0");
        setEtcInfoToJson("FACTORY CHECK", "0");
        setEtcInfoToJson("POWER METER", "0");
        setEtcInfoToJson("PROTOCOL", "0");
        setEtcInfoToJson("VER", "");
        setEtcInfoToJson("VIEW TYPE", "0");
        setEtcInfoToJson("VPN POPUP", "0");

    }
    else if(path == JSON_STACK_CFG_FILE_PATH)
    {
        for(int i=0;i<4;i++)
        {
            st_stack_info tmp;
            tmp.id = i+1;
            tmp.sendType = 0;
            tmp.disWaitTime = 0;
            tmp.prevWaitTime = 0;
            tmp.stackCode = "";
            tmp.tfdtTime = "9999";
            m_stackInfo.append(tmp);
        }

        setStackInfoToJson(m_stackInfo);
    }
    else if(path == JSON_ITEM_CFG_FILE_PATH)
    {
        setItemInfoToJson(m_itemInfo);
    }
    else if(path == JSON_AI_CFG_FILE_PATH)
    {
        for(int i=0;i<dwtype::AI_CH_MAX;i++)
        {
            st_analog_info tmp;
            tmp.addr = 0;
            tmp.channel = i;
            tmp.offset = 0;
            m_analogInfo.append(tmp);
        }

        setAnalogInfoToJson(m_analogInfo);
    }
    else if(path == JSON_TEMP_ETC_CFG_FILE_PATH)
    {
        setTempEtcInfoToJson("differential pressure Point", "1");
        m_tmpEtc["differential pressure Point"] = "1";
    }
}

void ConfigMngr::loadConfig(QString path)
{
    if(path == JSON_CFG_FILE_PATH)
    {
        bool isValid = checkSystemInfo(JSON_CFG_FILE_PATH);

        if (!isValid)
        {
            isValid = checkSystemInfo(JSON_CFG_BACKUP_FILE_PATH);

            if (isValid)
                system("cp /app/bin/SystemConfig.bat.bak /app/bin/SystemConfig.bat");
            else
            {
                isValid = checkSystemInfo(JSON_CFG_DAILY_BACKUP_FILE_PATH);

                if (isValid)
                {
                    system("cp /app/bin/SystemConfig.bat_daily.bak /app/bin/SystemConfig.bat");
                    system("cp /app/bin/SystemConfig.bat_daily.bak /app/bin/SystemConfig.bat.bak");
                }
                else
                    makeConfig();
            }
        }
    }
    else if(path == JSON_STACK_CFG_FILE_PATH)
    {
        bool isValid = checkStackInfo(JSON_STACK_CFG_FILE_PATH);

        if (!isValid)
        {
            isValid = checkStackInfo(JSON_STACK_CFG_BACKUP_FILE_PATH);

            if (isValid)
                system("cp /app/bin/StackConfig.bat.bak /app/bin/StackConfig.bat");
            else
            {
                isValid = checkStackInfo(JSON_STACK_CFG_DAILY_BACKUP_FILE_PATH);

                if (isValid)
                {
                    system("cp /app/bin/StackConfig.bat_daily.bak /app/bin/StackConfig.bat");
                    system("cp /app/bin/StackConfig.bat_daily.bak /app/bin/StackConfig.bat.bak");
                }
                else
                    makeConfig();
            }
        }
    }
    else if(path == JSON_ITEM_CFG_FILE_PATH)
    {
        bool isValid = checkItemInfo(JSON_ITEM_CFG_FILE_PATH);

        if (!isValid)
        {
            isValid = checkItemInfo(JSON_ITEM_CFG_BACKUP_FILE_PATH);

            if (isValid)
                system("cp /app/bin/ItemConfig.bat.bak /app/bin/ItemConfig.bat");
            else
            {
                isValid = checkItemInfo(JSON_ITEM_CFG_DAILY_BACKUP_FILE_PATH);

                if (isValid)
                {
                    system("cp /app/bin/ItemConfig.bat_daily.bak /app/bin/ItemConfig.bat");
                    system("cp /app/bin/ItemConfig.bat_daily.bak /app/bin/ItemConfig.bat.bak");
                }
                else
                    makeConfig();
            }
        }
    }
    else if(path == JSON_AI_CFG_FILE_PATH)
    {
        bool isValid = checkAnalogInfo(JSON_AI_CFG_FILE_PATH);

        if (!isValid)
        {
            isValid = checkAnalogInfo(JSON_AI_CFG_BACKUP_FILE_PATH);   

            if (isValid)
                system("cp /app/bin/AiConfig.bat.bak /app/bin/AiConfig.bat");   
            else
            {
                isValid = checkAnalogInfo(JSON_AI_CFG_DAILY_BACKUP_FILE_PATH);   

                if (isValid)
                {
                    system("cp /app/bin/AiConfig.bat_daily.bak /app/bin/AiConfig.bat");
                    system("cp /app/bin/AiConfig.bat_daily.bak /app/bin/AiConfig.bat.bak");
                }
                else
                    makeConfig();
            }
        }
    }
    else if(path == JSON_TEMP_ETC_CFG_FILE_PATH)
    {
        bool isValid = checkTempEtcInfo(JSON_TEMP_ETC_CFG_FILE_PATH);

        if (!isValid)
        {
            isValid = checkTempEtcInfo(JSON_TEMP_ETC_CFG_BACKUP_FILE_PATH);   

            if (isValid)
                system("cp /app/bin/TempEtcConfig.bat.bak /app/bin/TempEtcConfig.bat");   
            else
            {
                isValid = checkTempEtcInfo(JSON_TEMP_ETC_CFG_DAILY_BACKUP_FILE_PATH);   

                if (isValid)
                {
                    system("cp /app/bin/TempEtcConfig.bat_daily.bak /app/bin/TempEtcConfig.bat");
                    system("cp /app/bin/TempEtcConfig.bat_daily.bak /app/bin/TempEtcConfig.bat.bak");
                }
                else
                {
                    // 기존 버전과 호환을 위해 initConfig로 수정
                    // 새로 생긴 파일이라 무조건 존재하지 않아 makeConfig가 발동되고
                    // 여러 설정 파일이 저장되어 있는 기존 보드에 다른 설정파일로 뒤집어 씌워질 수 있음
                    // makeConfig();
                    initConfig(JSON_TEMP_ETC_CFG_FILE_PATH);
                    system("cp /app/bin/TempEtcConfig.bat /app/bin/TempEtcConfig.bat.bak");
                }
            }
        }
    }
    else if(path.contains("_daily.bak"))  // 순서 중요! .bak 보다 앞에 배치
    {
        QString cmd;
        QString tmpFileName = path.left(path.lastIndexOf("."));
        QString originFileName = path.left(tmpFileName.lastIndexOf("_"));
        cmd.append(QString("cp %1 %2").arg(path).arg(originFileName));
        cmd.append(QString("cp %1 %2.bak").arg(path).arg(originFileName));
        system(cmd.toUtf8());

        loadConfig(originFileName);
    }
    else if(path.contains(".bak"))
    {
        QString cmd;
        QString originFileName = path.left(path.lastIndexOf("."));
        cmd.append(QString("cp %1 %2").arg(path).arg(originFileName));
        system(cmd.toUtf8());

        loadConfig(originFileName);
    }
}

void ConfigMngr::copyConfig(QString path)
{
    if(path == JSON_CFG_FILE_PATH)
    {
        setSystemInfoToJson(m_systemInfo);
        setNetworkInfoToJson(m_networkInfo, false);
        for(int i=0;i<m_modbusAddr.length();i++)
            setModbusInfoToJson(i, m_modbusAddr.at(i));

        m_etc["FACTORY CHECK"] = "1";
        QMap<QString, QString>::iterator i = m_etc.begin();
        while(i != m_etc.end())
        {
            setEtcInfoToJson(i.key(), i.value());
            i++;
        }
    }
    else if(path == JSON_STACK_CFG_FILE_PATH)
        setStackInfoToJson(m_stackInfo);
    else if(path == JSON_ITEM_CFG_FILE_PATH)
        setItemInfoToJson(m_itemInfo);
    else if(path == JSON_AI_CFG_FILE_PATH)
        setAnalogInfoToJson(m_analogInfo);
}

bool ConfigMngr::makeConfig()
{
    bool isExists = false;

    QString  usbRoot = "/app/bin";
    QDir dir(usbRoot);
    QStringList folders = dir.entryList(QDir::Files | QDir::NoDotAndDotDot | QDir::CaseSensitive);

    foreach (const QString& folderName, folders)
    {
        if(folderName.contains("_old"))
            continue;
        
        if(folderName.contains(".dxg"))
        {
            isExists = true;

            m_systemObj = getJsonObject(JSON_CFG_FILE_PATH);
            if(m_systemObj.isEmpty())
            {
                initConfig(JSON_CFG_FILE_PATH);
                system("cp /app/bin/SystemConfig.bat /app/bin/SystemConfig.bat.bak");
            }
            else
            {
                loadSystemInfoFromJson();
                loadNetworkInfoFromJson();
                loadModbusInfoFromJson();
                loadEtcInfoFromJson();
            }

            m_stackObj = getJsonObject(JSON_STACK_CFG_FILE_PATH);
            if(m_stackObj.isEmpty())
            {
                initConfig(JSON_STACK_CFG_FILE_PATH);
                system("cp /app/bin/StackConfig.bat /app/bin/StackConfig.bat.bak");
            }
            else
            {
                loadStackInfoFromJson();
            }

            m_itemObj = getJsonObject(JSON_ITEM_CFG_FILE_PATH);
            if(m_itemObj.isEmpty())
            {
                initConfig(JSON_ITEM_CFG_FILE_PATH);
                system("cp /app/bin/ItemConfig.bat /app/bin/ItemConfig.bat.bak");
            }
            else
            {
                loadItemInfoFromJson();
            }

            m_analogInObj = getJsonObject(JSON_AI_CFG_FILE_PATH);
            if(m_analogInfo.isEmpty())
            {
                initConfig(JSON_AI_CFG_FILE_PATH);
                system("cp /app/bin/AiConfig.bat /app/bin/AiConfig.bat.bak");
            }
            else
            {
                loadAnalogInfoFromJson();
            }

            m_tmpEtcObj = getJsonObject(JSON_TEMP_ETC_CFG_FILE_PATH);
            if(m_tmpEtc.isEmpty())
            {
                initConfig(JSON_TEMP_ETC_CFG_FILE_PATH);
                system("cp /app/bin/TempEtcConfig.bat /app/bin/TempEtcConfig.bat.bak");
            }
            else
            {
                loadTempEtcInfoFromJson();
            }

            AutoSettingModel::getInstance()->setSettingData(folderName, true);
        }
    }

    return isExists;
}

// -----------------------------------------------------------------
// check changed status.
// -----------------------------------------------------------------
bool ConfigMngr::isChangedSysInfo()
{
    m_mutex.lock();
    bool ret = m_bSysInfoChanged;
    m_bSysInfoChanged = false;
    m_mutex.unlock();
    return ret;
}

bool ConfigMngr::isChangedStackInfo()
{
    m_mutex.lock();
    bool ret = m_bStackInfoChanged;
    m_bStackInfoChanged = false;
    m_mutex.unlock();
    return ret;
}

bool ConfigMngr::isChangedItemInfo(char flag)
{
    // 0x01 : collect Thread    - 0000 0001
    // 0x02 : seraial Thread    - 0000 0010
    // 0x04 : worker Thread     - 0000 0100
    // 0x08 : Overall View      - 0000 1000
    // 0x10 : Overall View      - 0001 0000
    // 0x20 : Overall View      - 0010 0000

    m_mutex.lock();
    bool ret = (m_cItemInfoChanged & flag);
    if(ret)
        m_cItemInfoChanged = (m_cItemInfoChanged ^ flag);

    m_mutex.unlock();

    return ret;
}

bool ConfigMngr::isChangedNetInfo()
{
    m_mutex.lock();
    bool ret = m_bNetInfoChanged;
    m_bNetInfoChanged = false;
    m_mutex.unlock();
    return ret;
}

bool ConfigMngr::isChangedModbus(char flag)
{
    // 0x01 : modbus client 1 - 0000 0001
    // 0x02 : modbus client 2 - 0000 0010
    // 0x04 : modbus client 3 - 0000 0100
    // 0x08 : modbus client 4 - 0000 1000
    m_mutex.lock();
    char f = (0x01 << (flag-1));
    bool ret = (m_cModbusChanged & f);
    if(ret)
        m_cModbusChanged = (m_cModbusChanged ^ f);
    m_mutex.unlock();
    return ret;
}

bool ConfigMngr::isChangedAnalogInput(char flag)
{
    // 0x01 : modbus client 1 - 0000 0001
    // 0x02 : modbus client 2 - 0000 0010
    // 0x04 : modbus client 3 - 0000 0100
    // 0x08 : modbus client 4 - 0000 1000
    m_mutex.lock();
    char f = (0x01 << (flag-1));
    bool ret = (m_cAnalogInputChanged & f);
    if(ret)
        m_cAnalogInputChanged = (m_cAnalogInputChanged ^ f);
    m_mutex.unlock();
    return ret;
}

void ConfigMngr::removeSavedData()
{
    QStringList qryList;
    qryList.append("DELETE FROM DUMH");
    qryList.append("DELETE FROM DUMH_TNOH");
    qryList.append("DELETE FROM DUMH_TOFH");
    qryList.append("DELETE FROM HISTORY");
    qryList.append("DELETE FROM ITEMS");
    qryList.append("DELETE FROM NETWORKS");
    qryList.append("DELETE FROM RAW");
    qryList.append("DELETE FROM RAW_DISP");
    qryList.append("DELETE FROM STACK");
    qryList.append("DELETE FROM TDDH");
    qryList.append("DELETE FROM TMP_UI_5SEC");
    qryList.append("DELETE FROM TOFH");
    qryList.append("DELETE FROM UI_30MIN");
    qryList.append("DELETE FROM UI_5MIN");

    // 테이블이 존재안할 때 무수한 에러 메세지
    // 오늘자 테이블만 삭제하도록 임시 조치
    // for(int i=0;i<31;i++)
    //     qryList.append(QString("DROP TABLE UI_5SEC_%1").arg(QDateTime::currentDateTime().addDays(-i).toString("yyyyMMdd")));
    qryList.append(QString("DROP TABLE UI_5SEC_%1").arg(QDateTime::currentDateTime().toString("yyyyMMdd")));


    // DB Block으로 동작하지 않음
    // m_dbMngr->executeQuery(qryList);
    m_dbMngr->executeQueryNonblock(qryList);
}

void ConfigMngr::setUpdateGWModel(QString gwModel)
{
    QStringList qryList;
    qryList.append(QString("UPDATE SYSTEM SET _gwModel='%1'").arg(gwModel));
    m_dbMngr->executeQuery(qryList);
}

st_system_info ConfigMngr::getSystemInfo()
{
    return m_systemInfo;
}

void ConfigMngr::setSystemInfoToJson(st_system_info data)
{
    m_systemInfo = data;
    m_systemInfo.hashCode = dutil::getBianaryHashCode().toHex();

    m_systemObj["COMPANY CODE"] = data.companyCode;
    m_systemObj["PASSWORD"] = data.pw;
    m_systemObj["FW VER"] = data.fwVer;
    m_systemObj["VER DATE"] = data.verDate;
    m_systemObj["HASH CODE"] = QString(m_systemInfo.hashCode);
    m_systemObj["MAN CODE"] = data.manCode;
    m_systemObj["MODEL NAME"] = data.gwModel;
    m_systemObj["NTP IP"] = data.ntpIp;
    m_systemObj["NTP PORT"] = data.ntpPort;

    if((data.companyCode != "") &&
            ((data.ntpTime == "") || (data.ntpTime.length() != 4)))
    {
        QString ntpSyncTime = QString("%1").arg(data.companyCode.toInt() % 24);
        ntpSyncTime.append("00");
        if(ntpSyncTime.length() != 4)
            ntpSyncTime.push_front("0");
        m_systemObj["NTP SYNC TIME"] = ntpSyncTime;
    }
    else
        m_systemObj["NTP SYNC TIME"] = data.ntpTime;

    m_systemObj["NTP UPDATED TIME"] = data.ntpLastUpdatedDate;
    m_systemObj["TUPG IP"] = data.tupgIp;
    m_systemObj["TUPG PORT"] = data.tupgPort;
    m_systemObj["TUPG PREV IP"] = data.tupgOldIp;
    m_systemObj["TUPG PREV PORT"] = data.tupgOldPort;

    setJsonObject(m_systemObj, JSON_CFG_FILE_PATH);

    m_mutex.lock();
    m_bSysInfoChanged = true;
    m_mutex.unlock();
}

QList<st_stack_info> ConfigMngr::getStackInfo()
{
    return m_stackInfo;
}

st_stack_info ConfigMngr::getStackInfo(int idx)
{
    st_stack_info stackInfo;
    stackInfo.id = 1;
    stackInfo.sendType = 0;
    stackInfo.disWaitTime = 0;
    stackInfo.prevWaitTime = 0;
    stackInfo.stackCode = "";
    stackInfo.tfdtTime = "9999";

    if(m_stackInfo.size() > idx)
        stackInfo = m_stackInfo.at(idx);
    
    return stackInfo;
}

st_stack_info ConfigMngr::getStackInfo(QString stackCode)
{
    st_stack_info stackInfo;

    stackInfo.id = 1;
    stackInfo.sendType = 0;
    stackInfo.disWaitTime = 0;
    stackInfo.prevWaitTime = 0;
    stackInfo.stackCode = "";
    stackInfo.tfdtTime = "9999";

    foreach(auto stack, m_stackInfo)
    {
        if(stack.stackCode == stackCode)
        {
            stackInfo = stack;
            break;
        }
    }
    return stackInfo;
}

void ConfigMngr::setStackInfoToJson(QList<st_stack_info> data)
{
    QJsonArray stackArray;
    QStringList stackList;

    for(int i=0;i<4;i++)
        stackList.append(m_stackInfo.at(i).stackCode);

    m_stackInfo.clear();
    m_stackInfo = data;

    if(data.length() > 0)
    {
        for(int i=0;i<dwtype::STACK_MAX;i++)
        {
            QJsonObject stackObj;// = stackArray[i].toObject();
            stackObj["ID"] = data.at(i).id;
            stackObj["CODE"] = data.at(i).stackCode;
            stackObj["TFDT TIME"] = data.at(i).tfdtTime;
            stackObj["SEND TYPE"] = data.at(i).sendType;
            stackObj["DIS WAIT TIME"] = data.at(i).disWaitTime;
            stackObj["PRE WAIT TIME"] = data.at(i).prevWaitTime;
            stackArray.append(stackObj);

            if((stackList.at(i) != "") && (stackList.at(i) != data.at(i).stackCode))
                changeItemStakCode(stackList.at(i), data.at(i).stackCode);
        }

        m_stackObj["STACK"] = stackArray;
        setJsonObject(m_stackObj, JSON_STACK_CFG_FILE_PATH);
    }

    m_mutex.lock();
    m_bStackInfoChanged = true;
    m_mutex.unlock();
}


QList<st_item_info> ConfigMngr::getItemInfo(QString stack)
{
    QList<st_item_info> ret;
    foreach(auto item, m_itemInfo)
    {
        if(item.stack == stack)
            ret.append(item);
    }
    return ret;
}

QList<st_item_info> ConfigMngr::getItemInfo()
{
    return m_itemInfo;
}

QList<st_item_info> ConfigMngr::getItemInfoAlt(QString stack)
{
    QList<st_item_info> ret;
    foreach(auto item, m_itemInfoAlt)
    {
        if(item.stack == stack)
            ret.append(item);
    }
    return ret;
}

QList<st_item_info> ConfigMngr::getItemInfoAlt()
{
    return m_itemInfoAlt;
}

void ConfigMngr::setItemInfoAlt(QList<st_item_info> itemList)
{
    m_mutexItem.lock();
    m_itemInfoAlt = itemList;
    m_mutexItem.unlock();
}

void ConfigMngr::setItemInfoAltRep(st_item_info item)
{
    int index = 0;
    foreach(auto tmpItem, m_itemInfoAlt)
    {
        if(tmpItem.drvMode == E_DRIVE_MODE_ALTER && tmpItem.itemCode == "A" &&
            tmpItem.facCode == item.facCode && tmpItem.facNumber == item.facNumber)
        {
            m_mutexItem.lock();
            m_itemInfoAlt[index] = item;
            m_mutexItem.unlock();
        }

        index++;
    }
}

void ConfigMngr::setItemInfoToJson(QList<st_item_info> data, bool isSave)
{
    QJsonArray itemArr;
    m_itemInfo.clear();
    m_itemInfo = data;
    ItemSettingModel::getInstance()->makeAltItems(m_itemInfo);

    if(data.length() > 0)
    {
        for(int i=0;i<data.length();i++)
        {
            QJsonObject itemObj;
            itemObj["STACK CODE"] = data.at(i).stack;
            itemObj["FAC TYPE"] = data.at(i).facType;
            itemObj["FAC CODE"] = data.at(i).facCode;
            itemObj["FAC NUMBER"] = data.at(i).facNumber;
            itemObj["ITEM CODE"] = data.at(i).itemCode;
            itemObj["REPRESENTATIVE"] = data.at(i).rep;
            itemObj["REP CODE"] = data.at(i).repFacCode;
            itemObj["AI MIN"] = 4.00;
            itemObj["AI MAX"] = 20.00;

            if(data.at(i).commType == dwtype::E_COMM_MODBUS)
            {
                int slaveType = dwtype::E_SLAVE_TYPE_CT8AI2;
                
                if (data.at(i).modbusAddr != "" && m_slaveType.contains(data.at(i).modbusAddr))
                    slaveType = m_slaveType[data.at(i).modbusAddr].toInt();
                
                if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI2 || slaveType == dwtype::E_SLAVE_TYPE_CT8AI8 )
                {
                    if(data.at(i).channel.toInt() < 8)
                    {
                        itemObj["AI MIN"] = 0;
                        itemObj["AI MAX"] = 100.0;
                    }
                }
                else if (slaveType == dwtype::E_SLAVE_TYPE_CT12AI4)
                {
                    if(data.at(i).channel.toInt() < 12)
                    {
                        itemObj["AI MIN"] = 0;
                        itemObj["AI MAX"] = 100.0;
                    }
                }
            }

            itemObj["STD MIN"] = data.at(i).stdMin;
            itemObj["AO MIN"] = data.at(i).outMin;
            itemObj["AO MAX"] = data.at(i).outMax;
            itemObj["COM TYPE"] = data.at(i).commType;
            itemObj["MODBUS ADDR"] = data.at(i).modbusAddr;
            itemObj["MODBUS SEND ADDR"] = data.at(i).modbusSendAddr;
            itemObj["CHANNEL"] = data.at(i).channel;
            itemObj["SEND"] = data.at(i).send;
            itemObj["MAINENANCE"] = data.at(i).maintenance;
            itemObj["FAC NUMBER2"] = data.at(i).facNumber2;

            if (isSave)
                itemObj["FAC DESC"] = QString::fromLocal8Bit(data.at(i).facDesc.toUtf8());
            else
                itemObj["FAC DESC"] = data.at(i).facDesc;
            
            itemArr.append(itemObj);
        }

    }
    
    m_itemObj["ITEMS"] = itemArr;  // Move to out of block for empty list

    qDebug() << m_itemObj;

    setJsonObject(m_itemObj, JSON_ITEM_CFG_FILE_PATH);

    m_mutex.lock();
    m_cItemInfoChanged = 0xFF;
    m_mutex.unlock();
}

void ConfigMngr::changeItemStakCode(QString prevStackCode, QString stackCode)
{
    QJsonArray itemArr;

    if(m_itemInfo.length() > 0)
    {
        for(int i=0;i<m_itemInfo.length();i++)
        {
            if(m_itemInfo.at(i).stack == prevStackCode)
                m_itemInfo[i].stack = stackCode;
        }
    }

    setItemInfoToJson(m_itemInfo, true);
}

QList<st_net_info> ConfigMngr::getNetworkInfo()
{
    return m_networkInfo;
}

void ConfigMngr::setNetworkInfoToJson(QList<st_net_info> data, bool isLocalChanged)
{
    QJsonArray networkArray;
//    networkArray = m_systemObj["NETWORK"].toArray();

    m_networkInfo.clear();
    m_networkInfo = data;

    m_bModbusTcpStatus = false;
    for(int i=0;i<data.size();i++)
    {
        QJsonObject networkObj;// = networkArray[i].toObject();
        networkObj["DESTINATION"] = data.at(i).dest;
        networkObj["DESC"] = data.at(i).desc;
        networkObj["IP"] = QString(data.at(i).ip);
        networkObj["PORT"] = QString(data.at(i).port);
        networkObj["SUBNET"] = QString(data.at(i).netmask);
        networkObj["GATEWAY"] = QString(data.at(i).gateway);
        networkArray.append(networkObj);

        if(data.at(i).dest == ConfigMngr::E_LOCAL_IP_2)
            m_bModbusTcpStatus = true;
    }

    m_systemObj["NETWORK"] = networkArray;

    setJsonObject(m_systemObj, JSON_CFG_FILE_PATH);

    if(isLocalChanged)
    {
        m_mutex.lock();
        m_bNetInfoChanged = true;
        m_mutex.unlock();
    }
}

QList<st_analog_info> ConfigMngr::getAnalogInfo()
{
    return m_analogInfo;
}

QList<st_analog_info> ConfigMngr::getAnalogInfo(int idx)
{
    QList<st_analog_info> ret;
    m_mutex.lock();
    QList<st_analog_info> aiList = m_analogInfo;
    m_mutex.unlock();
    foreach(auto s, aiList)
    {
        if(s.addr == idx)
            ret.append(s);
    }
    return ret;
}

QMap<QString, QString> ConfigMngr::getSlaveTypeInfo()
{
    return m_slaveType;
}

void ConfigMngr::setAnalogInfoToJson(QList<st_analog_info> data)
{
    QJsonArray analogArray;
//    analogArray = m_analogInObj["ANALOG_IN"].toArray();

    m_analogInfo.clear();
    m_analogInfo = data;

    for(int i=0;i<m_analogInfo.length();i++)
    {
        QJsonObject analogObj = analogArray[i].toObject();
        analogObj["ADDR"] = data.at(i).addr;
        analogObj["CHANNEL"] = data.at(i).channel;
        analogObj["OFST"] = data.at(i).offset;
//        analogArray.replace(i, analogObj);
        analogArray.append(analogObj);
    }

    m_analogInObj["ANALOG_IN"] = analogArray;

    setJsonObject(m_analogInObj, JSON_AI_CFG_FILE_PATH);

    m_mutex.lock();
    m_cAnalogInputChanged = 0x0F;
    m_mutex.unlock();
}

QString ConfigMngr::getEtcValue(QString key)
{
    return m_etc.value(key);
}

QString ConfigMngr::getSlaveType(QString slaveId)
{
    QString ret = "0";

    if (m_slaveType.contains(slaveId))
        ret = m_slaveType[slaveId];

    return ret;
}

QString ConfigMngr::getTempEtcValue(QString key)
{
    return m_tmpEtc.value(key);
}

void ConfigMngr::setDbBlock()
{
    m_mutex.lock();
    m_bIsDbBlocked = true;
    m_mutex.unlock();
}

void ConfigMngr::setDbUnBlock()
{
    m_mutex.lock();
    m_bIsDbBlocked = false;
    m_mutex.unlock();
}

bool ConfigMngr::getDbBlock()
{
    m_mutex.lock();
    bool ret = m_bIsDbBlocked;
    m_mutex.unlock();

    return ret;
}

void ConfigMngr::setEtcInfoToJson(QString key, QString value)
{
    QJsonObject etcObj = m_systemObj["ETC"].toObject();

    m_etc[key] = value;
    etcObj[key] = value;
    m_systemObj["ETC"] = etcObj;
    setJsonObject(m_systemObj, JSON_CFG_FILE_PATH);

    m_mutex.lock();
    if(key == "VIEW TYPE")
        m_nOverallViewType = value.toInt();
    else if(key == "VPN POPUP")
        m_bVpnPopupStatus = value.toInt();

    m_mutex.unlock();
}

void ConfigMngr::setSlaveTypeInfoToJson(QMap<QString, QString> slaveTypeMap)
{
    m_slaveType.clear();
    m_systemObj.remove("SLAVE TYPE");
    QJsonObject slaveTypeObj = m_systemObj["SLAVE TYPE"].toObject();

    foreach(auto slaveId, slaveTypeMap.keys())
    {
        QString key = QString("ID %1").arg(slaveId);
        QString value = slaveTypeMap[slaveId];

        m_slaveType[slaveId] = value;
        slaveTypeObj[key] = value;
    }

    m_systemObj["SLAVE TYPE"] = slaveTypeObj;

    setJsonObject(m_systemObj, JSON_CFG_FILE_PATH);
}

void ConfigMngr::setTempEtcInfoToJson(QString key, QString value)
{
    m_tmpEtcObj[key] = value;
    setJsonObject(m_tmpEtcObj, JSON_TEMP_ETC_CFG_FILE_PATH);
}

void ConfigMngr::loadSystemInfoFromJson()
{
    m_systemObj = getJsonObject(JSON_CFG_FILE_PATH);

    if(!m_systemObj.isEmpty())
    {
        QString companyCode = m_systemObj["COMPANY CODE"].toString();
        QString pw = m_systemObj["PASSWORD"].toString();
        QString fwVer = m_systemObj["FW VER"].toString();
        QString verDate = m_systemObj["VER DATE"].toString();
        QString hashCode = m_systemObj["HASH CODE"].toString();
        QString manCode = m_systemObj["MAN CODE"].toString();
        QString gwModel = m_systemObj["MODEL NAME"].toString();
        QString ntpIp = m_systemObj["NTP IP"].toString();
        QString ntpPort = m_systemObj["NTP PORT"].toString();
        QString ntpTime = m_systemObj["NTP SYNC TIME"].toString();
        int ntpLastUpdatedDate = m_systemObj["NTP UPDATED TIME"].toInt();
        QString tupgIp = m_systemObj["TUPG IP"].toString();
        QString tupgPort = m_systemObj["TUPG PORT"].toString();
        QString tupgOldIp = m_systemObj["TUPG PREV IP"].toString();
        QString tupgOldPort = m_systemObj["TUPG PREV PORT"].toString();
        
        st_system_info systemInfo;
        systemInfo.id = 1;
        systemInfo.companyCode = !companyCode.isEmpty() ? companyCode : "";
        systemInfo.pw = !pw.isEmpty() ? pw : "111111";
        systemInfo.hashCode = !hashCode.isEmpty()? hashCode : dutil::getBianaryHashCode().toHex();;
        systemInfo.manCode = !manCode.isEmpty()? manCode : "DX";
        systemInfo.gwModel = !gwModel.isEmpty()? gwModel : "XGATE";
        systemInfo.fwVer = !fwVer.isEmpty()? fwVer : QString("%1-LUX-%2").arg(m_systemInfo.gwModel).arg(SW_VER);
        systemInfo.verDate = !verDate.isEmpty()? verDate : RELEASE_DATE;
        systemInfo.ntpIp = !ntpIp.isEmpty()? ntpIp : "";
        systemInfo.ntpPort = !ntpPort.isEmpty()? ntpPort : "";
        if(companyCode != "" && (ntpTime == "" || ntpTime.length() != 4))
        {
            QString ntpSyncTime = QString("%1").arg(companyCode.toInt() % 24);
            ntpSyncTime.append("00");
            if(ntpSyncTime.length() != 4)
                ntpSyncTime.push_front("0");
            systemInfo.ntpTime = ntpSyncTime;
        }
        else
            systemInfo.ntpTime = ntpTime;

        systemInfo.ntpLastUpdatedDate = ntpLastUpdatedDate ? ntpLastUpdatedDate : 0;
        systemInfo.tupgIp = !tupgIp.isEmpty()? tupgIp : "";
        systemInfo.tupgPort = !tupgPort.isEmpty()? tupgPort : "";
        systemInfo.tupgOldIp = !tupgOldIp.isEmpty()? tupgOldIp : "";
        systemInfo.tupgOldPort = !tupgOldPort.isEmpty()? tupgOldPort : "";

        // std::memset(&m_systemInfo, 0, sizeof(m_systemInfo));  error by QStirng variable
        m_systemInfo = systemInfo;

        SystemSettingModel::getInstance()->setCompanyCode(companyCode);
        SystemSettingModel::getInstance()->setGwModel(gwModel);
        SystemSettingModel::getInstance()->setNtpIp(ntpIp);
        SystemSettingModel::getInstance()->setNtpPort(ntpPort);
        SystemSettingModel::getInstance()->setNtpTime(ntpTime);

        m_mutex.lock();
        m_bSysInfoChanged = true;
        m_mutex.unlock();
    }
}

void ConfigMngr::loadStackInfoFromJson()
{
    m_stackObj = getJsonObject(JSON_STACK_CFG_FILE_PATH);
    
    if(!m_stackObj.isEmpty())
    {
        QJsonArray stackArr = m_stackObj["STACK"].toArray();
        
        m_stackInfo.clear();
        
        for (int i=0; i<stackArr.size(); i++)
        {
            QJsonObject stackObj = stackArr[i].toObject();
            int id = stackObj["ID"].toInt();
            QString stackCode = stackObj["CODE"].toString();
            QString tfdtTime = stackObj["TFDT TIME"].toString();
            int sendType = stackObj["SEND TYPE"].toInt();
            int disWaitTime = stackObj["DIS WAIT TIME"].toInt();
            int prevWaitTime = stackObj["PRE WAIT TIME"].toInt();

            st_stack_info tmpStack;
            tmpStack.id = !QString::number(id).isEmpty() ? id : 0;
            tmpStack.stackCode = !stackCode.isEmpty() ? stackCode : "";
            tmpStack.tfdtTime = !tfdtTime.isEmpty() ? tfdtTime : "9999";
            tmpStack.sendType = !QString::number(sendType).isEmpty() ? sendType : 0;
            tmpStack.disWaitTime = !QString::number(disWaitTime).isEmpty() ? disWaitTime : 0;
            tmpStack.prevWaitTime = !QString::number(prevWaitTime).isEmpty() ? prevWaitTime : 0;

            m_stackInfo.append(tmpStack);
        }

        StackSettingModel::getInstance()->loadStackInfo();

        // // Not used
        // m_mutex.lock();
        // m_bStackInfoChanged = true;
        // m_mutex.unlock();
    }
}

void ConfigMngr::loadItemInfoFromJson()
{
    m_itemObj = getJsonObject(JSON_ITEM_CFG_FILE_PATH);
    
    if(!m_itemObj.isEmpty())
    {
        QJsonArray arrItems = m_itemObj["ITEMS"].toArray();
        QList<QString> altCode;
        altCode << "b" << "c" << "e" << "f";
        
        m_itemInfo.clear();

        foreach (auto itemInfo, arrItems)
        {
            QJsonObject itemObj = itemInfo.toObject();

            st_item_info item;
            item.max = itemObj.value("AI MAX").toDouble();
            item.min = itemObj.value("AI MIN").toDouble();
            item.outMax = itemObj.value("AO MAX").toDouble();
            item.outMin = itemObj.value("AO MIN").toDouble();
            item.channel = itemObj.value("CHANNEL").toString();
            item.commType = itemObj.value("COM TYPE").toInt();
            item.facCode = itemObj.value("FAC CODE").toString();
            item.facDesc = itemObj.value("FAC DESC").toString();
            item.facNumber = itemObj.value("FAC NUMBER").toString();
            item.facNumber2 = itemObj.value("FAC NUMBER2").toString();
            item.facType = itemObj.value("FAC TYPE").toInt();
            item.itemCode = itemObj.value("ITEM CODE").toString();
            item.maintenance = itemObj.value("MAINENANCE").toInt(); // Warning typing error MAIN'T'ENANCE
            item.modbusAddr = itemObj.value("MODBUS ADDR").toString();
            item.modbusSendAddr = itemObj.value("MODBUS SEND ADDR").toInt();
            item.repFacCode = itemObj.value("REP CODE").toString();
            item.rep = itemObj.value("REPRESENTATIVE").toBool();
            item.send = itemObj.value("SEND").toInt();
            item.stack = itemObj.value("STACK CODE").toString();
            item.stdMin = itemObj.value("STD MIN").toDouble();
            item.outUse = true;
            item.drvMode = 0;

            if(item.itemCode == "A")
            {
                if(item.facType == 0)
                    item.rep = true;
            }
            else if(altCode.contains(item.itemCode))
                item.drvMode = 1;

            m_itemInfo.push_back(item);
        }

        ItemSettingModel::getInstance()->makeAltItems(m_itemInfo);

        m_mutex.lock();
        m_cItemInfoChanged = 0xFF;
        m_mutex.unlock();
    }
}

void ConfigMngr::loadNetworkInfoFromJson()
{
    m_systemObj = getJsonObject(JSON_CFG_FILE_PATH);

    if(!m_systemObj.isEmpty())
    {
        QJsonArray networkObj = m_systemObj["NETWORK"].toArray();

        m_networkInfo.clear();

        int dcsServerCnt = 0;
        m_bModbusTcpStatus = false;
        for (int i=0; i<networkObj.size(); i++)
        {
            QJsonObject netLocalObj = networkObj[i].toObject();

            QString desc = netLocalObj["DESC"].toString();
            int dest = netLocalObj["DESTINATION"].toInt();
            QString ip = netLocalObj["IP"].toString();
            QString port = netLocalObj["PORT"].toString();
            QString netmask = netLocalObj["SUBNET"].toString();
            QString gateway = netLocalObj["GATEWAY"].toString();

            st_net_info tmpNet;
            tmpNet.dest = !QString::number(dest).isEmpty() ? dest : 0;
            tmpNet.ip = !ip.isEmpty() ? ip : "";
            tmpNet.port = !port.isEmpty() ? port : "";
            tmpNet.netmask = !netmask.isEmpty() ? netmask : "";
            tmpNet.gateway = !gateway.isEmpty() ? gateway : "";
            tmpNet.use = 1;

            switch (dest)
            {
            case ConfigMngr::E_LOCAL_IP_1:
                tmpNet.desc = !desc.isEmpty() ? desc : "LOCAL IP 1";

                NetworkSettingModel::getInstance()->setLocalIp(ip);
                NetworkSettingModel::getInstance()->setLocalPort(port);
                NetworkSettingModel::getInstance()->setLocalMask(netmask);
                NetworkSettingModel::getInstance()->setLocalGateway(gateway);
                break;
            case ConfigMngr::E_LOCAL_VPN_SERVER:
                tmpNet.desc = !desc.isEmpty() ? desc : "VPN SERVER IP";

                NetworkSettingModel::getInstance()->setVpnServerIp(ip);
                NetworkSettingModel::getInstance()->setVpnServerPort(port);
                break;
            case ConfigMngr::E_LOCAL_IP_2:
                tmpNet.desc = !desc.isEmpty() ? desc : "LOCAL IP 2";
                m_bModbusTcpStatus = true;

                NetworkSettingModel::getInstance()->setLocal2Ip(ip);
                NetworkSettingModel::getInstance()->setLocal2Port(port);
                NetworkSettingModel::getInstance()->setLocal2Mask(netmask);
                NetworkSettingModel::getInstance()->setLocal2Gateway(gateway);
                break;
            case ConfigMngr::E_LOCAL_DCS_SERVER:
                dcsServerCnt++;
                tmpNet.desc = !desc.isEmpty() ? desc : QString("DCS SERVER %1").arg(dcsServerCnt);
                
                NetworkSettingModel::getInstance()->setDcsServerIp(ip);
                NetworkSettingModel::getInstance()->setDcsServerPort(port);
                break;
            }
            
            m_networkInfo.append(tmpNet);
        }

        m_mutex.lock();
        m_bNetInfoChanged = true;
        m_mutex.unlock();
    }
}

void ConfigMngr::loadModbusInfoFromJson()
{
    m_systemObj = getJsonObject(JSON_CFG_FILE_PATH);

    if(!m_systemObj.isEmpty())
    {
        QJsonObject modbusObj = m_systemObj["MODBUS"].toObject();

        m_modbusAddr.clear();
        m_modbusAddr.append(modbusObj.value("0").toString());
        m_modbusAddr.append(modbusObj.value("1").toString());

        m_mutex.lock();
        m_cModbusChanged = 0x0F;
        m_mutex.unlock();
    }
}

void ConfigMngr::loadEtcInfoFromJson()
{
    m_systemObj = getJsonObject(JSON_CFG_FILE_PATH);

    if(!m_systemObj.isEmpty())
    {
        QJsonObject etcObj = m_systemObj["ETC"].toObject();

        QMap<QString, QString> etcInfo;
        etcInfo["BAUDRATE"] = etcObj.value("BAUDRATE").toString();
#if FEATURE_FACTORY
        etcInfo["FACTORY CHECK"] = etcObj.value("FACTORY CHECK").toString();
#else
        etcInfo["FACTORY CHECK"] = "1";
#endif
        etcInfo["EXHIBITION MODE"] = etcObj.value("EXHIBITION MODE").toString();
        etcInfo["POWER METER"] = etcObj.value("POWER METER").toString();
        etcInfo["PROTOCOL"] = etcObj.value("PROTOCOL").toString();
        etcInfo["VERSION"] = etcObj.value("VERSION").toString();
        etcInfo["VIEW TYPE"] = etcObj.value("VIEW TYPE").toString();
        etcInfo["VPN POPUP"] = etcObj.value("VPN POPUP").toString();
        etcInfo["TUPG"] = etcObj.value("TUPG").toString();
        etcInfo["PRBT"] = etcObj.value("PRBT").toString();
        etcInfo["VER"] = etcObj.value("VER").toString();
        etcInfo["MODBUS DELAY"] = etcObj.value("MODBUS DELAY").toString();

        m_analogInfo.clear();
        m_etc["BAUDRATE"] = !etcInfo["BAUDRATE"].isEmpty() ? etcInfo["BAUDRATE"] : "0";
#if FEATURE_FACTORY
        m_etc["FACTORY CHECK"] = etcInfo["FACTORY CHECK"];
#else
        m_etc["FACTORY CHECK"] = "1";
#endif
        m_etc["EXHIBITION MODE"] = !etcInfo["EXHIBITION MODE"].isEmpty() ? etcInfo["EXHIBITION MODE"] : "0";
        m_etc["POWER METER"] = !etcInfo["POWER METER"].isEmpty() ? etcInfo["POWER METER"] : "0";
        m_etc["PROTOCOL"] = !etcInfo["PROTOCOL"].isEmpty() ? etcInfo["PROTOCOL"] : "0";
        m_etc["VERSION"] = etcInfo["VERSION"];
        m_etc["VIEW TYPE"] = !etcInfo["VIEW TYPE"].isEmpty() ? etcInfo["VIEW TYPE"] : "0";
        m_etc["VPN POPUP"] = !etcInfo["VPN POPUP"].isEmpty() ? etcInfo["VPN POPUP"] : "0";
        m_etc["TUPG"] = etcInfo["TUPG"];
        m_etc["PRBT"] = etcInfo["PRBT"];
        m_etc["VER"] = !etcInfo["VER"].isEmpty() ? etcInfo["VER"] : SW_VER;
        m_etc["MODBUS DELAY"] = !etcInfo["MODBUS DELAY"].isEmpty() ? etcInfo["MODBUS DELAY"] : "500";
    }
}

void ConfigMngr::loadAnalogInfoFromJson()
{
    m_analogInObj = getJsonObject(JSON_AI_CFG_FILE_PATH);

    if(!m_analogInObj.isEmpty())
    {
        QJsonArray analogObj = m_analogInObj["ANALOG_IN"].toArray();

        m_analogInfo.clear();
        for (int i=0; i<analogObj.size(); i++)
        {
            QJsonObject aiObj = analogObj[i].toObject();
            st_analog_info analogInfo;
            // analogInfo.id = aiObj.value("ID").toInt();
            analogInfo.addr = aiObj.value("ADDR").toInt();
            // analogInfo.inputType = aiObj.value("INPUT TYPE").toInt();
            analogInfo.channel = aiObj.value("CHANNEL").toInt();
            // analogInfo.min = aiObj.value("MIN").toDouble();
            // analogInfo.max = aiObj.value("MAX").toDouble();
            // analogInfo.A = aiObj.value("A").toDouble();
            // analogInfo.B = aiObj.value("B").toDouble();
            analogInfo.offset = aiObj.value("OFST").toDouble();
            m_analogInfo.append(analogInfo);
        }
    }
}

void ConfigMngr::loadTempEtcInfoFromJson()
{
    m_tmpEtcObj = getJsonObject(JSON_TEMP_ETC_CFG_FILE_PATH);

    if(!m_tmpEtcObj.isEmpty())
    {
        QString diffPrsPt = m_tmpEtcObj["differential pressure Point"].toString();

        m_tmpEtc.clear();
        m_tmpEtc["differential pressure Point"] = !diffPrsPt.isEmpty() ? diffPrsPt : "1";

    }   
}

QString ConfigMngr::getModbusAddress(int idx)
{
    QString ret = "";
    if(m_modbusAddr.length() <= 1)
        ret = "0|0|0|0|0";
    else
        ret = m_modbusAddr.at(idx);
    return ret;
}

QList<QString> ConfigMngr::getModbusAddressList()
{
    QJsonObject modbusObj = m_systemObj["MODBUS"].toObject();
    QList<QString> modbusAddrList;

    foreach(auto channel, modbusObj.keys())
        modbusAddrList.append(modbusObj[channel].toString());
    
    return modbusAddrList;
}

void ConfigMngr::setModbusInfoToJson(int idx, QString val)
{
    QJsonObject modbusObj = m_systemObj["MODBUS"].toObject();
    m_modbusAddr[idx] = val;
    modbusObj[QString::number(idx)] = val;
    m_systemObj["MODBUS"] = modbusObj;
    setJsonObject(m_systemObj, JSON_CFG_FILE_PATH);
}

QStringList ConfigMngr::getModbusAddress()
{
    return m_modbusAddr;
}

int ConfigMngr::getOverallViewType()
{
    return m_nOverallViewType;
}

int ConfigMngr::getDebuggingPort()
{
    return m_nDebuggingPort;
}

bool ConfigMngr::getPowerMeterMode()
{
    return m_nPowerMeterMode;
}

bool ConfigMngr::getVpnPopupStatus()
{
    return m_bVpnPopupStatus;
}


bool ConfigMngr::getExhibitionMode()
{
    return m_nExhibitionMode;
}

int ConfigMngr::getProtocolType()
{
    return m_nProtocolType;
}

bool ConfigMngr::getFactoryCheckStatus()
{
    return m_bFactoryStatus;
}

int ConfigMngr::getBaudRate()
{
    return m_nBaudRate;
}

bool ConfigMngr::getModbusTcpStatus()
{
    return m_bModbusTcpStatus;
}

int ConfigMngr::getMonitoringMode()
{
    if(QFile::exists("/app/bin/MODBUS"))
        m_nMonitoringMode = 1;
    else if(QFile::exists("/app/bin/MONITOR"))
        m_nMonitoringMode = 2;
    else
        m_nMonitoringMode = 0;

    return m_nMonitoringMode;
}

void ConfigMngr::setMonitoringMode(int mode)
{
    QString filePath = "";
    if(mode == 0)
    {
        if(QFile::exists("/app/bin/MODBUS"))
            QFile::remove("/app/bin/MODBUS");

        if(QFile::exists("/app/bin/MONITOR"))
            QFile::remove("/app/bin/MONITOR");
    }
    else
    {
        if(mode == 1)
            filePath.append("/app/bin/MODBUS");
        else if(mode == 2)
            filePath.append("/app/bin/MONITOR");

        QFile file(filePath);
        file.open(QIODevice::WriteOnly);
        file.close();
    }

    system("sync");
}

void ConfigMngr::updateDbEtcTable(QString key, QString value)
{
    QStringList qryList;
    qryList.append(QString("UPDATE ETC SET _value = '%1' WHERE _key='%2';")
                   .arg(value).arg(key));
    m_dbMngr->executeQuery(qryList);

}

// -----------------------------------------------------------------------------
//  read function
// -----------------------------------------------------------------------------

QList<st_coeff> ConfigMngr::getSlaveCoefficient()
{
    QList<st_coeff> ret;
    m_mutex.lock();
    QList<st_analog_info> aiList = m_analogInfo;
    m_mutex.unlock();

    foreach(auto s, aiList)
    {
        if(s.addr != 0)
        {
            st_coeff tmp;
            tmp.slaveId = s.addr;
            tmp.channel = s.channel;
            tmp.offset = s.offset;
            ret.append(tmp);
        }
    }

    return ret;
}

QDateTime ConfigMngr::getDisWaitTime(QString stackCode)
{
    st_stack_info stackInfo = getStackInfo(stackCode);
    int diff = (QDateTime::currentDateTime().addSecs(stackInfo.disWaitTime * 60).toSecsSinceEpoch()) %300;

    QDateTime endDateTime;
    if(diff >= 150)
        endDateTime = QDateTime::currentDateTime().addSecs((stackInfo.disWaitTime * 60)+(300 - diff));
    else
        endDateTime = QDateTime::currentDateTime().addSecs((stackInfo.disWaitTime * 60)-diff);

    if(stackInfo.disWaitTime == 0)
        endDateTime = QDateTime::currentDateTime();

    return endDateTime;
}

QDateTime ConfigMngr::getPrevWaitTime(QString stackCode)
{
    st_stack_info stackInfo = getStackInfo(stackCode);
    int diff = (QDateTime::currentDateTime().addSecs(stackInfo.prevWaitTime * 60).toSecsSinceEpoch()) % 300;

    QDateTime endDateTime;
    if(diff >= 150)
        endDateTime = QDateTime::currentDateTime().addSecs((stackInfo.prevWaitTime * 60)+(300 - diff));
    else
        endDateTime = QDateTime::currentDateTime().addSecs((stackInfo.prevWaitTime * 60)-diff);

    if(stackInfo.prevWaitTime == 0)
        endDateTime = QDateTime::currentDateTime();

    return  endDateTime;
}

void ConfigMngr::readSystemInfoToJson(QJsonObject obj)
{
    st_system_info tmp;
    tmp.id = 1;
    tmp.companyCode = obj.value("COMPANY CODE").toString();
    tmp.pw = obj.value("PASSWORD").toString();
    tmp.fwVer = obj.value("FW VER").toString();
    tmp.verDate = obj.value("VER DATE").toString();
    tmp.hashCode = obj.value("HASH CODE").toString();
    tmp.manCode = obj.value("MAN CODE").toString();
    tmp.gwModel = obj.value("MODEL NAME").toString();
    tmp.ntpIp = obj.value("NTP IP").toString();
    tmp.ntpPort = obj.value("NTP PORT").toString();
    tmp.ntpTime = obj.value("NTP SYNC TIME").toString();
    tmp.ntpLastUpdatedDate = obj.value("NTP UPDATED TIME").toInt();
    tmp.tupgIp = obj.value("TUPG IP").toString();
    tmp.tupgPort = obj.value("TUPG PORT").toString();
    tmp.tupgOldIp = obj.value("TUPG PREV IP").toString();
    tmp.tupgOldPort = obj.value("TUPG PREV PORT").toString();
    m_systemInfo = tmp;

    bool isChanged = false;
    QString ver = QString("%1-LUX-%2").arg(tmp.gwModel).arg(SW_VER);
    if(tmp.fwVer != ver)
    {
        m_systemInfo.fwVer = ver;
        isChanged = true;
    }

    QString hashCode = dutil::getBianaryHashCode().toHex();
    if(hashCode != m_systemInfo.hashCode)
    {
        m_systemInfo.hashCode = hashCode;
        isChanged = true;
    }

    if(isChanged)
        setSystemInfoToJson(m_systemInfo);
}

void ConfigMngr::readStackInfoToJson(QJsonObject obj)
{
    m_stackInfo.clear();

    QJsonArray stackArray;
    stackArray = obj["STACK"].toArray();

    foreach (auto stack, stackArray)
    {
        QJsonObject stackObj = stack.toObject();

        st_stack_info tmpStack;
        tmpStack.id = stackObj.value("ID").toInt();;
        tmpStack.stackCode = stackObj.value("CODE").toString();
        tmpStack.tfdtTime = stackObj.value("TFDT TIME").toString();
        tmpStack.sendType = stackObj.value("SEND TYPE").toInt();
        tmpStack.disWaitTime = stackObj.value("DIS WAIT TIME").toInt();
        tmpStack.prevWaitTime = stackObj.value("PRE WAIT TIME").toInt();
        m_stackInfo.append(tmpStack);
    }
}

void ConfigMngr::readItemInfoToJson(QJsonObject itemObj)
{
    m_itemInfo.clear();

    QJsonArray itemArray;
    itemArray = itemObj["ITEMS"].toArray();

    foreach (auto item, itemArray)
    {
        QJsonObject itemObj = item.toObject();

        st_item_info tmpItem;
        tmpItem.stack = itemObj.value("STACK CODE").toString();
        tmpItem.facType = itemObj.value("FAC TYPE").toInt();
        tmpItem.facCode = itemObj.value("FAC CODE").toString();
        tmpItem.facNumber = itemObj.value("FAC NUMBER").toString();
        tmpItem.itemCode = itemObj.value("ITEM CODE").toString();
//        tmpItem.itemDesc = itemObj.value("ITEM CODE").toInt();
        tmpItem.rep = itemObj.value("REPRESENTATIVE").toBool();
        tmpItem.repFacCode = itemObj.value("REP CODE").toString();
        tmpItem.min = itemObj.value("AI MIN").toDouble();
        tmpItem.max = itemObj.value("AI MAX").toDouble();
        tmpItem.stdMin = itemObj.value("STD MIN").toDouble();
        tmpItem.outMin = itemObj.value("AO MIN").toDouble();
        tmpItem.outMax = itemObj.value("AO MAX").toDouble();
        tmpItem.drvMode = 0;
        if(tmpItem.itemCode == "A")
            tmpItem.itemDesc = "전류(대표)";
        else if(tmpItem.itemCode == "D")
            tmpItem.itemDesc = "차압";
        else if(tmpItem.itemCode == "T")
            tmpItem.itemDesc = "온도";
        else if(tmpItem.itemCode == "H")
            tmpItem.itemDesc = "pH";
        else if(tmpItem.itemCode == "a")
            tmpItem.itemDesc = "전류2번";
        else if(tmpItem.itemCode == "b")
        {
            tmpItem.itemDesc = "전류(교대1)";
            tmpItem.drvMode = 1;
        }
        else if(tmpItem.itemCode == "c")
        {
            tmpItem.itemDesc = "전류(교대2)";
            tmpItem.drvMode = 1;
        }
        else if(tmpItem.itemCode == "e")
        {
            tmpItem.itemDesc = "전류(교대3)";
            tmpItem.drvMode = 1;
        }
        else if(tmpItem.itemCode == "f")
        {
            tmpItem.itemDesc = "전류(교대4)";
            tmpItem.drvMode = 1;
        }
        else if(tmpItem.itemCode == "d")
            tmpItem.itemDesc = "차압2번";
        else if(tmpItem.itemCode == "t")
            tmpItem.itemDesc = "온도2번";
        else if(tmpItem.itemCode == "h")
            tmpItem.itemDesc = "pH2번";
        else if(tmpItem.itemCode == "P")
            tmpItem.itemDesc = "적산전력";

        tmpItem.commType = itemObj.value("COM TYPE").toInt();
        tmpItem.modbusAddr = itemObj.value("MODBUS ADDR").toString();
        tmpItem.channel = itemObj.value("CHANNEL").toString();
        tmpItem.maintenance = itemObj.value("MAINENANCE").toInt();
        tmpItem.send = itemObj.value("SEND").toInt();
        tmpItem.modbusSendAddr = itemObj.value("MODBUS SEND ADDR").toInt();
        tmpItem.facNumber2 = itemObj.value("FAC NUMBER2").toString();
        tmpItem.facDesc = itemObj.value("FAC DESC").toString();

        m_itemInfo.push_back(tmpItem);
    }
}


void ConfigMngr::readNetworkInfoToJson(QJsonObject obj)
{
    m_networkInfo.clear();
    QJsonArray networkArray;
    networkArray = obj["NETWORK"].toArray();

    m_bModbusTcpStatus = false;
    foreach (auto network, networkArray)
    {
        QJsonObject networkObj = network.toObject();
        st_net_info tmpNet;
        tmpNet.dest = networkObj.value("DESTINATION").toInt();
        tmpNet.desc = networkObj.value("DESC").toString();
        tmpNet.ip = networkObj.value("IP").toString();
        tmpNet.port = networkObj.value("PORT").toString();
        tmpNet.netmask = networkObj.value("SUBNET").toString();
        tmpNet.gateway = networkObj.value("GATEWAY").toString();
        tmpNet.use = 1;
        m_networkInfo.append(tmpNet);
        
        if(tmpNet.dest == ConfigMngr::E_LOCAL_IP_2)
            m_bModbusTcpStatus = true;
    }
}

void ConfigMngr::readModbusInfoToJson(QJsonObject obj)
{
    m_modbusAddr.clear();
    QJsonObject modbusObj = obj.value("MODBUS").toObject();
    m_modbusAddr.append(modbusObj.value("0").toString());
    m_modbusAddr.append(modbusObj.value("1").toString());
}

void ConfigMngr::readAnalogInfoToJson(QJsonObject obj)
{
    m_analogInfo.clear();
    QJsonArray analogArray;
    analogArray = obj["ANALOG_IN"].toArray();

    foreach (auto analog, analogArray)
    {
        QJsonObject analogObj = analog.toObject();
        st_analog_info tmpAnalog;
        tmpAnalog.addr = analogObj.value("ADDR").toInt();
        tmpAnalog.channel = analogObj.value("CHANNEL").toInt();
        tmpAnalog.offset = analogObj.value("OFST").toDouble();
        m_analogInfo.append(tmpAnalog);
    }
}

void ConfigMngr::readEtcToJson(QJsonObject obj)
{
    m_etc.clear();
    QJsonObject etcObj = obj.value("ETC").toObject();
    m_etc["BAUDRATE"] = etcObj.value("BAUDRATE").toString();
#if FEATURE_FACTORY
    m_etc["FACTORY CHECK"] = etcObj.value("FACTORY CHECK").toString();
#else
    m_etc["FACTORY CHECK"] = "1";
#endif
    m_etc["EXHIBITION MODE"] = etcObj.value("EXHIBITION MODE").toString();
    m_etc["POWER METER"] = etcObj.value("POWER METER").toString();
    m_etc["PROTOCOL"] = etcObj.value("PROTOCOL").toString();
    m_etc["VERSION"] = etcObj.value("VERSION").toString();
    m_etc["VIEW TYPE"] = etcObj.value("VIEW TYPE").toString();
    m_etc["VPN POPUP"] = etcObj.value("VPN POPUP").toString();
    m_etc["TUPG"] = etcObj.value("TUPG").toString();
    m_etc["PRBT"] = etcObj.value("PRBT").toString();
    m_etc["VER"] = etcObj.value("VER").toString();

    if(etcObj.value("MODBUS DELAY").toString() == "")
        m_etc["MODBUS DELAY"] = "500";
    else
        m_etc["MODBUS DELAY"] = etcObj.value("MODBUS DELAY").toString();

    if(m_etc["VER"] != SW_VER)
        setEtcInfoToJson("VER", SW_VER);
}

void ConfigMngr::readSlaveTypeToJson(QJsonObject obj)
{
    m_slaveType.clear();
    QJsonObject slaveTypeObj = obj.value("SLAVE TYPE").toObject();

    foreach(auto slaveId, slaveTypeObj.keys())
    {
        QString id = slaveId.split(" ").at(1);
        QString type = slaveTypeObj[slaveId].toString();

        m_slaveType[id] = type;
    }
}

void ConfigMngr::readTempEtcToJson(QJsonObject obj)
{
    m_tmpEtc.clear();
    m_tmpEtc["differential pressure Point"] = obj.value("differential pressure Point").toString();
}

bool ConfigMngr::checkSystemInfo(QString path)
{
    bool isValid = false;

    m_systemObj = getJsonObject(path);

    if(!m_systemObj.isEmpty())
    {
        isValid = true;
        readSystemInfoToJson(m_systemObj);
        readNetworkInfoToJson(m_systemObj);
        readModbusInfoToJson(m_systemObj);
        readEtcToJson(m_systemObj);
        readSlaveTypeToJson(m_systemObj);
    }

    return isValid;
}

bool ConfigMngr::checkStackInfo(QString path)
{
    bool isValid = false;   

    // bool isExists = false;
    m_stackObj = getJsonObject(path);

    // foreach(auto stackInfo, m_stackObj["STACK"].toArray())
    // {
    //     if (!stackInfo.toObject()["CODE"].toString().isEmpty())
    //     {
    //         isExists = true;
    //         break;
    //     }
    // }

    // if(!m_stackObj.isEmpty() && isExists)
    if(!m_stackObj.isEmpty())
    {
        isValid = true;
        readStackInfoToJson(m_stackObj);
    }

    return isValid;
}

bool ConfigMngr::checkItemInfo(QString path)
{
    bool isValid = false;   

    m_itemObj = getJsonObject(path);

    // if(!m_itemObj.isEmpty() && !m_itemObj["ITEMS"].toArray().isEmpty())
    if(!m_itemObj.isEmpty())
    {
        isValid = true;
        readItemInfoToJson(m_itemObj);
    }

    return isValid;
}

bool ConfigMngr::checkAnalogInfo(QString path)
{
    bool isValid = false;

    m_analogInObj = getJsonObject(path);

    // if(!m_analogInObj.isEmpty() && m_analogInObj["ANALOG_IN"].toArray().size() >= 8)
    if(!m_analogInObj.isEmpty())
    {
        isValid = true;
        readAnalogInfoToJson(m_analogInObj);
    }

    return isValid;
}

bool ConfigMngr::checkTempEtcInfo(QString path)
{
    bool isValid = false;

    m_tmpEtcObj = getJsonObject(path);

    // if(!m_tmpEtcObj.isEmpty() && !m_tmpEtcObj["differential pressure Point"].toString().isEmpty())
    if(!m_tmpEtcObj.isEmpty())
    {
        isValid = true;
        readTempEtcToJson(m_tmpEtcObj);
    }

    return isValid;
}

bool ConfigMngr::checkIPv4Format(QString addr)
{
    bool isValid = false;

    if (!QString(addr).isEmpty())
    {
        QRegExp ipRegex("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)(\\.|$)){4}$");
        isValid = ipRegex.exactMatch(addr);
    }

    return isValid;
}

bool ConfigMngr::verifyModbusTcpAddr(QString ip, QString port, QString netmask, QString gateway)
{
    if (!checkIPv4Format(ip))
        return false;

    if (!port.isEmpty())
    {
        bool isValid;
        int num = port.toInt(&isValid);
        if (isValid && ((num < 0) || (num > 65535)))
        {
            return false;
        }
    }

    if (!checkIPv4Format(netmask))
        return false;

    // if (!gateway.isEmpty() && !checkIPv4Format(gateway))  // 공백 허용 createInterfaceFile, createRouteTable 먼저 수정 필요
    if (!checkIPv4Format(gateway))
        return false;

    return true;
}

void ConfigMngr::createInterfaceFile()
{
    system("rm -rf ./interfaces");
    system("sync");

    QList<st_net_info> netInfo = m_networkInfo;
    QFile *pFile = new QFile("./interfaces");

    if(pFile->open(QIODevice::ReadWrite))
    {
        QTextStream out(pFile);
        out << "auto lo" << "\n";
        out << "iface lo inet loopback" << "\n";
        out << "\n";

        foreach(auto net, netInfo)
        {
            if(net.use)
            {
                QString def = "";
                switch (net.dest) {
                case ConfigMngr::E_LOCAL_IP_1:
                    out << "auto eth0" << "\n";
                    out << "iface eth0 inet static" << "\n";
                    out << "address " << net.ip << "\n";
                    out << "netmask " << net.netmask << "\n";
                    out << "gateway " << net.gateway << "\n";
                    def = net.ip.left(net.ip.lastIndexOf("."));
                    out << "broadcast " << def << ".255" << "\n";
                    out << "\n";
                    break;

                case ConfigMngr::E_LOCAL_IP_2:
                    out << "auto eth1" << "\n";
                    out << "iface eth1 inet static" << "\n";
                    out << "address " << net.ip << "\n";
                    out << "netmask " << net.netmask << "\n";
                    out << "gateway " << net.gateway << "\n";
                    QString def = net.ip.left(net.ip.lastIndexOf("."));
                    out << "broadcast " << def << ".255" << "\n";
                    out << "\n";
                    break;
                }
            }
            else
            {
                switch (net.dest) {
                case ConfigMngr::E_LOCAL_IP_1:
                    out << "auto eth0" << "\n";
                    out << "iface eth0 inet dhcp" << "\n\n";
                    break;

                case ConfigMngr::E_LOCAL_IP_2:
                    out << "auto eth1" << "\n";
                    out << "iface eth1 inet dhcp" << "\n\n";
                    break;
                }
            }
        }
        pFile->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                                      | QFile::ReadGroup|QFile::ExeGroup
                                      | QFile::ReadOther|QFile::ExeOther);
    }

    pFile->close();
    delete pFile;
}


void ConfigMngr::createRouteTable()
{
    system("rm -rf ./routeTable.sh");
    system("sync");

    QList<st_net_info> netInfo = m_networkInfo;
    QFile *pFile = new QFile("./routeTable.sh");

    if(pFile->open(QIODevice::ReadWrite))
    {
        QTextStream out(pFile);

        QString gw0, gw1;
        QString Loc1, Loc2;

        foreach(auto net, netInfo)
        {
            QString def = "";
            if(net.use)
            {
                switch (net.dest) {
                case ConfigMngr::E_LOCAL_IP_1:
                    gw0 = net.gateway;
                    Loc1 = net.ip.left(net.ip.lastIndexOf("."));
                    out << "route add default gw "<< gw0 <<" dev eth0\n";
                    out << "route add -net "<< net.ip.left(net.ip.lastIndexOf(".")) <<".0 "
                        << "netmask " << net.netmask  << " gw " << gw0 << " eth0\n";
                    break;

                case ConfigMngr::E_LOCAL_VPN_SERVER:
                    if(Loc1 != net.ip.left(net.ip.lastIndexOf(".")))
                    {
                        out << "route add -net "<< net.ip.left(net.ip.lastIndexOf(".")) <<".0 "
                            << "netmask " << net.netmask  << " gw " << gw0 << " eth0\n";
                    }
                    break;

                case ConfigMngr::E_LOCAL_IP_2:
                    if (CONFIG->verifyModbusTcpAddr(net.ip, net.port, net.netmask, net.gateway))
                    {
                        gw1 = net.gateway;
                        Loc2 = net.ip.left(net.ip.lastIndexOf("."));
                        // out << "route add default gw "<< gw1 <<" dev eth1\n";
                        out << "route add -net "<< net.ip.left(net.ip.lastIndexOf(".")) <<".0 "
                            << "netmask " << net.netmask  << " gw " << gw1 << " eth1\n";
                    }
                    break;

                case ConfigMngr::E_LOCAL_DCS_SERVER:
                    if(Loc1 != net.ip.left(net.ip.lastIndexOf(".")))
                    {
                        out << "route add -net "<< net.ip.left(net.ip.lastIndexOf(".")) << ".0 "
                            << "netmask " << net.netmask  << " gw " << gw1 << " eth1\n";
                    }
                    break;
                }
            }
        }
        pFile->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                                      | QFile::ReadGroup|QFile::ExeGroup
                                      | QFile::ReadOther|QFile::ExeOther);
    }

    pFile->close();
    delete pFile;
}


QJsonObject ConfigMngr::getJsonObject(QString path)
{
    QJsonObject retObj;
    QFile file;
    file.setFileName(path);

    if(!file.open(QIODevice::ReadOnly)){
        qDebug() << "Json filef couldn't be opened/found";
        return retObj;
    }

    QByteArray byteArray;
    byteArray = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument jsonDoc;
    jsonDoc = QJsonDocument::fromJson(byteArray, &parseError);
    if(parseError.error != QJsonParseError::NoError)
    {
        qWarning() << "Parse error at " << parseError.offset << ":" << parseError.errorString();
    }
    else
        retObj = jsonDoc.object();

    return retObj;
}

void ConfigMngr::setJsonObject(QJsonObject &obj, QString path)
{
    QString cmd;

    QFile file;
    file.setFileName(path);

    if(!file.open(QIODevice::WriteOnly)){
        qDebug() << "Json filef couldn't be opened/found";
        return;
    }

    QJsonDocument doc(obj);
    QString strJson(doc.toJson(QJsonDocument::Indented));

    QTextStream out(&file);
    out << strJson;
    file.close();

    if (QFile::exists(path))
    {
        cmd.append(QString("cp %1 %1.bak").arg(path));
        system(cmd.toUtf8());
    }

    system("sync");
}

// ----------------------------------------------------
// old read config from db
// ----------------------------------------------------
void ConfigMngr::readSystemInfo()
{
    QString qry = "SELECT * FROM SYSTEM";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry, true);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        int fieldCount = static_cast<int>(res->field_count);

        st_system_info tmp;
        if( (row=mysql_fetch_row(res)) != nullptr)
        {
            QStringList columnData;
            for(int i=0;i<fieldCount;i++)
                columnData.append(row[i]);

            tmp.id = columnData[0].toInt();
            tmp.companyCode = columnData[1];
            tmp.pw = QByteArray::fromBase64(columnData[2].toUtf8());
            tmp.fwVer = columnData[3];
            tmp.verDate = columnData[4];
            tmp.hashCode = QByteArray::fromHex(columnData[5].toUtf8());
            tmp.verUpdated = columnData[6].toInt();
            tmp.manCode = columnData[7];
            tmp.gwModel = columnData[8];
            tmp.ntpIp = columnData[9];
            tmp.ntpPort = columnData[10];
            tmp.ntpTime = columnData[11];
            tmp.ntpLastUpdatedDate = columnData[12].toInt();
            tmp.tupgIp = columnData[13];
            tmp.tupgPort = columnData[14];
            tmp.tupgOldIp = columnData[15];
            tmp.tupgOldPort = columnData[16];
        }
        m_systemInfo = tmp;
        mysql_free_result(res);
    }
}

void ConfigMngr::readStackInfo()
{
    QString qry = "SELECT * FROM STACK";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry, true);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        int fieldCount = static_cast<int>(res->field_count);

        m_stackInfo.clear();
        st_stack_info tmp;
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QStringList columnData;
            for(int i=0;i<fieldCount;i++)
                columnData.append(row[i]);

            tmp.id = columnData[0].toInt();
            tmp.stackCode = columnData[1];
            tmp.tfdtTime = columnData[2];
            tmp.sendType = columnData[3].toInt();
            tmp.disWaitTime = columnData[4].toInt();
            tmp.prevWaitTime = columnData[5].toInt();
            m_stackInfo.append(tmp);
        }
        mysql_free_result(res);
    }
}

void ConfigMngr::readItemInfo()
{
    QString qry = "SELECT * FROM ITEMS ORDER BY _stack, _facCode ASC;";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry, true);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        int fieldCount = static_cast<int>(res->field_count);

        m_itemInfo.clear();
        QString _stack = "";
        st_stack_info tmp;
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QStringList columnData;
            for(int i=0;i<fieldCount;i++)
                columnData.append(row[i]);

            st_item_info tmpItem;
            _stack = columnData[0];
            tmpItem.stack = columnData[0];
            tmpItem.facType = columnData[1].toInt();
            tmpItem.facCode = columnData[2];
            tmpItem.facNumber = columnData[3];
            tmpItem.itemCode = columnData[4];
            tmpItem.itemDesc = columnData[5];
            tmpItem.rep = (columnData[6].toInt()==0)?false:true;
            tmpItem.repFacCode = columnData[7];
            tmpItem.min = columnData[8].toDouble();
            tmpItem.max = columnData[9].toDouble();
            tmpItem.stdMin = columnData[10].toDouble();
            tmpItem.outMin = columnData[11].toDouble();
            tmpItem.outMax = columnData[12].toDouble();
            tmpItem.outUse = columnData[13].toDouble();
            tmpItem.commType = columnData[14].toInt();
            tmpItem.modbusAddr = columnData[15];
            tmpItem.channel = columnData[16];
            tmpItem.maintenance = columnData[17].toInt();
            tmpItem.use = columnData[18].toInt();
            tmpItem.send = columnData[19].toInt();
            tmpItem.modbusSendAddr = columnData[20].toInt();

            m_itemInfo.push_back(tmpItem);
        }
        mysql_free_result(res);

        if((_stack == "") && (m_stackInfo.length() > 0))
        {
            _stack = m_stackInfo.at(0).stackCode;
            if(_stack != "")
            {
                QStringList qryList;
                qryList.append(QString("UPDATE ITEMS SET _stack='%1'").arg(_stack));
                m_dbMngr->executeQuery(qryList);
                m_nBlockLoop--;

                if(m_nBlockLoop == 0)
                    readItemInfo();
            }
        }
    }
}
void ConfigMngr::readNetworkInfo()
{
    QString qry = "SELECT * FROM NETWORKS";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry, true);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        int fieldCount = static_cast<int>(res->field_count);

        m_networkInfo.clear();
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QStringList columnData;
            for(int i=0;i<fieldCount;i++)
                columnData.append(row[i]);

            st_net_info tmpNet;
            tmpNet.dest = columnData[0].toInt();
            tmpNet.desc = columnData[1];
            tmpNet.ip = QByteArray::fromBase64(columnData[2].toUtf8());
            tmpNet.port = QByteArray::fromBase64(columnData[3].toUtf8());
            tmpNet.netmask = QByteArray::fromBase64(columnData[4].toUtf8());
            tmpNet.gateway = QByteArray::fromBase64(columnData[5].toUtf8());
            tmpNet.use = columnData[6].toInt();
            m_networkInfo.append(tmpNet);
        }
        mysql_free_result(res);
    }
}

void ConfigMngr::readAnalogInfo()
{
    QString qry = "SELECT * FROM ANALOG_IN";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry, true);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        int fieldCount = static_cast<int>(res->field_count);

        m_analogInfo.clear();
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QStringList columnData;
            for(int i=0;i<fieldCount;i++)
                columnData.append(row[i]);

            st_analog_info tmpAnalog;
            tmpAnalog.addr = columnData[1].toInt();
            tmpAnalog.channel = columnData[3].toInt();
            tmpAnalog.offset = columnData[8].toDouble();
            m_analogInfo.append(tmpAnalog);
        }
        mysql_free_result(res);
    }
}

void ConfigMngr::readModbusAddr()
{
    QString qry = "SELECT * FROM MODBUS";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry, true);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        m_modbusAddr.clear();
        while( (row=mysql_fetch_row(res)) != nullptr)
            m_modbusAddr.append(row[1]);

        mysql_free_result(res);
    }
}

void ConfigMngr::readEtc()
{
    QString qry = "SELECT * FROM ETC";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry, true);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString key = row[0];
            QString value = row[1];
            m_etc[key] = value;
        }
        mysql_free_result(res);
    }
}
