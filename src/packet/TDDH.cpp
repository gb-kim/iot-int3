#include "TDDH.h"
#include "GlobalVariable.h"

TDDH::TDDH(QString stackCode) : m_sStackCode(stackCode)
{
    m_dbMngr = new DBMngr();
    m_sysInfo = CONFIG->getSystemInfo();
    m_nThreadId = -1;
}

TDDH::~TDDH()
{
    m_dbMngr->close();
    delete m_dbMngr;
}

void TDDH::setThreadId(int id)
{
    m_nThreadId = id;
}

void TDDH::createTDDH()
{
    m_qMap.clear();
    QList<QDate> missedData = getMissedTDDH();
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();

    foreach(auto stack, stackInfo)
    {
        if(stack.stackCode != "")
        {
            createTDDH5Min(missedData, stack);
            createTDDH30Min(missedData, stack);
        }
    }
}

void TDDH::createMissedTDDH()
{
    m_qMap.clear();
    QList<QDate> missedData = getMissedTDDH();
    st_stack_info stackInfo = CONFIG->getStackInfo(m_nThreadId);
    if(stackInfo.stackCode != "")
    {
        createTDDH5Min(missedData, stackInfo);
        createTDDH30Min(missedData, stackInfo);
    }
}

void TDDH::generateTransData(bool isDump)
{
    QString qry;
    QDateTime curDt = QDateTime::currentDateTime();
    m_qMap.clear();

    if(!isDump)
    {
        QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
        foreach(auto stack, stackInfo)
        {
            if(stack.stackCode != "")
            {
                QString sendOption = "";
                switch (stack.sendType) {
                case 0: //  30min
                        sendOption.append(" AND _type='HAF'");
                    break;
                case 1: break;  //  5min, 30min
                case 2: // 5min
                    sendOption.append(" AND _type='FIV'");
                    break;
                }
                qry = QString("SELECT _id, _rawData FROM TDDH WHERE _stack='%1' AND _result=0 %2").arg(stack.stackCode).arg(sendOption);
                appendSendData(qry);
            }
        }
    }
    else    //  pdum tranfer
    {
        if (!m_sStackCode.isEmpty())
        {
            QDateTime begin, end;
            GVAR->GetRemoteDate(m_sStackCode, begin, end);
            if(end.date() >= curDt.date())
            {
                end = QDateTime(QDate::currentDate().addDays(-1), QTime(23, 59));;

                if (begin.date() > end.date())
                    return;
            }
            
            QString cmdType = GVAR->GetRemoteType(m_sStackCode);
            QString option = "";
            if(cmdType == "FIV")
                option = "AND _type='FIV'";
            else if(cmdType == "HAF")
                option = "AND _type='HAF'";

            qry = QString("SELECT _id, _rawData FROM TDDH WHERE _datetime >= %1 AND _datetime <= %2 %3 AND _stack='%4'")
                        .arg(begin.addDays(1).toString("yyyyMMdd")).arg(end.addDays(1).toString("yyyyMMdd"))
                        .arg(option).arg(m_sStackCode);
            appendSendData(qry);
        }
    }
}

QMap<int, QByteArray> TDDH::getSendMapData()
{
    return m_qMap;
}

void TDDH::resultUpdate(int id)
{
    QStringList qryList;
    qryList.append(QString("UPDATE TDDH SET _result = 1 WHERE _id = %1").arg(id));
    m_dbMngr->executeQuery(qryList);
}

int TDDH::getSize()
{
    return m_qMap.size();
}

QList<QDate> TDDH::getMissedTDDH()
{
    QList<QDate> retData;
    QDate curDt = QDate::currentDate();
    QDate oldDt = curDt.addDays(E_CREATE_DATE_COUNT);

    while(curDt >= oldDt)
    {
        retData.append(oldDt);
        oldDt = oldDt.addDays(1);
    }

    QString qry = "SELECT _datetime FROM TDDH ORDER BY _datetime DESC";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString strDate = row[0];
            QDate date = QDate::fromString(strDate.left(8), "yyyyMMdd");
            retData.removeOne(date);
        }
        mysql_free_result(res);
    }

    return retData;
}

