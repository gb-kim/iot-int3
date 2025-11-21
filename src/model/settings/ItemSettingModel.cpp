#include "ItemSettingModel.h"
#include "ClientObject.h"

ItemSettingModel::ItemSettingModel(QObject *parent) : QObject(parent)
{
    m_dbMngr = new DBMngr();
    m_nCurItemIdx = 0;
    m_listItems.clear();
    m_sStackList.clear();
    m_sModbusAddrList.clear();
    m_bSyncCreate5Sec = false;
    m_nCurSlaveType = 0;
    m_mapSlaveType = CONFIG->getSlaveTypeInfo();

    m_listItems = CONFIG->getItemInfo();
    makeAltItems();
    createIOTCode();

    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
    foreach(auto stack, stackInfo)
    {
        if(stack.stackCode != "")
            m_sStackList.append(stack.stackCode);
    }

    qmlRegisterUncreatableType<ItemSettingModel>("ItemSettingModel", 1, 0, "ItemSettingModel", "Do not create instance");
}

ItemSettingModel::~ItemSettingModel()
{
    delete m_dbMngr;
}

ItemSettingModel* ItemSettingModel::getInstance()
{
    static ItemSettingModel  obj;
    return &obj;
}

void ItemSettingModel::loadItems()
{
    m_listItems = CONFIG->getItemInfo();
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
    m_sStackList.clear();
    foreach(auto stack, stackInfo)
    {
        if(stack.stackCode != "")
            m_sStackList.append(stack.stackCode);
    }

    m_sModbusAddrList.clear();
    QStringList addrList = CONFIG->getModbusAddress();
    foreach(auto a, addrList)
    {
        QStringList ss = a.split("|");
        foreach(auto aa, ss)
        {
            m_sModbusAddrList.append(aa);
        }
    }
    m_sModbusAddrList.removeDuplicates();
    m_sModbusAddrList.removeOne("0");
    m_sModbusAddrList.removeOne("");

    if(m_listItems.length() == 0)
    {
        if(m_sStackList.length() > 0)
            m_curItemInfo.stack = m_sStackList.at(0);
        else
            m_curItemInfo.stack = "";
        m_curItemInfo.facType = -1;
        m_curItemInfo.facCode = "";
        m_curItemInfo.facNumber = "";
        m_curItemInfo.facNumber2 = "";
        m_curItemInfo.itemCode = "A";
        m_curItemInfo.itemDesc = "전류(대표)";
        m_curItemInfo.rep = false;
        m_curItemInfo.repFacCode.clear();
        m_curItemInfo.min = 4.0;
        m_curItemInfo.max = 20.0;
        m_curItemInfo.stdMin = 1;
        m_curItemInfo.outMin = 0;
        m_curItemInfo.outMax = 100;
        m_curItemInfo.outUse = true;
        m_curItemInfo.commType = dwtype::E_COMM_TYPE_ANALOG;

        if(m_sModbusAddrList.length() > 0)
            m_curItemInfo.modbusAddr = m_sModbusAddrList.at(0);
        else
            m_curItemInfo.modbusAddr = "";

        m_curItemInfo.channel = "-1";
        m_curItemInfo.maintenance = 0;
        m_curItemInfo.use = 1;
        m_curItemInfo.send = 1;
        m_curItemInfo.modbusSendAddr = -1;
        m_curItemInfo.drvMode = E_DRIVE_MODE_NORMAL;
        m_curItemInfo.facDesc = "";
        m_listItems.append(m_curItemInfo);
    }
    else
    {
        m_curItemInfo = m_listItems.at(0);
    }

    m_mapSlaveType = CONFIG->getSlaveTypeInfo();
    m_nCurSlaveType = 0;
    if (m_curItemInfo.commType == dwtype::E_COMM_MODBUS
        && !m_curItemInfo.modbusAddr.isEmpty())
    {
        if (m_mapSlaveType.contains(m_curItemInfo.modbusAddr))
            m_nCurSlaveType = m_mapSlaveType[m_curItemInfo.modbusAddr].toInt();
    }

    makeRelationShipCode();

    emit totalCntChanged();
    emit slaveTypeChanged();
}

void ItemSettingModel::clearItems()
{
    m_listItems.clear();
    m_listAltItems.clear();
    m_nCurItemIdx = 0;
}

