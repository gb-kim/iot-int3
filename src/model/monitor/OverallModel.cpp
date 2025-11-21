#include "OverallModel.h"
#include <QDebug>
#include "ConfigMngr.h"
#include "CommonModel.h"

OverallModel::OverallModel(QObject *parent) : QObject(parent)
{
    m_nTotalItemCount = 0;
    m_sStackCode.clear();
    m_sFacCode.clear();
    m_sItemCode.clear();
    m_sItemValue.clear();
    m_sItemAnalogValue.clear();
    m_sItemDataStatus.clear();
    m_sItemOperationStatus.clear();

    m_stackData.clear();
    m_itemData.clear();

    m_sCurStackCode ="";
    m_list5SecData.clear();

    m_nViewType = CONFIG->getEtcValue("VIEW TYPE").toInt();
    bool isExistDp = false;
    m_nDiffPressDecPoint = CONFIG->getTempEtcValue("differential pressure Point").toUInt(&isExistDp);


    QList<st_item_info> tmpItemInfo = CONFIG->getItemInfoAlt();
    QMap<QString, QStringList> stackData;
    foreach(auto item, tmpItemInfo)
        stackData[item.stack].append(QString("%1%2%3").arg(item.facCode).arg(item.facNumber).arg(item.itemCode));

    m_nTotalItemCount = tmpItemInfo.length();

    QMapIterator<QString, QStringList> i(stackData);
    while (i.hasNext()) {
        i.next();
        m_stackData[i.key()]=i.value();
    }
    emit stackDataChanged();
}

OverallModel* OverallModel::getInstance()
{
    static OverallModel  obj;
    return &obj;
}

QString OverallModel::getStackCode(int curIdx)
{
    if ( curIdx == -1 )
    {
        m_sCurStackCode = "";
        return m_sCurStackCode;
    }

    QString ret = "";
    int cnt =0;
    QMapIterator<QString, QVariant> i(m_stackData);
    while (i.hasNext()) {
        i.next();
        if(cnt == curIdx)
        {
            ret = i.key();
            break;
        }
        cnt++;
    }
    m_sCurStackCode = ret;
    return ret;
}

int OverallModel::getItemCount(int curIdx)
{
    QString stackCode = "";
    int cnt =0;
    QMapIterator<QString, QVariant> i(m_stackData);
    while (i.hasNext()) {
        i.next();
        if(cnt == curIdx)
        {
            stackCode = i.key();
            break;
        }
        cnt++;
    }
    int ret = m_stackData[stackCode].toStringList().length();
    return ret;
}

QStringList OverallModel::getItemDataAll()
{
    QStringList itemList;

    foreach(auto stackList, m_stackData.keys())
        itemList += m_stackData[stackList].toStringList();

    m_itemData.clear();
    foreach(auto itemCode, itemList)
    {
        foreach(auto secData, m_list5SecData)
        {
            QString normalValue = "0";
            if(secData.itemCode == "D" && getUseDpDecPoint() == 0)
                normalValue = QString::number(secData.normalValue, 'f', 0);
            else
                normalValue = QString::number(secData.normalValue, 'f', 2);
                // normalValue = QString::number(secData.normalValue);

            if(secData.itemCode == "P")
            {
                if(normalValue.toDouble() > 1000000)
                {
                    QString tmp = QString::number(secData.normalValue / 1000000);
                    normalValue = tmp.left(4);
                    normalValue.append("k");
                }
            }

#if 0 // V05.64
            QString itemInfo = QString("%1|%2(%3)|%4|%5|%6|%7|%8|%9")
                    .arg(codeToDesc(0, secData.itemCode))
                    .arg(codeToDesc(1, secData.facCode)).arg(secData.facCode)
                    .arg(QString::number(secData.analogValue))
                    .arg(normalValue)
                    .arg(QString::number(secData.dataStatus))
                    .arg(QString::number(secData.operationStatus))
                    .arg(QString::number(secData.preventionStatus))
                    .arg(secData.facNumber);

#else
            QString itemInfo = QString("%1|%2 (%3)|%4|%5|%6|%7|%8|%9|%10")
                    .arg(codeToDesc(1, secData.facCode))
                    .arg(secData.facNumber).arg(secData.facCode)
                    .arg(secData.facDesc)
                    .arg(codeToDesc(0, secData.itemCode))
                    .arg(QString::number(secData.analogValue))
                    .arg(normalValue)
                    .arg(QString::number(secData.dataStatus))
                    .arg(QString::number(secData.operationStatus))
                    .arg(QString::number(secData.preventionStatus));
#endif

//                qDebug() << Q_FUNC_INFO << __LINE__ << itemInfo;

            m_itemData.append(itemInfo);
        }
    }
    
    return  m_itemData;
}

int OverallModel::getStackCount()
{
    return m_stackData.size();
}

int OverallModel::getItemTotalCount()
{
    return m_nTotalItemCount;
}

QStringList OverallModel::getItemFacility()
{
    return m_sFacCode;
}

QStringList OverallModel::getItemCode()
{
    return m_sItemCode;
}

QStringList OverallModel::getItemValue()
{
    return m_sItemValue;
}

QStringList OverallModel::getItemAnalogValue()
{
    return m_sItemAnalogValue;
}

QList<int> OverallModel::getItemDataStatus()
{
    return m_sItemDataStatus;
}

QList<int> OverallModel::getItemOperationStatus()
{
    return m_sItemOperationStatus;
}

QMap<QString, QVariant> OverallModel::getStackData()
{
    return m_stackData;
}

