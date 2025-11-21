#include "StackSettingModel.h"
#include "ClientObject.h"
#include "ItemSettingModel.h"

StackSettingModel::StackSettingModel(QObject *parent) : QObject(parent)
{
    m_stackInfo.clear();
    m_stackInfo = ConfigMngr::getInstance()->getStackInfo();
    m_nCurIndex = E_STACK_1;
    if(m_stackInfo.length() > 0)
        m_curStackInfo = m_stackInfo.at(m_nCurIndex);

    m_nStackCount = 0;
    m_nCurMode = ConfigMngr::getInstance()->getSystemInfo().gwModel;
    m_mapDeleteStack.clear();
    m_mapModifyStackFrom.clear();
    m_mapModifyStackTo.clear();
}

StackSettingModel* StackSettingModel::getInstance()
{
    static StackSettingModel  obj;
    return &obj;
}

void StackSettingModel::goToPrevStack()
{
    if(m_nCurIndex <= E_STACK_1)
        return;

    m_stackInfo.replace(m_nCurIndex, m_curStackInfo);
    m_nCurIndex--;
    m_curStackInfo = m_stackInfo.at(m_nCurIndex);
    emit curStackIndexChanged();
}

void StackSettingModel::goToNextStack()
{
    if(m_nCurIndex >= E_STACK_4)
        return;

    m_stackInfo.replace(m_nCurIndex, m_curStackInfo);
    m_nCurIndex++;
    m_curStackInfo = m_stackInfo.at(m_nCurIndex);
    emit curStackIndexChanged();
}

void StackSettingModel::deleteStack()
{
    if(m_curStackInfo.stackCode != "" && !m_mapDeleteStack.contains(m_curStackInfo.id))
    {
        if (m_mapModifyStackTo.contains(m_curStackInfo.id))
            m_mapDeleteStack[m_curStackInfo.id] = m_mapModifyStackFrom[m_curStackInfo.id];
        else
            m_mapDeleteStack[m_curStackInfo.id] = m_curStackInfo.stackCode;

        m_mapModifyStackFrom.remove(m_curStackInfo.id);
        m_mapModifyStackTo.remove(m_curStackInfo.id);
    }
        

    m_curStackInfo.stackCode = "";
    m_curStackInfo.tfdtTime = "9999";
    m_curStackInfo.sendType = 0;
    m_curStackInfo.disWaitTime = 10;
    m_curStackInfo.prevWaitTime = 10;
    m_stackInfo.replace(m_nCurIndex, m_curStackInfo);
    emit curStackIndexChanged();
}

void StackSettingModel::modifyStackFrom()
{
    if(m_mapDeleteStack.contains(m_curStackInfo.id) || (m_curStackInfo.stackCode != "" && !m_mapModifyStackFrom.contains(m_curStackInfo.id)))
    {
        if (m_mapDeleteStack.contains(m_curStackInfo.id))
            m_mapModifyStackFrom[m_curStackInfo.id] = m_mapDeleteStack[m_curStackInfo.id];
        else
            m_mapModifyStackFrom[m_curStackInfo.id] = m_curStackInfo.stackCode;

        m_mapDeleteStack.remove(m_curStackInfo.id);
    }
}

void StackSettingModel::modifyStackTo()
{
    if(m_curStackInfo.stackCode != "")
    {
        if (m_mapModifyStackTo.contains(m_curStackInfo.id))
            m_mapModifyStackTo.remove(m_curStackInfo.id);

        m_mapModifyStackTo[m_curStackInfo.id] = m_curStackInfo.stackCode;
    }
}

void StackSettingModel::loadStackInfo()
{
    m_stackInfo = ConfigMngr::getInstance()->getStackInfo();
    m_curStackInfo = m_stackInfo.at(m_nCurIndex);
    m_mapDeleteStack.clear();
    m_mapModifyStackFrom.clear();
    m_mapModifyStackTo.clear();
}

void StackSettingModel::saveData(bool isChaned)
{
    if(!isChaned)
        m_stackInfo.replace(m_nCurIndex, m_curStackInfo);

    resetIndex();
    LOG_DATA("start StackSetting");
    CONFIG->setStackInfoToJson(m_stackInfo);
    // CONFIG->loadStackInfoFromJson(); // Already declared "m_bStackInfoChanged = true;" in setStackInfoToJson
    CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2);
}

