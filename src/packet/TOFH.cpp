#include "TOFH.h"
#include "GlobalVariable.h"

TOFH::TOFH(QString stackCode) : m_sStackCode(stackCode)
{
    m_dbMngr = new DBMngr();
    m_nThreadId = -1;
    m_sysInfo = CONFIG->getSystemInfo();
    m_bIsDump = false;
}

TOFH::~TOFH()
{
    m_dbMngr->close();
    delete m_dbMngr;
}

void TOFH::setThreadId(int id)
{
    m_nThreadId = id;
}

void TOFH::createTOFH()
{
    st_stack_info stack;

    if(m_nThreadId != -1)
        stack = CONFIG->getStackInfo(m_nThreadId);
    else
    {
        QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
        foreach(auto tmp, stackInfo)
        {
            if(tmp.stackCode == m_sStackCode)
            {
                stack = tmp;
                break;
            }
        }
//        qDebug() << Q_FUNC_INFO << __LINE__ << stack.stackCode;
    }

    if(stack.stackCode != "")
    {
        QMap<QString, QStringList> qMap5Min = getMissedTofhMinData(stack.stackCode, "FIV");
        QMap<QString, QStringList> qMap30Min = getMissedTofhMinData(stack.stackCode, "HAF");

        QMap<QString, QString> qMapLastTime5Min;
        QMapIterator<QString, QStringList> i(qMap5Min);
        while (i.hasNext())
        {
            i.next();
            QString tofh_date = i.key();
            QStringList tofh_times = i.value();

            int count5Min = 0;
            QString bodyTime5Min;
            QString lastTime;
            foreach(auto time, tofh_times)
            {
                bodyTime5Min.append(time);
                lastTime = time;
                count5Min++;
            }
            qMapLastTime5Min[tofh_date] = lastTime;

            if(count5Min)
                makeTofh5Min(stack.stackCode, tofh_date, lastTime, count5Min, bodyTime5Min);
        }

        QMapIterator<QString, QStringList> j(qMap30Min);
        while (j.hasNext())
        {
            j.next();
            QString tofh_date = j.key();
            QStringList tofh_times = j.value();

            int count30Min = 0;
            QString bodyTime30Min;
            QString lastTime;

            foreach(auto time, tofh_times)
            {
                lastTime = time;
                bodyTime30Min.append(time);
                count30Min++;
            }

            if(count30Min)
            {
                QString lastTime5Min = qMapLastTime5Min[tofh_date];
                // Hour comparison
                if(lastTime5Min.left(2) == lastTime.left(2))
                {
                    int lastMin5Min = lastTime5Min.right(2).toInt();
                    QString lastMin30Min = lastTime.right(2);

                    // Date Comparison
                    if(tofh_date.right(4) == QDate::currentDate().toString("MMdd"))
                    {
                        // Minute comparison
                        if((lastMin30Min == "00" && lastMin5Min < 25) || (lastMin30Min == "30" && lastMin5Min < 55))
                        {
                            bodyTime30Min = bodyTime30Min.mid(0,bodyTime30Min.length()-4);
                            if(--count30Min)
                                lastTime = tofh_times.at(tofh_times.length() - 2);
                        }
                    }
                }

                if(count30Min)
                    makeTofh30Min(stack.stackCode, tofh_date, lastTime, count30Min, bodyTime30Min);
            }
        }
    }
}

