#include "AutoSettingModel.h"
#include "CommonModel.h"
#include <unistd.h>
#include <QDir>
#include <QDebug>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

#include "SystemSettingModel.h"
#include "StackSettingModel.h"
#include "NetworkSettingModel.h"

AutoSettingModel::AutoSettingModel(QObject *parent) : QObject(parent)
{

}

AutoSettingModel* AutoSettingModel::getInstance()
{
    static AutoSettingModel  obj;
    return &obj;
}

QList<QString> AutoSettingModel::getSettingList()
{
    QList<QString>  filePath;
    QDir     dir;
#if FEATURE_DESKTOP
    QString  usbRoot = "/app/log/";
#else
    QString  usbRoot = CommonModel::getInstance()->getUsbRoot();
#endif
    if (usbRoot != "null")
    {
        dir.setPath(usbRoot);
        dir.setNameFilters(QStringList() << "*.dxg");
        dir.setFilter(QDir::Files);

        QFileInfoList fileInfoList = dir.entryInfoList();
        for (int i = 0; i < fileInfoList.size(); ++i)
        {
            QFileInfo fInfo = fileInfoList.at(i);
            filePath.push_back(fInfo.fileName().toUtf8());
        }
    }
    return filePath;
}

int AutoSettingModel::setSettingData(QString path, bool isLocalFile)
{
    CONFIG->setDbBlock();
    QString  usbRoot = "";
#if FEATURE_DESKTOP
     usbRoot = "/app/log";
     system(QString("cp %1/%2 /app/bin/%2").arg(usbRoot).arg(path).toUtf8());
     system("sync");
#else
    if(isLocalFile)
        usbRoot = "/app/bin";
    else if(path == "exhibition_cfg.dxg")
        usbRoot = "/app/bin";
    else
    {
        usbRoot = CommonModel::getInstance()->getUsbRoot();
    }
#endif

//    CONFIG->updateDbEtcTable("CONFIG", path );
    QString fileName = QString("%1/%2").arg(usbRoot).arg(path);
    QFile *file = new QFile(fileName);

    qDebug() << QString("%1/%2").arg(usbRoot).arg(path);

    QJsonDocument doc;

    if(file->open(QIODevice::ReadOnly))
    {
        QString readData = file->readAll();
        QByteArray br = readData.toUtf8();
        QJsonParseError parseErr;
        doc = QJsonDocument::fromJson(br, &parseErr);

        if(doc.isNull())
        {
            file->close();
            return E_AUTOSETTING_ERR_FORMAT;
        }

        file->close();
    }

    if(!doc.isNull())
    {
        QJsonObject obj = doc.object();

        // stack setting
        QStringList STACK_LIST;
        STACK_LIST.append(obj["STACK CODE 1"].toString().trimmed());
        STACK_LIST.append(obj["STACK CODE 2"].toString().trimmed());
        STACK_LIST.append(obj["STACK CODE 3"].toString().trimmed());
        STACK_LIST.append(obj["STACK CODE 4"].toString().trimmed());

        STACK_LIST.removeDuplicates();
        STACK_LIST.removeOne("");

        // system Setting
        QString COMPANY_CODE = obj["COMPANY CODE"].toString().trimmed();

        QString ntpSyncTime = QString("%1").arg(COMPANY_CODE.toInt() % 24).trimmed();
        ntpSyncTime.append("00");
        if(ntpSyncTime.length() != 4)
            ntpSyncTime.push_front("0");

        // slave type setting
        QMap<QString, QString> slaveTypeMap;
        QJsonObject slaveTypeObj = obj["SLAVE TYPE"].toObject();

        foreach(auto slaveId, slaveTypeObj.keys())
        {
            QString id = slaveId.split(" ").at(1).trimmed();
            QString value = slaveTypeObj[slaveId].toString().trimmed();
            slaveTypeMap[id] = value;
        }
        
        // item Setting
        QJsonArray arrItems = obj["ITEMS"].toArray();
        QList<st_item_info> itemList;
        QStringList strListRelationStack;
        QStringList strListRelationRep;
        QStringList strListRelationFacCode;
        QStringList checkDuplicateItem;

        QStringList modbusAddr;
        bool checkSupAlt = false;

        for(int i=0;i<arrItems.size(); i++)
        {
            QJsonObject itemObj = arrItems[i].toObject();
            QString STACK_CODE = itemObj["STACK CODE"].toString().trimmed();
            QString FACILITY_CODE = itemObj["FACILITY CODE"].toString().trimmed();
            QString MEASURE_TYPE = itemObj["MEASURE TYPE"].toString().trimmed();
            QString INPUT_CHANNEL = itemObj["INPUT CHANNEL"].toString().trimmed();
            QString RELATIONSHIP_CODE = itemObj["RELATIONSHIP CODE"].toString().trimmed();
            QString MODBUSADDR = itemObj["MODBUS ADDR"].toString().trimmed();
            QString MODBUS_SEND_ADDR = itemObj["MODBUS SEND ADDR"].toString().trimmed();
            QString ITEM_MAX = itemObj["MAX"].toString().trimmed();
            QString FAC_NUMBER = itemObj["FAC NUMBER"].toString().trimmed();
            QString FAC_DESC = itemObj["FAC DESC"].toString().trimmed();

            QString uniqueCode = QString("%1%2").arg(STACK_CODE).arg(FACILITY_CODE);

            checkDuplicateItem.append(uniqueCode);

            st_item_info item;
            if(FACILITY_CODE.contains("E"))
                item.facType = 0;
            else if(FACILITY_CODE.contains("P"))
                item.facType = 1;
            else if(FACILITY_CODE.contains("F"))
                item.facType = 2;

            item.stack = STACK_CODE;
            item.facCode = FACILITY_CODE.left(3);
            item.facNumber = FACILITY_CODE.mid(3,2);

            item.itemCode = FACILITY_CODE.right(1);
            item.rep = false;
            item.drvMode = 0;

            if(item.itemCode == "A")
            {
                item.itemDesc = "전류(대표)";
                if(item.facType == 0)
                    item.rep = true;
            }
            else if(item.itemCode == "D")
                item.itemDesc = "차압";
            else if(item.itemCode == "T")
                item.itemDesc = "온도";
            else if(item.itemCode == "H")
                item.itemDesc = "pH";
            else if(item.itemCode == "a")
                item.itemDesc = "전류2번";
            else if(item.itemCode == "b")
            {
                item.itemDesc = "전류(교대1)";
                item.drvMode = 1;
                checkSupAlt = true;
            }
            else if(item.itemCode == "c")
            {
                item.itemDesc = "전류(교대2)";
                item.drvMode = 1;
                checkSupAlt = true;
            }
            else if(item.itemCode == "e")
            {
                item.itemDesc = "전류(교대3)";
                item.drvMode = 1;
                checkSupAlt = true;
            }
            else if(item.itemCode == "f")
            {
                item.itemDesc = "전류(교대4)";
                item.drvMode = 1;
                checkSupAlt = true;
            }
            else if(item.itemCode == "d")
                item.itemDesc = "차압2번";
            else if(item.itemCode == "t")
                item.itemDesc = "온도2번";
            else if(item.itemCode == "h")
                item.itemDesc = "pH2번";
            else if(item.itemCode == "P")
                item.itemDesc = "적산전력";

            item.facNumber2 = FAC_NUMBER;
            item.facDesc = FAC_DESC;

            if(RELATIONSHIP_CODE != "")
            {
                QStringList repCodeList = RELATIONSHIP_CODE.split(":");
                foreach (auto repCode, repCodeList)
                {
                    strListRelationStack.append(STACK_CODE);
                    strListRelationRep.append(repCode);
                    strListRelationFacCode.append(FACILITY_CODE.left(5));
                }
            }

            if(MEASURE_TYPE == "ANALOG" && MODBUSADDR != "")
                return E_AUTOSETTING_ERR_VALUE;
            else if(MEASURE_TYPE == "MODBUS" && (MODBUSADDR == "" || MODBUSADDR == "MAIN"))
                return E_AUTOSETTING_ERR_VALUE;
            
            item.modbusAddr = MODBUSADDR;

            int slaveType = dwtype::E_SLAVE_TYPE_CT8AI2;
            if (item.modbusAddr != "" && slaveTypeMap.contains(item.modbusAddr))
                slaveType = slaveTypeMap[item.modbusAddr].toInt();

            // 구버전 CT-8, AI-2 Slave 보드는 MODBUS 채널 입력 포맷이 1 형태이다가
            // 신규 CT-8, AI-8 or CT-12, AI-4 Slave 보드는 CT-1 형태로 변경
            // 혹시 모를 호환성을 위해 기존 양식도 수용할 수 있도록 여지를 남겨둠
            if (INPUT_CHANNEL.contains("-"))
                item.channel = INPUT_CHANNEL.split("-")[1];  // CT-1 => 1
            else
                item.channel = INPUT_CHANNEL;

            if(MEASURE_TYPE == "ANALOG")
                item.commType = dwtype::E_COMM_TYPE_ANALOG;
            else if(MEASURE_TYPE == "RTD")
                item.commType = dwtype::E_COMM_TYPE_RTD;
            else if(MEASURE_TYPE == "TC")
                item.commType = dwtype::E_COMM_TYPE_TC;
            else if(MEASURE_TYPE == "MODBUS")
            {
                item.commType = dwtype::E_COMM_MODBUS;
                if (INPUT_CHANNEL.contains("-"))
                {
                    QString portType = INPUT_CHANNEL.split("-")[0];  // CT-1 => CT
                    int tmpCh = INPUT_CHANNEL.split("-")[1].toInt();  // CT-1 => 1

                    if (portType == "CT")
                    {
                        if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI2)
                        {
                            if(tmpCh < 0 || tmpCh > 7)
                                return E_AUTOSETTING_ERR_VALUE;
                        }
                        else if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI8)
                        {
                            if(tmpCh < 1 || tmpCh > 8)
                                return E_AUTOSETTING_ERR_VALUE;
                        }
                        else if (slaveType == dwtype::E_SLAVE_TYPE_CT12AI4)
                        {
                            if(tmpCh < 1 || tmpCh > 12)
                                return E_AUTOSETTING_ERR_VALUE;
                        }

                        if (slaveType != dwtype::E_SLAVE_TYPE_CT8AI2)
                            item.channel = QString::number(tmpCh - 1);

                    }
                    else if (portType == "AI")
                    {
                        if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI8)
                        {
                            if(tmpCh < 1 || tmpCh > 8)
                                return E_AUTOSETTING_ERR_VALUE;

                            item.channel = QString::number(tmpCh + 7);
                        }
                        else if (slaveType == dwtype::E_SLAVE_TYPE_CT12AI4)
                        {
                            if(tmpCh < 1 || tmpCh > 4)
                                return E_AUTOSETTING_ERR_VALUE;
                            
                            item.channel = QString::number(tmpCh + 11);
                        }
                        else if (slaveType == dwtype::E_SLAVE_TYPE_AI16)
                        {
                            if(tmpCh < 1 || tmpCh > 16)
                                return E_AUTOSETTING_ERR_VALUE;
                            
                            item.channel = QString::number(tmpCh - 1);
                        }
                    }
                    else if (portType == "RTD(mA)")
                    {
                        if(tmpCh != 8)
                            return E_AUTOSETTING_ERR_VALUE;
                    }
                    else if (portType == "CT(mA)")
                    {
                        if(tmpCh != 9)
                            return E_AUTOSETTING_ERR_VALUE;
                    }
                }
            }

            if(MODBUS_SEND_ADDR == "")
                item.modbusSendAddr = -1;
            else
                item.modbusSendAddr = MODBUS_SEND_ADDR.toInt();

            // default Value
            item.min = 4.0;
            item.max = 20.0;

            if(item.commType == dwtype::E_COMM_MODBUS)
            {
                if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI2 || slaveType == dwtype::E_SLAVE_TYPE_CT8AI8)
                {
                    if(item.channel.toInt() < 8)
                    {
                        item.min = 0;
                        item.max = 100.0;
                    }
                }
                else if (slaveType == dwtype::E_SLAVE_TYPE_CT12AI4)
                {
                    if(item.channel.toInt() < 12)
                    {
                        item.min = 0;
                        item.max = 100.0;
                    }
                }
            }

            if(item.itemCode == "A" || item.itemCode == "a" || item.drvMode == 1)
            {
                item.outMin = 0;
                item.outMax = 100.0;
                item.stdMin = 1;
            }
            else if(item.itemCode == "D" || item.itemCode == "d")
            {
                item.outMin = 0;
                item.outMax = 500.0;
                item.stdMin = 1;
            }
            else if(item.itemCode == "T" || item.itemCode == "t")
            {
                item.outMin = -40;
                item.outMax = 100.0;
                item.stdMin = 1;
            }
            else if(item.itemCode == "H" || item.itemCode == "h")
            {
                item.outMin = 0;
                item.outMax = 14.0;
                item.stdMin = 5.8;
            }
            else
            {
                item.outMin = 0;
                item.outMax = 100.0;
                item.stdMin = 1;
            }

            if(ITEM_MAX != "")
                item.outMax = ITEM_MAX.toDouble();

            item.outUse = true;
            item.maintenance = 0;
            item.use = 1;
            item.send = 1;
            itemList.append(item);

            modbusAddr.append(MODBUSADDR);
        }

        int dupCnt = checkDuplicateItem.removeDuplicates();
        if (dupCnt > 0)
            return E_AUTOSETTING_ERR_VALUE;

        for(int i=0;i<strListRelationStack.length();i++)
        {
            for(int j=0;j<itemList.length();j++)
            {
                QString curItem = QString("%1%2").arg(itemList[j].facCode).arg(itemList[j].facNumber);
                QString item = strListRelationRep.at(i).left(5);
                QString stack = strListRelationStack.at(i);

                if((itemList.at(j).stack == stack) && (curItem == item) && (itemList.at(j).itemCode == "A" || itemList.at(j).drvMode == 1))
                {
                    itemList[j].repFacCode = strListRelationFacCode.at(i);
                }
            }
        }

        // network Setting
        QJsonObject netObj = obj["NETWORK"].toObject();
        QString IOT_IP = netObj["IOT IP"].toString().trimmed();
        QString IOT_PORT = netObj["IOT PORT"].toString().trimmed();
        QString IOT_SUBNET = netObj["IOT SUBNET"].toString().trimmed();
        QString IOT_GATEWAY = netObj["IOT GATEWAY"].toString().trimmed();

        NetworkSettingModel::getInstance()->setLocalIp(IOT_IP);
        NetworkSettingModel::getInstance()->setLocalPort(IOT_PORT);
        NetworkSettingModel::getInstance()->setLocalMask(IOT_SUBNET);
        NetworkSettingModel::getInstance()->setLocalGateway(IOT_GATEWAY);

        QString SERVER_IP = netObj["SERVER IP"].toString().trimmed();
        QString SERVER_PORT = netObj["SERVER PORT"].toString().trimmed();

        NetworkSettingModel::getInstance()->setVpnServerIp(SERVER_IP);
        NetworkSettingModel::getInstance()->setVpnServerPort(SERVER_PORT);

        // ---------- Save All Begin ----------
        LOG_DATA("start AutoSetting mode");
        CONFIG->setEtcInfoToJson("CONFIG", path);

        if(!isLocalFile && !(path == "exhibition_cfg.dxg"))
        {
            deleteOldSettingFile();
            // backupSettingFile();

            system(QString("cp %1/%2 /app/bin/%2").arg(usbRoot).arg(path).toUtf8());
            system("sync");
        }

        StackSettingModel::getInstance()->setStackAutoSetting(STACK_LIST);
        StackSettingModel::getInstance()->saveData(true);

        SystemSettingModel::getInstance()->setCompanyCode(COMPANY_CODE);

        SystemSettingModel::getInstance()->setNtpTime(ntpSyncTime);

        if(STACK_LIST.length() > 1)
            SystemSettingModel::getInstance()->setGwModel("XGATE-D04");
        else
            SystemSettingModel::getInstance()->setGwModel("XGATE");

        CONFIG->setSlaveTypeInfoToJson(slaveTypeMap);

        if(checkSupAlt)
            SystemSettingModel::getInstance()->setGwModel("XGATE-D06");

        SystemSettingModel::getInstance()->saveData();

        CONFIG->setItemInfoToJson(itemList, true);

        QList<QString> addrList = CONFIG->getModbusAddressList();
        if (isLocalFile)
        {
            if ((addrList[0].isEmpty() || addrList[1].isEmpty())  // If invalid value
                || (addrList[0] == "1|2|0|0|0" && addrList[1] == "3|4|0|0|0"))  // If init default
            {
                CONFIG->setModbusInfoToJson(0, "1|0|0|0|0");
                CONFIG->setModbusInfoToJson(1, "2|3|0|0|0");
            }
        }
        else
        {
            CONFIG->setModbusInfoToJson(0, "1|0|0|0|0");
            CONFIG->setModbusInfoToJson(1, "2|3|0|0|0");
        }

        NetworkSettingModel::getInstance()->saveData(false);
        // ---------- Save All End ----------

        system("sync");
        system("cp /app/bin/SystemConfig.bat /app/bin/SystemConfig.bat.bak");
        system("cp /app/bin/StackConfig.bat /app/bin/StackConfig.bat.bak");
        system("cp /app/bin/ItemConfig.bat /app/bin/ItemConfig.bat.bak");
        system("cp /app/bin/AiConfig.bat /app/bin/AiConfig.bat.bak");

        sleep(2);
        // setDbBlock을 하고 잠시 기다려야 하는데 앞에 따로 sleep을 추가하면
        // Autosetting 실행시간이 길어지고 안전상 기존 데이터는 마지막에 삭제
        CONFIG->removeSavedData();
        system("sync");