void ItemSettingModel::saveItem()
{
    if (m_listItems.length() > 0)
        m_listItems.replace(m_nCurItemIdx, m_curItemInfo);
        
    m_strPrevFacDesc = "";
    makeAltItem();
    makeAltItemRep();
    
    for(int i=0;i<m_sRelationShipStack.length();i++)
    {
        for(int j=0;j<m_listItems.length();j++)
        {
            QString curItem = QString("%1%2").arg(m_listItems[j].facCode).arg(m_listItems[j].facNumber);
            QString item = m_sRelationShipRepCode.at(i).left(5);
            QString stack = m_sRelationShipStack.at(i);

            if((m_listItems.at(j).stack == stack) && (curItem == item))
            {
                if(m_listItems.at(j).itemCode == "A" || m_listItems[j].drvMode == E_DRIVE_MODE_ALTER)
                {
                    m_listItems[j].repFacCode = m_sRelationShipFacCode.at(i);
                }
            }
        }
    }

    LOG_DATA("start ItemSetting");
    CONFIG->setItemInfoToJson(m_listItems, true);  // Call makeAltItems() in function
    // CONFIG->loadItemInfoFromJson(); // Already declared "m_cItemInfoChanged = 0xFF;" in setItemInfoToJson

    // Wait for CollectThread to choose the representation of the alternation item
    setSyncCreate5Sec(false);
    while(!m_bSyncCreate5Sec) usleep(1000 * 500);

    CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2);
}

void ItemSettingModel::addItem()
{
    if (m_listItems.length() > 0)
        m_listItems.replace(m_nCurItemIdx, m_curItemInfo);

    if(m_sStackList.length() > 0)
        m_curItemInfo.stack = m_sStackList.at(0);
    else
        m_curItemInfo.stack = "";

    m_curItemInfo.facType = -1;
    m_curItemInfo.facCode = "";
    m_curItemInfo.facNumber = "";
    m_curItemInfo.facNumber2 = "";
    m_curItemInfo.itemCode = "A";
    m_curItemInfo.itemDesc = "전류(대표)";
    m_curItemInfo.rep = false;
    m_curItemInfo.repFacCode.clear();
    m_curItemInfo.min = 4.0;
    m_curItemInfo.max = 20.0;
    m_curItemInfo.stdMin = 1;
    m_curItemInfo.outMin = 0;
    m_curItemInfo.outMax = 100;
    m_curItemInfo.outUse = true;
    m_curItemInfo.commType = dwtype::E_COMM_TYPE_ANALOG;
    m_curItemInfo.modbusAddr = "";
    m_curItemInfo.channel = "-1";
    m_curItemInfo.maintenance = 0;
    m_curItemInfo.use = 1;
    m_curItemInfo.send = 1;
    m_curItemInfo.modbusSendAddr = -1;
    m_curItemInfo.drvMode = E_DRIVE_MODE_NORMAL;
    m_curItemInfo.facDesc = "";
    m_listItems.append(m_curItemInfo);

    m_nCurItemIdx = (m_listItems.length()-1);

    m_strPrevFacDesc = "";
    makeRelationShipCode();

    emit curIndexChanged();
}

void ItemSettingModel::deleteItem()
{
    if (m_listItems.length() > 1)
    {
        m_listItems.removeAt(m_nCurItemIdx);
        if (m_nCurItemIdx != 0)
            m_nCurItemIdx--;
        
        m_curItemInfo = m_listItems.at(m_nCurItemIdx);
    }
    else if (m_listItems.length() == 1)
    {
        m_listItems.removeAt(m_nCurItemIdx);

        m_curItemInfo.facType = -1;
        m_curItemInfo.facCode = "";
        m_curItemInfo.facNumber = "";
        m_curItemInfo.facNumber2 = "";
        m_curItemInfo.itemCode = "A";
        m_curItemInfo.itemDesc = "전류(대표)";
        m_curItemInfo.rep = false;
        m_curItemInfo.repFacCode.clear();
        m_curItemInfo.min = 4.0;
        m_curItemInfo.max = 20.0;
        m_curItemInfo.stdMin = 1;
        m_curItemInfo.outMin = 0;
        m_curItemInfo.outMax = 100;
        m_curItemInfo.outUse = true;
        m_curItemInfo.commType = dwtype::E_COMM_TYPE_ANALOG;
        m_curItemInfo.channel = "-1";
        m_curItemInfo.maintenance = 0;
        m_curItemInfo.use = 1;
        m_curItemInfo.send = 1;
        m_curItemInfo.modbusSendAddr = -1;
        m_curItemInfo.drvMode = E_DRIVE_MODE_NORMAL;
        m_curItemInfo.facDesc = "";

        m_nCurItemIdx = 0;
    }
    else
    {
        if(m_sStackList.length() > 0)
            m_curItemInfo.stack = m_sStackList.at(0);
        else
            m_curItemInfo.stack = "";
        m_curItemInfo.facType = -1;
        m_curItemInfo.facCode = "";
        m_curItemInfo.facNumber = "";
        m_curItemInfo.facNumber2 = "";
        m_curItemInfo.itemCode = "A";
        m_curItemInfo.itemDesc = "전류(대표)";
        m_curItemInfo.rep = false;
        m_curItemInfo.repFacCode.clear();
        m_curItemInfo.min = 4.0;
        m_curItemInfo.max = 20.0;
        m_curItemInfo.stdMin = 1;
        m_curItemInfo.outMin = 0;
        m_curItemInfo.outMax = 100;
        m_curItemInfo.outUse = true;
        m_curItemInfo.commType = dwtype::E_COMM_TYPE_ANALOG;
    
        if(m_sModbusAddrList.length() > 0)
            m_curItemInfo.modbusAddr = m_sModbusAddrList.at(0);
        else
            m_curItemInfo.modbusAddr = "";
    
        m_curItemInfo.channel = "-1";
        m_curItemInfo.maintenance = 0;
        m_curItemInfo.use = 1;
        m_curItemInfo.send = 1;
        m_curItemInfo.modbusSendAddr = -1;
        m_curItemInfo.drvMode = E_DRIVE_MODE_NORMAL;
        m_curItemInfo.facDesc = "";
    }

    m_nCurSlaveType = 0;
    if (m_curItemInfo.commType == dwtype::E_COMM_MODBUS
        && !m_curItemInfo.modbusAddr.isEmpty())
    {
        if (m_mapSlaveType.contains(m_curItemInfo.modbusAddr))
            m_nCurSlaveType = m_mapSlaveType[m_curItemInfo.modbusAddr].toInt();
    }
    
    m_strPrevFacDesc = "";
    emit curIndexChanged();
    emit slaveTypeChanged();
}