void TDDH::createTDDH5Min(QList<QDate> dt, st_stack_info stackInfo)
{
    foreach(auto date, dt)
    {
        QByteArray headerData;
        QByteArray bodyData = getBody5MinData(date, stackInfo.stackCode);
        headerData.append("TDDH");
        headerData.append(m_sysInfo.companyCode);
        headerData.append(stackInfo.stackCode);

        int totalLen = headerData.length() + bodyData.length()
                        + dwtype::E_TOTAL_LEN + dwtype::E_TAIL_LEN;

        headerData.append(QString::number(totalLen).rightJustified(4, ' '));

        QByteArray data;
        data.append(headerData);
        data.append(bodyData);

        unsigned short chkSum = dutil::getCRC16(data.data(), data.length());
        data.append((chkSum & 0xFFFF) >> 8);
        data.append(chkSum & 0x00FF);

        int _result = 1;
        if(stackInfo.sendType == 1)
            _result = 0;

        size_t rawDataLen = static_cast<unsigned long>(data.length());
        char *rawData = static_cast<char*>(malloc(rawDataLen*2+1));
        m_dbMngr->hexString(rawData, data.data(), data.length());

        QStringList qryList;
        qryList.append(QString("INSERT IGNORE INTO TDDH (_createtime, _datetime, _stack, _type, _result, _rawData)"
                               " VALUES ('%1', '%2', '%3', 'FIV', %4, '%5')")
                       .arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz")).arg(date.toString("yyyyMMdd"))
                       .arg(stackInfo.stackCode).arg(_result).arg(rawData));
        m_dbMngr->executeQuery(qryList);
        free(rawData);
    }
}

QByteArray TDDH::getBody5MinData(QDate date, QString stackCode)
{
    QByteArray retData;
    retData.append("FIV");
    retData.append(date.addDays(-1).toString("yyyyMMdd"));
    retData.append(getCount5MinData(date, stackCode));

    QList<st_item_info> itemList = CONFIG->getItemInfoAlt(stackCode);

    int itemLen = itemList.length();
    retData.append(QString::number(itemLen).rightJustified(2, ' '));

    foreach(auto item, itemList)
    {
        QByteArray arrItemData = readItem5MinData(date, item.facCode, item.facNumber, item.itemCode, stackCode);
        retData.append(arrItemData);
    }
    return retData;
}

QByteArray TDDH::getCount5MinData(QDate date, QString stackCode)
{
    QString qry = QString("SELECT COUNT(CASE WHEN _cmd='TDAH' OR _cmd='TFDH' THEN 1 END) AS TDAH"
                           ", COUNT(CASE WHEN _cmd='TODH' THEN 1 END) AS TOFH"
                           " FROM RAW WHERE _datetime >= %1%2 AND _datetime < %3%4 AND _type='FIV'"
                           " AND _stack='%5'")
                   .arg(date.addDays(-1).toString("yyyyMMdd")).arg("0000")
                   .arg(date.toString("yyyyMMdd")).arg("0000").arg(stackCode);
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    MYSQL_ROW row;
    QByteArray retData;
    while( (row=mysql_fetch_row(res)) != nullptr)
    {
        QString TDAH = row[0], TOFH = row[1];
        int tdatCnt = TDAH.toInt();
        int toffCnt = TOFH.toInt();
        int totalCnt = tdatCnt + toffCnt;
        if(totalCnt != E_5MIN_LIMIT)
        {
            toffCnt = (E_5MIN_LIMIT+toffCnt) - totalCnt;
            totalCnt = E_5MIN_LIMIT;
        }

        retData.append(QString::number(totalCnt).rightJustified(3, ' '));
        retData.append(QString::number(tdatCnt).rightJustified(3, ' '));
        retData.append(QString::number(toffCnt).rightJustified(3, ' '));
    }
    mysql_free_result(res);
    return retData;
}