#ifdef FEATURE_BOARD_ONLY
//        system("reboot");
        exit(0);  // Needed for network setting

        // CONFIG->loadSystemInfoFromJson();
        // CONFIG->loadStackInfoFromJson();
        // CONFIG->loadItemInfoFromJson();
        // CONFIG->loadNetworkInfoFromJson();
        // CONFIG->loadModbusInfoFromJson();
        // CONFIG->loadEtcInfoFromJson();
        // CONFIG->loadAnalogInfoFromJson();
#else
        exit(0);
#endif

        return E_AUTOSETTING_NORMAL;
    }
    
    return E_AUTOSETTING_ERR_FORMAT;
}

bool AutoSettingModel::checkUsb()
{
    char usbRootDir[256] = {0};
    bool ret = dutil::check_dongwoo_usb(usbRootDir);
    return ret;
}

void AutoSettingModel::exportSettingData()
{
    QString usbRoot = CommonModel::getInstance()->getUsbRoot();

    QString fileName;

#ifdef FEATURE_DESKTOP
    fileName.append("/app/bin/");
#else
    fileName.append(usbRoot);
    fileName.append("/");
#endif

    st_system_info systemInfo = CONFIG->getSystemInfo();
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
    QList<st_item_info> itemInfo = CONFIG->getItemInfo();
    QList<st_net_info> networkInfo = CONFIG->getNetworkInfo();
    QMap<QString, QString> slaveTypeInfo = CONFIG->getSlaveTypeInfo();

    fileName.append("EXP_");
    fileName.append(systemInfo.companyCode);
    fileName.append("_");
    fileName.append(stackInfo.at(0).stackCode);
    fileName.append(".dxg");

    QJsonObject Obj;

    Obj["COMPANY CODE"] = systemInfo.companyCode;
    Obj["STACK CODE 1"] = stackInfo.at(0).stackCode;
    Obj["STACK CODE 2"] = stackInfo.at(1).stackCode;
    Obj["STACK CODE 3"] = stackInfo.at(2).stackCode;
    Obj["STACK CODE 4"] = stackInfo.at(3).stackCode;

    QJsonObject networkObj;
    networkObj["IOT IP"] = networkInfo.at(0).ip;
    networkObj["IOT PORT"] = networkInfo.at(0).port;
    networkObj["IOT SUBNET"] = networkInfo.at(0).netmask;
    networkObj["IOT GATEWAY"] = networkInfo.at(0).gateway;
    networkObj["SERVER IP"] = networkInfo.at(1).ip;
    networkObj["SERVER PORT"] = networkInfo.at(1).port;

    Obj["NETWORK"] = networkObj;

    QStringList tmpRelationList;
    for(int i=0;i<stackInfo.length();i++)
    {
        if(stackInfo.at(i).stackCode != "")
        {
            bool isFirst = false;
            QString tmpStr;
            for(int j=0;j<itemInfo.length();j++)
            {
                if((stackInfo.at(i).stackCode == itemInfo.at(j).stack)
                        && (itemInfo.at(j).repFacCode != ""))
                {
                    if(!isFirst)
                    {
                        tmpStr.append(itemInfo.at(j).stack);
                        tmpStr.append("|");

                        tmpStr.append(itemInfo.at(j).repFacCode);
                        tmpStr.append("|");
                        isFirst = true;
                    }

                    tmpStr.append(QString("%1%2%3")
                                      .arg(itemInfo.at(j).facCode)
                                      .arg(itemInfo.at(j).facNumber)
                                      .arg(itemInfo.at(j).itemCode));
                    tmpStr.append(":");
                }
            }

            tmpRelationList.append(tmpStr.left(tmpStr.length()-1));
            isFirst = false;
        }
    }

    tmpRelationList.removeDuplicates();
    tmpRelationList.removeOne("");

    qDebug() << Q_FUNC_INFO << __LINE__ << tmpRelationList;


    QJsonArray itemArrary;
    for(int i=0;i<itemInfo.length();i++)
    {
        QString itemCode = QString("%1%2%3").arg(itemInfo.at(i).facCode).arg(itemInfo.at(i).facNumber).arg(itemInfo.at(i).itemCode);
        QJsonObject itemObj;
        int slaveType = dwtype::E_SLAVE_TYPE_CT8AI2;

        QString channel;
        if (itemInfo.at(i).commType == dwtype::E_COMM_TYPE_ANALOG)
        {
            channel = QString("AI-%1").arg(itemInfo.at(i).channel);
        }
        else
        {
            if (itemInfo.at(i).commType == dwtype::E_COMM_MODBUS && itemInfo.at(i).modbusAddr != "")
            {
                if (slaveTypeInfo.contains(itemInfo.at(i).modbusAddr))
                    slaveType = slaveTypeInfo[itemInfo.at(i).modbusAddr].toInt();
            }

            int tmpCh = itemInfo.at(i).channel.toInt();
            if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI2)
            {
                if (tmpCh >= 0 && tmpCh <= 7)
                    channel = QString("CT-%1").arg(itemInfo.at(i).channel);
                else if (tmpCh == 8)
                    channel = QString("RTD(mA)-%1").arg(itemInfo.at(i).channel);
                else if (tmpCh == 9)
                    channel = QString("CT(mA)-%1").arg(itemInfo.at(i).channel);
            }
            else if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI8)
            {
                if (tmpCh >= 1 && tmpCh <= 8)
                    channel = QString("CT-%1").arg(itemInfo.at(i).channel);
                else if (tmpCh >= 9 && tmpCh <= 16)
                    channel = QString("AI-%1").arg(tmpCh - 8);
            }
            else if (slaveType == dwtype::E_SLAVE_TYPE_CT12AI4)
            {
                if (tmpCh >= 1 && tmpCh <= 12)
                    channel = QString("CT-%1").arg(itemInfo.at(i).channel);
                else if (tmpCh >= 13 && tmpCh <= 16)
                    channel = QString("AI-%1").arg(tmpCh - 12);
            }
            else if (slaveType == dwtype::E_SLAVE_TYPE_AI16)
            {
                channel = QString("AI-%1").arg(tmpCh + 1);
            }
        }

        // itemObj["CHANNLE"] = itemInfo.at(i).channel;
        // itemObj["INPUT CHANNEL"] = itemInfo.at(i).channel;
        itemObj["CHANNLE"] = channel;
        itemObj["FACILITY CODE"] = itemCode;
        itemObj["INPUT CHANNEL"] = channel;
        itemObj["MEASURE TYPE"] = (itemInfo.at(i).commType == 0)?"ANALOG":"MODBUS";
        itemObj["MODBUS ADDR"] = itemInfo.at(i).modbusAddr;
        itemObj["MODBUS SEND ADDR"] = (itemInfo.at(i).modbusSendAddr == -1)?"":QString::number(itemInfo.at(i).modbusSendAddr);
        itemObj["STACK CODE"] = itemInfo.at(i).stack;
        itemObj["MAX"] = QString::number(itemInfo.at(i).outMax);
        itemObj["FAC NUMBER"] = itemInfo.at(i).facNumber2;
        itemObj["FAC DESC"] = QString::fromLocal8Bit(itemInfo.at(i).facDesc.toUtf8());

        for(int j=0;j<tmpRelationList.length();j++)
        {
            QStringList tmpRepList = tmpRelationList.at(j).split("|");
            QString stack = tmpRepList.at(0);
            QString repCode = tmpRepList.at(1);
            QString facCode = tmpRepList.at(2);

//            qDebug() << Q_FUNC_INFO << __LINE__ << itemInfo.at(i).stack << stack << repCode << itemCode.left(5);
            if((itemInfo.at(i).stack == stack) && (repCode == itemCode.left(5)))
            {
                itemObj["RELATIONSHIP CODE"] = facCode;
            }
        }

        itemArrary.append(itemObj);
    }

    Obj["ITEMS"] = itemArrary;

    QJsonObject slaveTypeObj;
    foreach(auto slaveId, slaveTypeInfo.keys())
    {
        QString key = QString("ID %1").arg(slaveId);
        QString value = slaveTypeInfo[slaveId];
        
        slaveTypeObj[key] = value;
    }
    
    Obj["SLAVE TYPE"] = slaveTypeObj;

    CONFIG->setJsonObject(Obj, fileName);

}