void ItemSettingModel::deleteItemByStack(QList<QString> stackList)
{
    int index = 0;

    if(stackList.length() > 0)
    {
        foreach (auto item, m_listItems)
        {
            foreach(auto stk, stackList)
            {
                if(item.stack == stk)
                {
                    m_listItems.removeAt(index);
                    index--;
                }
            }
    
            index++;
        }
    
        CONFIG->setItemInfoToJson(m_listItems, true);
    }
}

void ItemSettingModel::modifyItemByStack(QList<QString> stackFromList, QList<QString> stackToList)
{
    int index = 0;

    if(stackFromList.length() > 0)
    {
        foreach (auto item, m_listItems)
        {
            int stackIndex = 0;
            foreach(QString stk, stackFromList)
            {
                if(item.stack == stk)
                {
                    m_listItems[index].stack = stackToList.at(stackIndex);
                }
    
                stackIndex++;
            }
    
            index++;
        }
    
        CONFIG->setItemInfoToJson(m_listItems, true);
    }
}


void ItemSettingModel::modifyItemBySlaveType(QMap<QString, QString> slaveTypeMap)
{
    if(slaveTypeMap.size() > 0)
    {
        foreach (auto slaveId, slaveTypeMap.keys())
        {
            QString slaveType = slaveTypeMap[slaveId];

            int index = 0;
            foreach (auto item, m_listItems)
            {
                if(item.rep && (item.modbusAddr == slaveId))
                {
                    m_listItems[index].min = 4.0;
                    m_listItems[index].max = 20.0;

                    if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI2 || slaveType == dwtype::E_SLAVE_TYPE_CT8AI8)
                    {
                        if(item.channel.toInt() < 8)
                        {
                            m_listItems[index].min = 0;
                            m_listItems[index].max = 100.0;
                        }
                    }
                    else if (slaveType == dwtype::E_SLAVE_TYPE_CT12AI4)
                    {
                        if(item.channel.toInt() < 12)
                        {
                            m_listItems[index].min = 0;
                            m_listItems[index].max = 100.0;
                        }
                    }
                }
        
                index++;
            }
        }
    
        CONFIG->setItemInfoToJson(m_listItems, true);
    }
}

// void ItemSettingModel::deleteItemByModbus(QList<QString> modbusAddr)
// {
//     int index = 0;
//     foreach (auto item, m_listItems)
//     {
//         if(item.modbusAddr == modbusAddr)
//             m_listItems.removeAt(index);

//         index++;
//     }

//     makeAltItems();

//     // Wait for CollectThread to choose the representation of the alternation item
//     setSyncCreate5Sec(false);
//     while(!m_bSyncCreate5Sec) usleep(1000 * 500);

//     CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2);
// }

bool ItemSettingModel::checkDupItem()
{
    bool ret = false;
    int index = 0;

    if (m_curItemInfo.facCode == "" || m_curItemInfo.facNumber == "")
        return ret;

    foreach(auto item, m_listItems)
    {
        if(item.facCode == m_curItemInfo.facCode &&
            item.facNumber == m_curItemInfo.facNumber &&
            item.itemCode == m_curItemInfo.itemCode &&
            item.stack == m_curItemInfo.stack &&
            index != m_nCurItemIdx)
        {
            ret = true;
            break;
        }

        index++;
    }

    return ret;
}

void ItemSettingModel::goToPrevItem()
{
    m_listItems.replace(m_nCurItemIdx, m_curItemInfo);
    m_nCurItemIdx--;
    m_curItemInfo = m_listItems.at(m_nCurItemIdx);
    m_nCurSlaveType = m_mapSlaveType[m_curItemInfo.modbusAddr].toInt();
    makeRelationShipCode();
    emit curIndexChanged();
    emit slaveTypeChanged();
}