QByteArray TDDH::readItem5MinData(QDate date, QString facCode, QString facNumber, QString itemCode, QString stackCode)
{
    QByteArray retData;

    QString qry = QString("SELECT _dataStatus FROM UI_5MIN WHERE _facCode='%1%2' AND _itemCode='%3'"
                           " AND _datetime >= %4%5 AND _datetime < %6%7 AND _stack='%8'")
                   .arg(facCode).arg(facNumber).arg(itemCode)
                   .arg(date.addDays(-1).toString("yyyyMMdd")).arg("0000")
                   .arg(date.toString("yyyyMMdd")).arg("0000").arg(stackCode);

    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        int normalCnt = 0;
        int abnomalCnt = 0;
        int commErrCnt = 0;
        int pwFailCnt = 0;
        int mtnCnt = 0;

        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString status = row[0];
            switch (status.toInt())
            {
            case dwtype::E_STATUS_NORMAL:       normalCnt++;    break;
            case dwtype::E_STATUS_ABNORMAL:      abnomalCnt++;   break;
            case dwtype::E_STATUS_COMM_ERR:     commErrCnt++;   break;
            case dwtype::E_STATUS_POWER_FAIL:   pwFailCnt++;    break;
            case dwtype::E_STATUS_MAINTENANCE:  mtnCnt++;       break;
            }
        }
        mysql_free_result(res);

        int totalCnt = normalCnt + abnomalCnt + commErrCnt + pwFailCnt + mtnCnt;
        if(totalCnt != E_5MIN_LIMIT)
            pwFailCnt = (E_5MIN_LIMIT+pwFailCnt) - totalCnt;

        retData.append(facCode);
        retData.append(facNumber);
        retData.append(itemCode);
        retData.append(QString::number(normalCnt).rightJustified(3, ' '));
        retData.append(QString::number(abnomalCnt).rightJustified(3, ' '));
        retData.append(QString::number(commErrCnt).rightJustified(3, ' '));
        retData.append(QString::number(pwFailCnt).rightJustified(3, ' '));
        retData.append(QString::number(mtnCnt).rightJustified(3, ' '));
    }

    return retData;
}

void TDDH::createTDDH30Min(QList<QDate> dt, st_stack_info stackInfo)
{
    foreach(auto date, dt)
    {
        QByteArray headerData;
        QByteArray bodyData = getBody30MinData(date, stackInfo.stackCode);
        headerData.append("TDDH");
        headerData.append(m_sysInfo.companyCode);
        headerData.append(stackInfo.stackCode);

        int totalLen = headerData.length() + bodyData.length()
                        + dwtype::E_TOTAL_LEN + dwtype::E_TAIL_LEN;

        headerData.append(QString::number(totalLen).rightJustified(4, ' '));

        QByteArray data;
        data.append(headerData);
        data.append(bodyData);

        unsigned short chkSum = dutil::getCRC16(data.data(), data.length());
        data.append((chkSum & 0xFFFF) >> 8);
        data.append(chkSum & 0x00FF);

        int _result = 0;
        if(stackInfo.sendType == 2)
            _result = 1;

        size_t rawDataLen = static_cast<unsigned long>(data.length());
        char *rawData = static_cast<char*>(malloc(rawDataLen*2+1));
        m_dbMngr->hexString(rawData, data.data(), data.length());

        QStringList qryList;
        qryList.append(QString("INSERT IGNORE INTO TDDH (_createtime, _datetime, _stack, _type, _result, _rawData)"
                               " VALUES ('%1', '%2', '%3', 'HAF', %4, '%5')")
                       .arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz")).arg(date.toString("yyyyMMdd"))
                       .arg(stackInfo.stackCode).arg(_result).arg(rawData));

        m_dbMngr->executeQuery(qryList);
        free(rawData);
    }
}

QByteArray TDDH::getBody30MinData(QDate date, QString stackCode)
{
    QByteArray retData;
    retData.append("HAF");
    retData.append(date.addDays(-1).toString("yyyyMMdd"));
    retData.append(getCount30MinData(date, stackCode));

    QList<st_item_info> itemList = CONFIG->getItemInfoAlt(stackCode);
    int itemLen = itemList.length();
    retData.append(QString::number(itemLen).rightJustified(2, ' '));

    foreach(auto item, itemList)
    {
        QByteArray arrItemData = readItem30MinData(date, item.facCode, item.facNumber, item.itemCode, stackCode);
        retData.append(arrItemData);
    }

    return retData;
}