QStringList OverallModel::getItemData()
{
    QStringList itemList = m_stackData[m_sCurStackCode].toStringList();
    m_itemData.clear();
    foreach(auto itemCode, itemList)
    {
        foreach(auto secData, m_list5SecData)
        {
            if ((!m_sCurStackCode.isEmpty() && secData.stackCode == m_sCurStackCode) &&
                (itemCode.left(5) == secData.facCode) &&
                (itemCode.right(1) == secData.itemCode))
            {
//                qDebug() << Q_FUNC_INFO << __LINE__ << itemCode.left(5) << secData.facCode << itemCode.right(1) << secData.itemCode << secData.normalValue;

                QString normalValue = "0";
                if(secData.itemCode == "D" && getUseDpDecPoint() == 0)
                    normalValue = QString::number(secData.normalValue, 'f', 0);
                else
                    normalValue = QString::number(secData.normalValue, 'f', 2);

                if(secData.itemCode == "P")
                {
                    if(normalValue.toDouble() > 1000000)
                    {
                        QString tmp = QString::number(secData.normalValue / 1000000);
                        normalValue = tmp.left(4);
                        normalValue.append("k");
                    }
                }

#if 0 // V05.64
                QString itemInfo = QString("%1|%2(%3)|%4|%5|%6|%7|%8|%9")
                        .arg(codeToDesc(0, secData.itemCode))
                        .arg(codeToDesc(1, secData.facCode)).arg(secData.facCode)
                        .arg(QString::number(secData.analogValue))
                        .arg(normalValue)
                        .arg(QString::number(secData.dataStatus))
                        .arg(QString::number(secData.operationStatus))
                        .arg(QString::number(secData.preventionStatus))
                        .arg(secData.facNumber);

#else
                QString itemInfo = QString("%1|%2 (%3)|%4|%5|%6|%7|%8|%9|%10")
                        .arg(codeToDesc(1, secData.facCode))
                        .arg(secData.facNumber).arg(secData.facCode)
                        .arg(secData.facDesc)
                        .arg(codeToDesc(0, secData.itemCode))
                        .arg(QString::number(secData.analogValue))
                        .arg(normalValue)
                        .arg(QString::number(secData.dataStatus))
                        .arg(QString::number(secData.operationStatus))
                        .arg(QString::number(secData.preventionStatus));
#endif

//                qDebug() << Q_FUNC_INFO << __LINE__ << itemInfo;

                m_itemData.append(itemInfo);
            }
        }
    }
//    emit itemDataChanged();

//    qDebug() << Q_FUNC_INFO << __LINE__ << m_itemData.length();

    return  m_itemData;
}

int OverallModel::getUseDpDecPoint()
{
    return m_nDiffPressDecPoint;
}

void OverallModel::setUseDpDecPoint(int bVal)
{
    m_nDiffPressDecPoint = bVal;
    // differential pressure Decimal point
    CONFIG->setTempEtcInfoToJson("differential pressure Point", QString::number(bVal));
    emit useDpDecPointChanged();
}

int OverallModel::getViewType()
{
    return m_nViewType;
}

void OverallModel::setViewType(int type)
{
    m_nViewType = type;
    CONFIG->setEtcInfoToJson("VIEW TYPE", QString::number(type));
    emit viewTypeChanged();
}

void OverallModel::setItemValue(QList<st_5sec> listData)
{
    if(CONFIG->isChangedItemInfo(0x08))
    {
        m_stackData.clear();
        QList<st_item_info> tmpItemInfo = CONFIG->getItemInfoAlt();
        QMap<QString, QStringList> stackData;
        foreach(auto item, tmpItemInfo)
        {
            stackData[item.stack].append(QString("%1%2%3").arg(item.facCode).arg(item.facNumber).arg(item.itemCode));
        }

//        qDebug() << Q_FUNC_INFO << __LINE__ << stackData.size();

        QMapIterator<QString, QStringList> i(stackData);
        while (i.hasNext()) {
            i.next();
            m_stackData[i.key()]=i.value();
        }
        emit stackDataChanged();
    }

    m_list5SecData.clear();
    m_list5SecData = listData;

    if(listData.length() != 0)
        emit itemDataChanged();

//    qDebug() << Q_FUNC_INFO << __LINE__ << m_nTotalItemCount;

    if(m_nTotalItemCount != listData.length())
    {
        m_nTotalItemCount = listData.length();
        emit itemTotalCountChanged();
    }

}

QString OverallModel::codeToDesc(int type, QString val)
{
    QString ret="";
    switch (type) {
    case 0:
        if(val == "A")
            ret = "전류[대표]";
        else if(val == "D")
            ret = "차압";
        else if(val == "T")
            ret = "온도";
        else if(val == "H")
            ret = "pH";
        else if(val == "a")
            ret = "전류[보조]";
        else if(val == "b")
            ret = "전류[교대1]";
        else if(val == "c")
            ret = "전류[교대2]";
        else if(val == "e")
            ret = "전류[교대3]";
        else if(val == "f")
            ret = "전류[교대4]";
        else if(val == "d")
            ret = "차압[2번]";
        else if(val == "t")
            ret = "온도[2번]";
        else if(val == "h")
            ret = "pH[2번]";
        else if(val == "P")
            ret = "적산전력";
        break;
    case 1:
        if(val.contains("E"))
            ret = "배출";
        else if(val.contains("P"))
            ret = "방지";
        else if(val.contains("F"))
            ret = "송풍";
        break;
    }
    return ret;
}