void ItemSettingModel::goToNextItem()
{
    m_listItems.replace(m_nCurItemIdx, m_curItemInfo);
    m_nCurItemIdx++;
    m_curItemInfo = m_listItems.at(m_nCurItemIdx);
    m_nCurSlaveType = m_mapSlaveType[m_curItemInfo.modbusAddr].toInt();
    makeRelationShipCode();
    emit curIndexChanged();
    emit slaveTypeChanged();
}

void ItemSettingModel::makeRelationShipCode()
{
    m_sRelationShipStack.clear();
    m_sRelationShipRepCode.clear();
    m_sRelationShipFacCode.clear();

    foreach(auto item, m_listItems)
    {
        QString altRepCode = "";

        if(item.drvMode == E_DRIVE_MODE_ALTER)
        {
            QString facCode = QString("%1%2").arg(item.facCode).arg(item.facNumber);
            altRepCode = m_mapAltItemRepCode[facCode];
        }

        if((item.facType == 0) && (item.itemCode == "A" || item.itemCode == altRepCode))
        {
            m_sRelationShipStack.append(item.stack);
            m_sRelationShipRepCode.append(QString("%1%2").arg(item.facCode).arg(item.facNumber));
            m_sRelationShipFacCode.append(item.repFacCode);
        }
    }

}

void ItemSettingModel::makeAltItem()
{
    m_mapAltItem.clear();
    m_mapAltItemRepCode.clear();

    foreach(auto item, m_listItems)
        addAltItem(item);
}

void ItemSettingModel::makeAltItemRep()
{
    m_listAltItems.clear();
    m_listAltItems = m_listItems;

    QMap<QString, QMap<QString, st_item_info>>::iterator itemMapIter = m_mapAltItem.begin();
    while (itemMapIter != m_mapAltItem.end())
    {
        QString facCode = itemMapIter.key();
        QMap<QString, st_item_info> altItems = itemMapIter.value();
        QString altRepCode = altItems.firstKey();
        st_item_info tmpItem = altItems[altRepCode];

        tmpItem.itemCode = "A";
        tmpItem.itemDesc = "전류(대표)";
        if(tmpItem.facType == 0)
            tmpItem.rep = true;

        m_listAltItems.append(tmpItem);

        itemMapIter++;
    }

    CONFIG->setItemInfoAlt(m_listAltItems);
}

void ItemSettingModel::appendItemCode(QString desc, QString code)
{

    bool isExistCode = false;
    foreach(auto c, m_sItemCodeList)
    {
        if(c == code)
        {
            isExistCode = true;
            break;
        }
    }

    if(!isExistCode)
    {
        QStringList qryList;
        qryList.append(QString("INSERT INTO IOT_CODE (_type, _key, _value)"
                               " VALUES (%1, '%2', '%3')"
                               " ON DUPLICATE KEY"
                               " UPDATE _type=%1, _value='%3'")
                       .arg(E_CATEGORY_ITEM_USER_ADD).arg(code).arg(desc));

        m_dbMngr->executeQuery(qryList);

        m_sItemDescList.append(desc);
        m_sItemCodeList.append(code);

        emit itemDescListChanged();
    }
}

void ItemSettingModel::removeItemCode(int idx)
{
    QString code = m_sItemCodeList.at(idx);

    QStringList qryList;
    qryList.append(QString("DELETE FROM IOT_CODE WHERE _type=%1 AND _key='%2'")
                   .arg(E_CATEGORY_ITEM_USER_ADD).arg(code));
    m_dbMngr->executeQuery(qryList);

    m_sItemDescList.removeAt(idx);
    m_sItemCodeList.removeAt(idx);
    emit itemDescListChanged();
}

void ItemSettingModel::addAltItem(st_item_info item)
{
    if(item.drvMode == E_DRIVE_MODE_ALTER)
    {
        QString facCode = QString("%1%2").arg(item.facCode).arg(item.facNumber);
        QString itemCode = item.itemCode;

        if(m_mapAltItemRepCode.contains(facCode))
        {
            QString altRepCode = m_mapAltItemRepCode[facCode];

            if(itemCode < altRepCode)
                m_mapAltItemRepCode[facCode] = itemCode;
        }
        else
        {
            m_mapAltItemRepCode[facCode] = itemCode;  // Default init
        }

        m_mapAltItem[facCode][itemCode] = item;
    }
}

void ItemSettingModel::deleteAltItem(st_item_info item)
{
    QString facCode = QString("%1%2").arg(item.facCode).arg(item.facNumber);

    if(m_mapAltItem.contains(facCode))
    {
        QString itemCode = item.itemCode;

        if(m_mapAltItem[facCode].contains(itemCode))
            m_mapAltItem[facCode].remove(itemCode);
    }
}

