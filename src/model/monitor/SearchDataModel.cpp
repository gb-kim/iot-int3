#include "SearchDataModel.h"

#include "ItemSettingModel.h"

SearchDataModel::SearchDataModel(QObject *parent) : QObject(parent)
{
    m_dbMngr = new DBMngr();
    m_nCurStackIndex = -1;
    m_nTotalCount = 0;
    m_arrStackCodeList.clear();
    m_arrFacCodeList.clear();
    m_arrFacCodeUiList.clear();
    m_arrItemCodeList.clear();

    QString curDt = QDateTime::currentDateTime().toString("yyyyMMddhh");
    m_sYear = curDt.left(4);
    m_sMon = curDt.mid(4,2);
    m_sDay = curDt.mid(6,2);
    m_sHour = curDt.right(2);
}

SearchDataModel::~SearchDataModel()
{
    delete m_dbMngr;
}

SearchDataModel* SearchDataModel::getInstance()
{
    static SearchDataModel  obj;
    return &obj;
}

void SearchDataModel::createCodeList(QString stackCode)
{
    QList<st_stack_info> tmpStackInfo = CONFIG->getStackInfo();


    m_arrStackCodeList.clear();
    m_arrFacCodeList.clear();
    m_arrFacCodeUiList.clear();
    m_arrItemCodeList.clear();
    m_arrItemDescList.clear();
    int index = 0;

    foreach(auto stack, tmpStackInfo)
    {
        if(stack.stackCode != "")
        {
            if(stackCode.isEmpty())
                stackCode = stack.stackCode;
            if(stack.stackCode == stackCode)
                m_nCurStackIndex = index;

            m_arrStackCodeList.append(stack.stackCode);

            index++;
        }
    }

    QString stackName = "";
    if(m_arrStackCodeList.length() != 0)
        stackName = m_arrStackCodeList.at(m_nCurStackIndex);

    QList<st_item_info> tmpItemInfo = CONFIG->getItemInfoAlt(stackName);
    foreach (auto s, tmpItemInfo) {
        m_arrFacCodeList.append(QString("%1%2").arg(s.facCode).arg(s.facNumber));
        m_arrFacCodeUiList.append(QString("%1 %2 (%3%4) %5").arg(codeToDesc(s.facCode))
                                                    .arg(s.facNumber2)
                                                    .arg(s.facCode).arg(s.facNumber)
                                                    .arg(s.facDesc));
        m_arrItemCodeList.append(s.itemCode);
        if(s.itemCode == "A")
            m_arrItemDescList.append("전류대표(A)");
        else if(s.itemCode == "a")
            m_arrItemDescList.append("전류(a)");
        else if(s.itemCode == "b")
            m_arrItemDescList.append("전류교대(b)");
        else if(s.itemCode == "c")
            m_arrItemDescList.append("전류교대(c)");
        else if(s.itemCode == "e")
            m_arrItemDescList.append("전류교대(e)");
        else if(s.itemCode == "f")
            m_arrItemDescList.append("전류교대(f)");
        else if(s.itemCode == "D")
            m_arrItemDescList.append("차압(D)");
        else if(s.itemCode == "d")
            m_arrItemDescList.append("차압(d)");
        else if(s.itemCode == "T")
            m_arrItemDescList.append("온도(T)");
        else if(s.itemCode == "t")
            m_arrItemDescList.append("온도(d)");
        else if(s.itemCode == "H")
            m_arrItemDescList.append("pH(H)");
        else if(s.itemCode == "h")
            m_arrItemDescList.append("pH(h)");
    }

    m_arrFacCodeList.removeDuplicates();
    m_arrFacCodeUiList.removeDuplicates();
    m_arrItemDescList.removeDuplicates();
    m_arrItemCodeList.removeDuplicates();

    if(m_arrFacCodeList.length() > 0)
    {
        m_sCurFacilityCode = m_arrFacCodeList.at(0);
        m_sCurItemCode = m_arrItemCodeList.at(0);
    }

    emit stacCodeListChanged();
    emit facCodeListChanged();
    emit itemDescListChanged();
    emit itemCodeListChanged();
}

void SearchDataModel::setSelectedFacilityCode(QString sVal)
{

    QList<st_item_info> tmpItemInfo = CONFIG->getItemInfoAlt();

    m_arrItemCodeList.clear();
    m_arrItemDescList.clear();
    foreach(auto s, tmpItemInfo)
    {
        QString tmp = QString("%1%2").arg(s.facCode).arg(s.facNumber);
        if(tmp == sVal)
        {
            m_arrItemCodeList.append(s.itemCode);
            if(s.itemCode == "A")
                m_arrItemDescList.append("전류대표(A)");
            else if(s.itemCode == "a")
                m_arrItemDescList.append("전류(a)");
            else if(s.itemCode == "b")
                m_arrItemDescList.append("전류교대(b)");
            else if(s.itemCode == "c")
                m_arrItemDescList.append("전류교대(c)");
            else if(s.itemCode == "e")
                m_arrItemDescList.append("전류교대(e)");
            else if(s.itemCode == "f")
                m_arrItemDescList.append("전류교대(f)");
            else if(s.itemCode == "D")
                m_arrItemDescList.append("차압(D)");
            else if(s.itemCode == "d")
                m_arrItemDescList.append("차압(d)");
            else if(s.itemCode == "T")
                m_arrItemDescList.append("온도(T)");
            else if(s.itemCode == "t")
                m_arrItemDescList.append("온도(d)");
            else if(s.itemCode == "H")
                m_arrItemDescList.append("pH(H)");
            else if(s.itemCode == "h")
                m_arrItemDescList.append("pH(h)");
        }
    }

    if(m_arrItemCodeList.length() > 0)
    {
        m_sCurItemCode = m_arrItemCodeList.at(0);
    }

    m_sCurFacilityCode = sVal;

    emit itemDescListChanged();
    emit itemCodeListChanged();
}