void AutoSettingModel::deleteOldSettingFile()
{
    QString settingFileRoot = "/app/bin";
    QDir dir(settingFileRoot);
    QStringList folders = dir.entryList(QDir::Files | QDir::NoDotAndDotDot | QDir::CaseSensitive);

    foreach (const QString& folderName, folders)
    {
        if(folderName.contains(".dxg"))
            system(QString("rm /app/bin/%1").arg(folderName).toUtf8());
    }
}

void AutoSettingModel::backupSettingFile()
{
    QString settingFileRoot = "/app/bin";
    QDir dir(settingFileRoot);
    QStringList folders = dir.entryList(QDir::Files | QDir::NoDotAndDotDot | QDir::CaseSensitive);
    QString originName = "";
    QString backupName = "";

    foreach (const QString& folderName, folders)
    {
        if(folderName.contains("_old"))
        {
            system(QString("rm /app/bin/%1").arg(folderName).toUtf8());
            continue;
        }

        if(folderName.contains(".dxg"))
            originName = folderName;
    }
    
    if(!originName.isEmpty())
    {
        backupName = QString("%1_old.dxg").arg(originName.split(".")[0]);
        system(QString("mv /app/bin/%1 /app/bin/%2").arg(originName).arg(backupName).toUtf8());
    }
}

QString AutoSettingModel::restoreSettingFile()
{
    QString restoreFile = "";
    
    QString settingFileRoot = "/app/bin";
    QDir dir(settingFileRoot);
    QStringList folders = dir.entryList(QDir::Files | QDir::NoDotAndDotDot | QDir::CaseSensitive);
    QString originName = "";
    QString backupName = "";

    foreach (const QString& folderName, folders)
    {
        if(folderName.contains("_old"))
        {
            backupName = folderName;
            continue;
        }

        if(folderName.contains(".dxg"))
            system(QString("rm /app/bin/%1").arg(folderName).toUtf8());
    }

    if(!backupName.isEmpty())
    {
        originName = QString("%1.dxg").arg(backupName.split("_old")[0]);
        system(QString("mv /app/bin/%1 /app/bin/%2").arg(backupName).arg(originName).toUtf8());
        system("sync");

        restoreFile = (QString("/app/bin/%1").arg(originName));
    }

    return restoreFile;
}