bool StackSettingModel::checkItemsStack()
{
    bool ret = false;
    QString cmpStack = m_curStackInfo.stackCode;

    if (m_mapDeleteStack.contains(m_curStackInfo.id))
        cmpStack = m_mapDeleteStack[m_curStackInfo.id];
    else if (m_mapModifyStackFrom.contains(m_curStackInfo.id))
        cmpStack = m_mapModifyStackFrom[m_curStackInfo.id];

    QList<st_item_info> itemList = CONFIG->getItemInfoAlt();

    foreach(auto item, itemList)
    {
        if(item.stack == cmpStack)
        {
            ret = true;
            break;
        }
    }

    return ret;
}

void StackSettingModel::deleteItemsStack()
{
    if(!m_mapDeleteStack.isEmpty())
        ItemSettingModel::getInstance()->deleteItemByStack(m_mapDeleteStack.values());

    m_mapDeleteStack.clear();
}

void StackSettingModel::modifyItemsStack()
{
    if(!m_mapModifyStackFrom.isEmpty() && !m_mapModifyStackTo.isEmpty())
        ItemSettingModel::getInstance()->modifyItemByStack(m_mapModifyStackFrom.values(), m_mapModifyStackTo.values());

    m_mapModifyStackFrom.clear();
    m_mapModifyStackTo.clear();
}

void StackSettingModel::resetIndex()
{
    m_nCurIndex = 0;
    if(m_stackInfo.length() > 0)
        m_curStackInfo = m_stackInfo.at(0);
    else
    {
        m_curStackInfo.stackCode = "";
        m_curStackInfo.tfdtTime = "9999";
        m_curStackInfo.sendType = 0;
        m_curStackInfo.disWaitTime = 10;
        m_curStackInfo.prevWaitTime = 10;
    }

    emit curStackIndexChanged();
}

/* PROPERTY GET FUNCTION */
int StackSettingModel::getCurStackIndex()
{
    return m_nCurIndex;
}

int StackSettingModel::getStackCount()
{
    m_nStackCount = 0;
    m_stackInfo = ConfigMngr::getInstance()->getStackInfo();
    foreach (auto stack, m_stackInfo) {
        if(stack.stackCode != "")
            m_nStackCount++;
    }
    return m_nStackCount;
}

QString StackSettingModel::getStackCode()
{
    return m_curStackInfo.stackCode;
}

QString StackSettingModel::getTfdtTime()
{
    return m_curStackInfo.tfdtTime;
}

int StackSettingModel::getDischargeTime()
{
    return m_curStackInfo.disWaitTime;
}

int StackSettingModel::getPreventTime()
{
    return m_curStackInfo.prevWaitTime;
}

int StackSettingModel::getSendMode()
{
    return m_curStackInfo.sendType;
}

QString StackSettingModel::getCurMode()
{
    return m_nCurMode;
}

void StackSettingModel::setStackAutoSetting(QStringList list)
{
    for(int i=0;i<list.length();i++)
    {
        m_stackInfo[i].stackCode = list.at(i);
        m_stackInfo[i].tfdtTime = "9999";
        m_stackInfo[i].sendType = 0;
        m_stackInfo[i].disWaitTime = 10;
        m_stackInfo[i].prevWaitTime = 10;
    }

    for(int i=list.length();i<dwtype::STACK_MAX;i++)
    {
        m_stackInfo[i].stackCode = "";
        m_stackInfo[i].tfdtTime = "9999";
        m_stackInfo[i].sendType = 0;
        m_stackInfo[i].disWaitTime = 10;
        m_stackInfo[i].prevWaitTime = 10;
    }
}

/* PROPERTY SET FUNCTION */
void StackSettingModel::setStackCode(QString val)
{
    if(val.length() == 1)
        val.push_front("00");
    if(val.length() == 2)
        val.push_front("0");

    m_curStackInfo.stackCode = val;
    emit stackCodeChanged();
}

void StackSettingModel::setTfdtTime(QString val)
{
    m_curStackInfo.tfdtTime = val;
    emit tfdtTimeChanged();
}

void StackSettingModel::setDischargeTime(int val)
{
    m_curStackInfo.disWaitTime = val;
    emit dischargeTimeChanged();
}

void StackSettingModel::setPreventTime(int val)
{
    m_curStackInfo.prevWaitTime = val;
    emit preventTimeChanged();
}

void StackSettingModel::setSendMode(int val)
{
    m_curStackInfo.sendType = val;
    emit sendModeChanged();
}