QStringList TOFH::getCreateDateTime(QString stackCode, QString type)
{
    QStringList ret;
    QString qry;

    QString strBeginDateTime = "";
    QString strEndDateTime = "";
    QString option = "";
    QString stack = stackCode;
    QString startRange = "", endRange = "";

    if(type == "HAF")
        option = "AND _type='HAF'";
    else if(type == "FIV")
        option = "AND _type='FIV'";
        
    if(!m_bIsDump)
    {
        strBeginDateTime = QDateTime::currentDateTime().addDays(-3).toString("yyyyMMddhhmm");
        startRange = ">=";
        endRange = "<";

        qry = QString("SELECT _datetime FROM TOFH WHERE _stack='%1' %2 ORDER BY _datetime DESC LIMIT 1")
                        .arg(stack).arg(option);
        MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
        if (res != nullptr)
        {
            MYSQL_ROW row;
            while( (row=mysql_fetch_row(res)) != nullptr)
            {
                strBeginDateTime = row[0];
                startRange = ">";
            }
            mysql_free_result(res);

            strEndDateTime = QDateTime::currentDateTime().toString("yyyyMMddhhmm");
        }
    }
    else
    {
        QDateTime begin, end;
        stack = m_sStackCode;
        if(!stack.isEmpty())
        {
            GVAR->GetRemoteDate(stack, begin, end);
            startRange = ">=";
            endRange = "<=";

            strBeginDateTime = begin.toString("yyyyMMddhhmm");
            if(end.date() < QDate::currentDate())
                strEndDateTime = end.toString("yyyyMMddhhmm");
            else
            {
                end = QDateTime(QDate::currentDate().addDays(-1), QTime(23, 59));

                if (begin > end)
                    return ret;

                strEndDateTime = end.toString("yyyyMMddhhmm");
            }
        }
    }

    if(!stack.isEmpty())
    {
        qry = QString("SELECT _datetime FROM RAW WHERE _datetime %1 %2 AND _datetime %3 %4 AND _cmd='TODH'"
                            " AND _stack='%5' %6 ORDER BY _datetime ASC")
                            .arg(startRange).arg(strBeginDateTime).arg(endRange).arg(strEndDateTime)
                            .arg(stack).arg(option);
    //    qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);

        MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
        if (res != nullptr)
        {
            MYSQL_ROW row;
            while( (row=mysql_fetch_row(res)) != nullptr)
                ret.append(row[0]);

            mysql_free_result(res);
            ret.removeDuplicates();
        }
    }

    return ret;
}

void TOFH::makeTofh5Min(QString stackCode, QString createDate, QString createTime, int cnt, QString timdData)
{
    QByteArray tmpHeaderByteArr;
    QByteArray tmpBodyByteArr;

    tmpHeaderByteArr.append("TOFH");
    tmpHeaderByteArr.append(m_sysInfo.companyCode);
    tmpHeaderByteArr.append(stackCode);

    tmpBodyByteArr.append("FIV");
    tmpBodyByteArr.append(createDate);
    tmpBodyByteArr.append(QString::number(cnt).rightJustified(3, ' '));
    tmpBodyByteArr.append(timdData);

    int totalLen = tmpHeaderByteArr.length()
                 + tmpBodyByteArr.length()
                 + dwtype::E_TAIL_LEN + dwtype::E_TOTAL_LEN;

    tmpHeaderByteArr.append(QString::number(totalLen).rightJustified(4, ' '));

    QByteArray data;
    data.append(tmpHeaderByteArr);
    data.append(tmpBodyByteArr);

    unsigned short chkSum = dutil::getCRC16(data.data(), data.length());
    QByteArray qChkSum;
    data.append((chkSum & 0xFFFF) >> 8);
    data.append(chkSum & 0x00FF);

    QString strTable =(!m_bIsDump)?"TOFH":"DUMH_TOFH";

    size_t rawDataLen = static_cast<unsigned long>(data.length());
    char *rawData = static_cast<char*>(malloc(rawDataLen*2+1));
    m_dbMngr->hexString(rawData, data.data(), data.length());

    QStringList qryList;
    qryList.append(QString("INSERT IGNORE INTO %1 (_createtime, _datetime, _stack, _type, _rawData)"
                        " VALUES ('%2', '%3%4', '%5', 'FIV', '%6')")
                   .arg(strTable)
                   .arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz"))
                   .arg(createDate).arg(createTime)
                   .arg(stackCode).arg(rawData));


//        qDebug("%x ", *rawData);


//    qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);

    m_dbMngr->executeQuery(qryList);
    free(rawData);
}