bool ItemSettingModel::checkDrvMode()
{
    bool ret = false;

    if(m_curItemInfo.drvMode == E_DRIVE_MODE_NORMAL)
    {
        QString facCode = QString("%1%2").arg(m_curItemInfo.facCode).arg(m_curItemInfo.facNumber);

        if(m_mapAltItem.contains(facCode))
            ret = true;
    }
    else if(m_curItemInfo.drvMode == E_DRIVE_MODE_ALTER)
    {
        int index = 0;
        foreach(auto item, m_listItems)
        {
            if(item.itemCode == "A")
            {
                if (index == m_nCurItemIdx)
                    continue;

                if(item.facCode == m_curItemInfo.facCode && item.facNumber == m_curItemInfo.facNumber)
                    ret = true;
            }

            index++;
        }
    }

    return ret;
}

int ItemSettingModel::getTotalCnt()
{
    return m_listItems.length();
}

int ItemSettingModel::getCurIndex()
{
    return m_nCurItemIdx;
}

int ItemSettingModel::getStackIdx()
{
    return m_sStackList.indexOf(m_curItemInfo.stack);
}

QString ItemSettingModel::getStackCode()
{
    return m_listItems.at(m_nCurItemIdx).stack;
}

int ItemSettingModel::getFacType()
{
    return m_curItemInfo.facType;
}

QString ItemSettingModel::getFacCode()
{
    return m_curItemInfo.facCode;
}

QString ItemSettingModel::getFacNumber()
{
    return m_curItemInfo.facNumber;
}

QString ItemSettingModel::getFacNumber2()
{
    QString ret = "";

    int index = m_curItemInfo.facNumber2.indexOf("-");
    if (index != -1)
        ret = m_curItemInfo.facNumber2.mid(index + 1);

    return ret;
}

QString ItemSettingModel::getItemCode()
{
    return m_curItemInfo.itemCode;
}

QString ItemSettingModel::getRepFacCode()
{
    return m_curItemInfo.repFacCode;
}

QString ItemSettingModel::getMin()
{
    return QString::number(m_curItemInfo.min);
}

QString ItemSettingModel::getMax()
{
    return QString::number(m_curItemInfo.max);
}

QString ItemSettingModel::getStdMin()
{
    return QString::number(m_curItemInfo.stdMin);
}

QString ItemSettingModel::getOutMin()
{
    return QString::number(m_curItemInfo.outMin);
}

QString ItemSettingModel::getOutMax()
{
    return QString::number(m_curItemInfo.outMax);
}

bool ItemSettingModel::getOutUse()
{
    return m_curItemInfo.outUse;
}

int ItemSettingModel::getCommType()
{
    return m_curItemInfo.commType;
}

QString ItemSettingModel::getChannel()
{
    return m_curItemInfo.channel;
}

int ItemSettingModel::getModbusAddrIdx()
{
    int ret = -1;

    if(m_sModbusAddrList.length() > 0)
    {
        if (m_sModbusAddrList.contains(m_curItemInfo.modbusAddr))
        {
            QStringList tmpStrList = m_sModbusAddrList;

            std::sort(tmpStrList.begin(), tmpStrList.end(), [](const QString &a, const QString &b) {
                return a.toInt() < b.toInt();
            });

            ret = tmpStrList.indexOf(m_curItemInfo.modbusAddr);
        }
    }

    return ret;
}

QString ItemSettingModel::getModbusAddr()
{
    return m_curItemInfo.modbusAddr;
}

int ItemSettingModel::getStatus()
{
    return m_curItemInfo.maintenance;
}

int ItemSettingModel::getUse()
{
    return m_curItemInfo.use;
}

int ItemSettingModel::getSend()
{
    return m_curItemInfo.send;
}

int ItemSettingModel::getModbusSendAddr()
{
    return m_curItemInfo.modbusSendAddr;
}

int ItemSettingModel::getDrvMode()
{
    return m_curItemInfo.drvMode;
}

QStringList ItemSettingModel::getRelationShipStack()
{
    return m_sRelationShipStack;
}

QStringList ItemSettingModel::getRelationShipRepCode()
{
    return m_sRelationShipRepCode;
}

QStringList ItemSettingModel::getRelationShipFacCode()
{
    return m_sRelationShipFacCode;
}

QMap<QString, QMap<QString, st_item_info>> ItemSettingModel::getAltItemMap()
{
    return m_mapAltItem;
}

void ItemSettingModel::setSyncCreate5Sec(bool flag)
{
    m_mutex.lock();
    m_bSyncCreate5Sec = flag;
    m_mutex.unlock();
}

void ItemSettingModel::makeAltItems(QList<st_item_info> itemList)
{
    if(!itemList.isEmpty())
        m_listItems = itemList;
    
    makeAltItem();
    makeAltItemRep();
}

QStringList ItemSettingModel::getDischargeCodeList()
{
    return m_sDischargeCodeList;
}

QStringList ItemSettingModel::getDischargeDescList()
{
    return m_sDischargeDescList;
}

QStringList ItemSettingModel::getPreventionCodeList()
{
    return m_sPreventionCodeList;
}

QStringList ItemSettingModel::getPreventionDescList()
{
    return m_sPreventionDescList;
}