void SearchDataModel::setSelectedItemCode(QString sVal)
{
    m_sCurItemCode = sVal;
}

void SearchDataModel::setSearchDataTime(QString year, QString mon, QString day, QString hour)
{
    m_sYear = year;
    m_sMon = mon;
    m_sDay = day;
    m_sHour = hour;
}

void SearchDataModel::readRecentData(int searchType)
{
    if(m_arrFacCodeList.length() > 0)
    {
        QString qry;
        if(searchType == 0) //  5sec
        {
            QString tableDate = QString("%1%2%3").arg(m_sYear).arg(m_sMon).arg(m_sDay);
            qry = QString("SELECT _datetime,_value,_dataStatus,_operStatus,_prevenStatus"
                          "  FROM UI_5SEC_%1 WHERE _facCode='%2' AND _itemCode='%3' AND"
                          " _datetime >= '%4%5%6' AND _datetime < '%7%8%9' AND _stack='%10'"
                          " ORDER BY _datetime DESC")
                           .arg(tableDate)
                           .arg(m_sCurFacilityCode)
                           .arg(m_sCurItemCode)
                           .arg(tableDate).arg(m_sHour).arg("0000")
                           .arg(tableDate).arg((m_sHour.toInt() + 1)).arg("0000").arg(m_arrStackCodeList.at(m_nCurStackIndex));
        }
        else if (searchType == 1)   //  5min
        {
            qry = QString("SELECT _datetime,_value,_dataStatus,_operStatus,_prevenStatus"
                          " FROM UI_5MIN WHERE _facCode='%1' AND _itemCode='%2' AND"
                          " _datetime LIKE '%3%4%5%' AND _stack='%6' ORDER BY _datetime DESC")
                           .arg(m_sCurFacilityCode)
                           .arg(m_sCurItemCode)
                           .arg(m_sYear).arg(m_sMon).arg(m_sDay)
                           .arg(m_arrStackCodeList.at(m_nCurStackIndex));
        }
        else if(searchType == 2)    //  30min
        {
            qry = QString("SELECT _datetime,_value,_dataStatus,_operStatus,_prevenStatus"
                          " FROM UI_30MIN WHERE _facCode='%1' AND _itemCode='%2' AND"
                          " _datetime LIKE '%3%4%5%' AND _stack='%6' ORDER BY _datetime DESC")
                           .arg(m_sCurFacilityCode)
                           .arg(m_sCurItemCode)
                           .arg(m_sYear).arg(m_sMon).arg(m_sDay)
                           .arg(m_arrStackCodeList.at(m_nCurStackIndex));
        }

        MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
        if (res != nullptr)
        {
            MYSQL_ROW row;
            m_arrDateTime.clear();
            m_arrValueData.clear();
            m_arrStatusData.clear();
            m_arrOperData.clear();
            m_arrPrevData.clear();
            st_system_info tmp;
            while( (row=mysql_fetch_row(res)) != nullptr)
            {
                m_arrDateTime.append(row[0]);
                m_arrValueData.append(row[1]);
                m_arrStatusData.append(row[2]);
                m_arrOperData.append(row[3]);
                m_arrPrevData.append(row[4]);
            }
            mysql_free_result(res);
            m_nTotalCount = m_arrDateTime.length();
            emit totalCountChanged();
        }
    }
}

int SearchDataModel::getCurStackIndex()
{
    return m_nCurStackIndex;
}

int SearchDataModel::getTotalCount()
{
    return m_nTotalCount;
}

QStringList SearchDataModel::getStacCodeList()
{
    return m_arrStackCodeList;
}

QStringList SearchDataModel::getFacCodeList()
{
    return m_arrFacCodeUiList;
}

QStringList SearchDataModel::getItemCodeList()
{
    return m_arrItemCodeList;
}

QStringList SearchDataModel::getItemDescList()
{
    return m_arrItemDescList;
}

QStringList SearchDataModel::getDatetime()
{
    return m_arrDateTime;
}

QStringList SearchDataModel::getValueData()
{
    return m_arrValueData;
}

QStringList SearchDataModel::getStatusData()
{
    return m_arrStatusData;
}

QStringList SearchDataModel::getOperData()
{
    return m_arrOperData;
}

QStringList SearchDataModel::getPrevData()
{
    return m_arrPrevData;
}

void SearchDataModel::setCurStackIndex(int index)
{
    m_nCurStackIndex = index;
}


QString SearchDataModel::codeToDesc(QString val)
{
    QString ret = "";

    if(val.contains("E"))
        ret = "배출";
    else if(val.contains("P"))
        ret = "방지";
    else if(val.contains("F"))
        ret = "송풍";

    return ret;
}