QByteArray TDDH::getCount30MinData(QDate date, QString stackCode)
{
    QByteArray retData;

    QString qry = QString("SELECT COUNT(CASE WHEN _cmd='TDAH' OR _cmd='TFDH' THEN 1 END) AS TDAH"
                           ", COUNT(CASE WHEN _cmd='TODH' THEN 1 END) AS TOFH"
                           " FROM RAW WHERE _datetime >= %1%2 AND _datetime < %3%4 AND _type='HAF'"
                           " AND _stack='%5'")
                   .arg(date.addDays(-1).toString("yyyyMMdd")).arg("0000")
                   .arg(date.toString("yyyyMMdd")).arg("0000").arg(stackCode);

//    qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString TDAH = row[0], TOFH = row[1];
            int tdatCnt = TDAH.toInt();
            int toffCnt = TOFH.toInt();

            int totalCnt = tdatCnt + toffCnt;
            if(totalCnt != E_30MIN_LIMIT)
            {
                toffCnt = (E_30MIN_LIMIT+toffCnt) - totalCnt;
                totalCnt = E_30MIN_LIMIT;
            }

            retData.append(QString::number(totalCnt).rightJustified(3, ' '));
            retData.append(QString::number(tdatCnt).rightJustified(3, ' '));
            retData.append(QString::number(toffCnt).rightJustified(3, ' '));
        }
        mysql_free_result(res);
    }

    return retData;
}


QByteArray TDDH::readItem30MinData(QDate date, QString facCode, QString facNumber, QString itemCode, QString stackCode)
{
    QByteArray retData;

    QString qry = QString("SELECT _dataStatus FROM UI_30MIN WHERE _facCode='%1%2' AND _itemCode='%3'"
                           " AND _datetime >= %4%5 AND _datetime < %6%7 AND _stack='%8'")
                   .arg(facCode).arg(facNumber).arg(itemCode)
                   .arg(date.addDays(-1).toString("yyyyMMdd")).arg("0000")
                   .arg(date.toString("yyyyMMdd")).arg("0000").arg(stackCode);

//    qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);

    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        int normalCnt = 0;
        int abnomalCnt = 0;
        int commErrCnt = 0;
        int pwFailCnt = 0;
        int mtnCnt = 0;

        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString status = row[0];
            switch (status.toInt())
            {
            case dwtype::E_STATUS_NORMAL:   normalCnt++;    break;
            case dwtype::E_STATUS_ABNORMAL:  abnomalCnt++;   break;
            case dwtype::E_STATUS_COMM_ERR: commErrCnt++;   break;
            case dwtype::E_STATUS_POWER_FAIL:   pwFailCnt++;    break;
            case dwtype::E_STATUS_MAINTENANCE:  mtnCnt++;   break;
            }
        }
        mysql_free_result(res);

        int totalCnt = normalCnt + abnomalCnt + commErrCnt + pwFailCnt + mtnCnt;
        if(totalCnt != E_30MIN_LIMIT)
            pwFailCnt = (E_30MIN_LIMIT+pwFailCnt) - totalCnt;

        retData.append(facCode);
        retData.append(facNumber);
        retData.append(itemCode);
        retData.append(QString::number(normalCnt).rightJustified(3, ' '));
        retData.append(QString::number(abnomalCnt).rightJustified(3, ' '));
        retData.append(QString::number(commErrCnt).rightJustified(3, ' '));
        retData.append(QString::number(pwFailCnt).rightJustified(3, ' '));
        retData.append(QString::number(mtnCnt).rightJustified(3, ' '));
    }

    return retData;

}

void TDDH::appendSendData(QString qry)
{
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString id = row[0], rawData = row[1];
            m_qMap.insert(id.toInt(), QByteArray::fromHex(rawData.toUtf8()));
        }
    }
}