QStringList ItemSettingModel::getVentilationCodeList()
{
    return m_sVentilationCodeList;
}

QStringList ItemSettingModel::getVentilationDescList()
{
    return m_sVentilationDescList;
}

QStringList ItemSettingModel::getItemCodeList()
{
    return m_sItemCodeList;
}

QStringList ItemSettingModel::getItemDescList()
{
    return m_sItemDescList;
}

void ItemSettingModel::resetIndex()
{
    m_nCurItemIdx = 0;
    
    if(m_listItems.length() == 0)
    {
        if(m_sStackList.length() > 0)
            m_curItemInfo.stack = m_sStackList.at(0);
        else
            m_curItemInfo.stack = "";
        m_curItemInfo.facType = -1;
        m_curItemInfo.facCode = "";
        m_curItemInfo.facNumber = "";
        m_curItemInfo.facNumber2 = "";
        m_curItemInfo.itemCode = "A";
        m_curItemInfo.itemDesc = "전류(대표)";
        m_curItemInfo.rep = false;
        m_curItemInfo.repFacCode.clear();
        m_curItemInfo.min = 4.0;
        m_curItemInfo.max = 20.0;
        m_curItemInfo.stdMin = 1;
        m_curItemInfo.outMin = 0;
        m_curItemInfo.outMax = 100;
        m_curItemInfo.outUse = true;
        m_curItemInfo.commType = dwtype::E_COMM_TYPE_ANALOG;

        if(m_sModbusAddrList.length() > 0)
            m_curItemInfo.modbusAddr = m_sModbusAddrList.at(0);
        else
            m_curItemInfo.modbusAddr = "";

        m_curItemInfo.channel = "-1";
        m_curItemInfo.maintenance = 0;
        m_curItemInfo.use = 1;
        m_curItemInfo.send = 1;
        m_curItemInfo.modbusSendAddr = -1;
        m_curItemInfo.drvMode = E_DRIVE_MODE_NORMAL;
        m_curItemInfo.facDesc = "";
    }
    else
    {
        m_curItemInfo = m_listItems.at(0);
    }

    m_strPrevFacDesc = "";
}

QStringList ItemSettingModel::getCurItemCodeList(int drvMode)
{
    m_sCurItemCodeList.clear();
    QList<QString> altItemCode;
    altItemCode << "b" << "c" << "e" << "f";

    switch (drvMode)
    {
    case E_DRIVE_MODE_NORMAL:
        foreach(auto item, m_sItemCodeList)
        {
            if(!(altItemCode.contains(item)))
                m_sCurItemCodeList.append(item);
        }
        break;
    case E_DRIVE_MODE_ALTER:
        foreach(auto item, m_sItemCodeList)
        {
            if(!(item == "A"))
                m_sCurItemCodeList.append(item);
        }
        break;
    }

    return m_sCurItemCodeList;
}

QStringList ItemSettingModel::getCurItemDescList(int drvMode)
{
    m_sCurItemDescList.clear();

    switch (drvMode)
    {
    case E_DRIVE_MODE_NORMAL:
        foreach(auto item, m_sItemDescList)
        {
            if(!(item.contains("교대")))
                m_sCurItemDescList.append(item);
        }
        break;
    case E_DRIVE_MODE_ALTER:
        foreach(auto item, m_sItemDescList)
        {
            if(!(item.contains("대표")))
                m_sCurItemDescList.append(item);
        }
        break;
    }

    return m_sCurItemDescList;
}

QStringList ItemSettingModel::getStackList()
{
    return m_sStackList;
}

QStringList ItemSettingModel::getModbusAddrList()
{
    QStringList tmpStrList = m_sModbusAddrList;

    std::sort(tmpStrList.begin(), tmpStrList.end(), [](const QString &a, const QString &b) {
        return a.toInt() < b.toInt();
    });

    return tmpStrList;
}

int ItemSettingModel::getSlaveType()
{
    return m_nCurSlaveType;
}

void ItemSettingModel::setStackIdx(int val)
{
    if (m_curItemInfo.rep && m_curItemInfo.stack != m_sStackList.at(val))
        m_curItemInfo.repFacCode = "";

    m_curItemInfo.stack = m_sStackList.at(val);
}

void ItemSettingModel::setFacType(int val)
{
    if((val == 0) && (m_curItemInfo.itemCode == "A"))
        m_curItemInfo.rep = true;
    else
        m_curItemInfo.rep = false;
        
    m_curItemInfo.facType = val;
    emit facTypeChanged();
}