void TOFH::makeTofh30Min(QString stackCode, QString createDate, QString createTime, int cnt, QString timdData)
{
    QByteArray tmpHeaderByteArr;
    QByteArray tmpBodyByteArr;

    tmpHeaderByteArr.append("TOFH");
    tmpHeaderByteArr.append(m_sysInfo.companyCode);
    tmpHeaderByteArr.append(stackCode);

    tmpBodyByteArr.append("HAF");
    tmpBodyByteArr.append(createDate);
    tmpBodyByteArr.append(QString::number(cnt).rightJustified(3, ' '));
    tmpBodyByteArr.append(timdData);

    int totalLen = tmpHeaderByteArr.length()
                 + tmpBodyByteArr.length()
                 + dwtype::E_TAIL_LEN + dwtype::E_TOTAL_LEN;

    tmpHeaderByteArr.append(QString::number(totalLen).rightJustified(4, ' '));

    QByteArray data;
    data.append(tmpHeaderByteArr);
    data.append(tmpBodyByteArr);

    unsigned short chkSum = dutil::getCRC16(data.data(), data.length());
    data.append((chkSum & 0xFFFF) >> 8);
    data.append(chkSum & 0x00FF);

    QString strTable =(!m_bIsDump)?"TOFH":"DUMH_TOFH";

    size_t rawDataLen = static_cast<unsigned long>(data.length());
    char *rawData = static_cast<char*>(malloc(rawDataLen*2+1));
    m_dbMngr->hexString(rawData, data.data(), data.length());

    QStringList qryList;
    qryList.append(QString("INSERT IGNORE INTO %1 (_createtime, _datetime, _stack, _type, _rawData)"
                        " VALUES ('%2', '%3%4', '%5', 'HAF', '%6')")
                   .arg(strTable)
                   .arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz"))
                   .arg(createDate).arg(createTime)
                   .arg(stackCode).arg(rawData));

//    qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);
    m_dbMngr->executeQuery(qryList);
    free(rawData);
}

void TOFH::appendSendData(QString qry)
{
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;

        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString id = row[0], rawData = row[1];
            QByteArray data = QByteArray::fromHex(rawData.toUtf8());
            m_qMap.insert(id.toInt(), data);
        }
        mysql_free_result(res);
    }
}

QMap<QString, QStringList> TOFH::getMissedTofhMinData(QString stackCode, QString type)
{
    QStringList dateTime = getCreateDateTime(stackCode, type);
    QMap<QString, QStringList> qMap;
    QString prevDate = "";
    QStringList time;

    foreach(auto dt, dateTime)
    {
        if(prevDate == "")
            prevDate=dt.left(8);

        if(prevDate != dt.left(8))
        {
            qMap[prevDate]=time;
            time.clear();
            prevDate = dt.left(8);
        }
        time.append(dt.right(4));
    }

    if(prevDate != "")
        qMap[prevDate]=time;

    return qMap;
}

void TOFH::generateTransData(bool isDump)
{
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

                QString qry = QString("SELECT _id, _rawData FROM TOFH WHERE _result=0"
                                       " AND _datetime >= %1 %2 AND _stack='%3' ORDER BY _datetime DESC")
                               .arg(curDt.addDays(-3).toString("yyyyMMddhhmm"))
                               .arg(sendOption).arg(stack.stackCode);

                appendSendData(qry);
            }
        }
    }
    else    //  pdum tranfer
    {
        QStringList qryList;
        m_bIsDump = true;
        qryList.append("DELETE FROM DUMH_TOFH;");
        m_dbMngr->executeQuery(qryList);
        createTOFH();

        QString option = "";
        if (!m_sStackCode.isEmpty())
        {
            QString cmdType = GVAR->GetRemoteType(m_sStackCode);
            if(cmdType == "FIV")
                option = " AND _type ='FIV'";
            else if(cmdType == "HAF")
                option = " AND _type ='HAF'";

            QString qry = QString("SELECT _id, _rawData FROM DUMH_TOFH WHERE _stack='%1' %2;")
                                    .arg(m_sStackCode).arg(option);
            qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);
            appendSendData(qry);
        }
        m_bIsDump = false;
    }
}

QMap<int, QByteArray>  TOFH::getSendMapData()
{
    return m_qMap;
}

void TOFH::resultUpdate(int id)
{
    QStringList qryList;
    qryList.append(QString("UPDATE TOFH SET _result = 1 WHERE _id = %1").arg(id));
    m_dbMngr->executeQuery(qryList);
}

void TOFH::resultUpdateDumpTable(int id)
{
    QStringList qryList;
    qryList.append(QString("UPDATE DUMH_TOFH SET _result = 1 WHERE _id = %1").arg(id));
    m_dbMngr->executeQuery(qryList);
}

int TOFH::getSize()
{
    return  m_qMap.size();
}