void ItemSettingModel::setFacCode(QString val)
{
    if (m_curItemInfo.facDesc.isEmpty() || !m_strPrevFacDesc.isEmpty())
    {
        int descIndex = -1;

        switch (m_curItemInfo.facType)
        {
        case 0:
            descIndex = m_sDischargeCodeList.indexOf(val);

            if (descIndex != -1)
            {
                m_strPrevFacDesc = m_sDischargeDescList.at(descIndex);
                m_curItemInfo.facDesc = m_strPrevFacDesc;
            }
            break;
        case 1:
            descIndex = m_sPreventionCodeList.indexOf(val);

            if (descIndex != -1)
            {
                m_strPrevFacDesc = m_sPreventionDescList.at(descIndex);
                m_curItemInfo.facDesc = m_strPrevFacDesc;
            }
            break;
        case 2:
            descIndex = m_sVentilationCodeList.indexOf(val);

            if (descIndex != -1)
            {
                m_strPrevFacDesc = m_sVentilationDescList.at(descIndex);
                m_curItemInfo.facDesc = m_strPrevFacDesc;
            }
            break;
        }
    }

    m_curItemInfo.facCode = val;
    emit facCodeChanged();
}

void ItemSettingModel::setFacNumber(QString val)
{
    m_curItemInfo.facNumber = val;
    if(m_curItemInfo.facNumber.length() != 2 && m_curItemInfo.facNumber != "")
        m_curItemInfo.facNumber.push_front("0");

    emit facNumberChanged();
}

void ItemSettingModel::setFacNumber2(QString val)
{
    m_curItemInfo.facNumber2.clear();
    switch (m_curItemInfo.facType)
    {
    case 0:
        m_curItemInfo.facNumber2.push_back("E-");
        break;
    case 1:
        m_curItemInfo.facNumber2.push_back("P-");
        break;
    case 2:
        m_curItemInfo.facNumber2.push_back("F-");
        break;
    }

    m_curItemInfo.facNumber2.push_back(val);

    emit facNumber2Changed();
}

void ItemSettingModel::setItemCode(QString val)
{
    QStringList sep = val.split(" ");
    m_curItemInfo.itemCode = sep.at(1).mid(1,1);
    m_curItemInfo.itemDesc = sep.at(0);

    if((m_curItemInfo.itemCode == "A") && (m_curItemInfo.facType == 0))
        m_curItemInfo.rep = true;
    else
        m_curItemInfo.rep = false;

    // Not used
    if(val == "A" || val == "a")  // || val == "b" || val == "c" || val == "e" || val == "f" 
    {
        m_curItemInfo.stdMin = 1;
        m_curItemInfo.outMin = 0;
        m_curItemInfo.outMax = 100;
    }
    else if(val == "D" || val == "d")
    {
        m_curItemInfo.stdMin = 1;
        m_curItemInfo.outMin = 0;
        m_curItemInfo.outMax = 500;
    }
    else if(val == "T" || val == "t")
    {
        m_curItemInfo.stdMin = 1;
        m_curItemInfo.outMin = -40;
        m_curItemInfo.outMax = 100;
    }
    else if(val == "H" || val == "h")
    {
        m_curItemInfo.stdMin = 5.8;
        m_curItemInfo.outMin = 0;
        m_curItemInfo.outMax = 14;
    }

    emit itemCodeChanged();
}

void ItemSettingModel::setRepFacCode(QString val)
{
    m_curItemInfo.repFacCode = val;
    emit repFacCodeChanged();
}

void ItemSettingModel::setMin(QString val)
{
    m_curItemInfo.min = val.toDouble();
    emit minChanged();
}

void ItemSettingModel::setMax(QString val)
{
    m_curItemInfo.max = val.toDouble();
    emit maxChanged();
}

void ItemSettingModel::setStdMin(QString val)
{
    m_curItemInfo.stdMin = val.toDouble();
    emit stdMinChanged();
}

void ItemSettingModel::setOutMin(QString val)
{
    m_curItemInfo.outMin = val.toDouble();
    emit outMinChanged();
}

void ItemSettingModel::setOutMax(QString val)
{
    m_curItemInfo.outMax = val.toDouble();
    emit outMaxChanged();
}

void ItemSettingModel::setOutUse(bool val)
{
    m_curItemInfo.outUse = val;
    emit outUseChanged();
}

void ItemSettingModel::setCommType(int val)
{
    m_curItemInfo.commType = val;
    if(val == dwtype::E_COMM_TYPE_ANALOG)
    {
        m_curItemInfo.min = 4.0;
        m_curItemInfo.max = 20.0;
    }
    else if(val == dwtype::E_COMM_MODBUS)
    {
        m_curItemInfo.min = 0.0;
        m_curItemInfo.max = 100.0;
    }
    emit commTypeChanged();
}

void ItemSettingModel::setModbusAddrIdx(int val)
{
    if (val == -1)
    {
        m_curItemInfo.modbusAddr = "";
    }
    else if(m_sModbusAddrList.length() > 0)
    {
        QStringList tmpStrList = m_sModbusAddrList;

        std::sort(tmpStrList.begin(), tmpStrList.end(), [](const QString &a, const QString &b) {
            return a.toInt() < b.toInt();
        });

        m_curItemInfo.modbusAddr = tmpStrList.at(val);

        m_nCurSlaveType = 0;
        if (m_curItemInfo.commType == dwtype::E_COMM_MODBUS
            && !m_curItemInfo.modbusAddr.isEmpty())
        {
            if (m_mapSlaveType.contains(m_curItemInfo.modbusAddr))
                m_nCurSlaveType = m_mapSlaveType[m_curItemInfo.modbusAddr].toInt();
        }
        
        emit slaveTypeChanged();
    }
}

void ItemSettingModel::setChannel(QString val)
{
    m_curItemInfo.channel = val;

    m_curItemInfo.min = 4.0;
    m_curItemInfo.max = 20.0;

    if(m_curItemInfo.commType == dwtype::E_COMM_MODBUS)
    {
        if (m_nCurSlaveType == dwtype::E_SLAVE_TYPE_CT8AI2 || m_nCurSlaveType == dwtype::E_SLAVE_TYPE_CT8AI8)
        {
            if(m_curItemInfo.channel.toInt() < 8)
            {
                m_curItemInfo.min = 0;
                m_curItemInfo.max = 100.0;
            }
        }
        else if (m_nCurSlaveType == dwtype::E_SLAVE_TYPE_CT12AI4)
        {
            if(m_curItemInfo.channel.toInt() < 12)
            {
                m_curItemInfo.min = 0;
                m_curItemInfo.max = 100.0;
            }
        }
    }

    emit channelChanged();
}

void ItemSettingModel::setStatus(int val)
{
    m_curItemInfo.maintenance = val;
    for(int i=0;i<m_listItems.length();i++)
    {
        // 보수중은 시별이 아닌 항목별로 적용되어야 된다고 함.
        // IOT 인증 시험 중 : 2023/07/20 - 환경공단 유재진 차장 - 아래 내용에 대해 본인은 모른다고 이야기함.
        // 프로토콜 문서 3.3.2
        // ※ “점검중”은 게이트웨이에서 시설별로 설정 – 방지시설에 방지시설 전류・온도를 수집인 상황에서 게이트웨이에서 점검중을 설정할 경우 방지시설 전류・온도에 “점검중” 신호를 공동으로 설정)
        if((m_curItemInfo.facCode == m_listItems.at(i).facCode)
                && (m_curItemInfo.facNumber == m_listItems.at(i).facNumber)
                && (m_curItemInfo.itemCode == m_listItems.at(i).itemCode))
            m_listItems[i].maintenance = val;
    }
    emit statusChanged();
}

void ItemSettingModel::setUse(int val)
{
    m_curItemInfo.use = val;
    emit useChanged();
}

void ItemSettingModel::setSend(int val)
{
    m_curItemInfo.send = val;
    emit sendChanged();
}

void ItemSettingModel::setModbusSendAddr(int val)
{
    m_curItemInfo.modbusSendAddr = val;
    emit modbusSendAddrChanged();
}

void ItemSettingModel::setDrvMode(int val)
{
    m_curItemInfo.drvMode = val;
    emit drvModeChanged();
}

void ItemSettingModel::setRelationShipStack(QStringList data)
{
    m_sRelationShipStack = data;
    emit relationShipStackChanged();
}

void ItemSettingModel::setRelationShipRepCode(QStringList data)
{
    m_sRelationShipRepCode = data;
    emit relationShipRepCodeChanged();
}

void ItemSettingModel::setRelationShipFacCode(QStringList data)
{
    m_sRelationShipFacCode = data;
    emit relationShipFacCodeChanged();
}

void ItemSettingModel::setSlaveType(int type)
{
    m_nCurSlaveType = type;
    emit slaveTypeChanged();
}

void ItemSettingModel::createIOTCode()
{
    m_sDischargeCodeList.clear();
    m_sDischargeDescList.clear();
    m_sPreventionCodeList.clear();
    m_sPreventionDescList.clear();
    m_sVentilationCodeList.clear();
    m_sVentilationDescList.clear();
    m_sItemCodeList.clear();
    m_sItemDescList.clear();

    QString qry = "SELECT * FROM IOT_CODE ORDER BY _type ASC";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString type = row[0];

            switch (type.toInt()) {
            case E_CATEGORY_DISCHARGE:
                m_sDischargeCodeList.append(row[1]);
                m_sDischargeDescList.append(row[2]);
                break;

            case E_CATEGORY_PREVENTION:
                m_sPreventionCodeList.append(row[1]);
                m_sPreventionDescList.append(row[2]);
                break;

            case E_CATEGORY_VENTILATION:
                m_sVentilationCodeList.append(row[1]);
                m_sVentilationDescList.append(row[2]);
                break;

            case E_CATEGORY_ITEM:
                m_sItemCodeList.append(row[1]);
                m_sItemDescList.append(row[2]);
                break;

            case E_CATEGORY_ITEM_USER_ADD:
                m_sItemCodeList.append(row[1]);
                m_sItemDescList.append(row[2]);
                break;

            default:
                break;
            }
        }
    }
}
