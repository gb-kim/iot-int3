#include "PDUH.h"
#include "GlobalVariable.h"


PDUH::PDUH(PacketParser recvData)
{
    m_dbMngr = new DBMngr();
    mTDAH = new TDAH();
    st_PDUH pduh = recvData.getPDUH();
    QString stackCode = QString::fromStdString(recvData.getStack());

    for(int i=0;i<(int)sizeof(pduh.type);i++)
        m_sType = m_sType + pduh.type[i];

    for (int i = 0;i<(int)sizeof(pduh.beginDateTime); i++)
    {
        m_sBeginDate = m_sBeginDate + pduh.beginDateTime[i];
        m_sEndDate = m_sEndDate + pduh.endDateTime[i];
    }

    m_sBeginDate.push_front("20");
    m_sEndDate.push_front("20");
    QDateTime begin = QDateTime::fromString(m_sBeginDate, "yyyyMMddhhmm");
    QDateTime end = QDateTime::fromString(m_sEndDate, "yyyyMMddhhmm");

    if(end > QDateTime::currentDateTime())
        end = QDateTime::currentDateTime();

    GVAR->SetRemote(true);
    GVAR->SetRemoteDate(stackCode, begin, end);
    GVAR->SetRemoteType(stackCode, m_sType);

    QDateTime beginLimit = QDateTime::currentDateTime();
    if(begin < beginLimit.addDays(-30))
        begin = beginLimit;

    checkMissedData(begin, end);
    collectSendData();
    createSendData();
}

PDUH::~PDUH()
{
    m_dbMngr->close();
    delete m_dbMngr;
    delete mTDAH;
}

void PDUH::checkMissedData(QDateTime begin, QDateTime end)
{
    QString option = "", qry = "";
    QStringList result5MinList;
    QStringList result30MinList;

    QDateTime endLimit30Min = QDateTime::currentDateTime();
    qint64 end30Min = endLimit30Min.toSecsSinceEpoch();
    end30Min -= 1800;
    end30Min -= end30Min % 1800;
    endLimit30Min = QDateTime::fromSecsSinceEpoch(end30Min); 

    if(m_sType == "FIV")
    {
        option = "AND _type ='FIV'";

        while(begin <= end)
        {
            result5MinList.append(begin.toString("yyyyMMddhhmm"));
            begin = begin.addSecs(300);
        }

    }
    else if(m_sType == "HAF")
    {
        option = "AND _type ='HAF'";
        while(begin <= end)
        {
            QString datetime = begin.toString("yyyyMMddhhmm");
            if(begin <= endLimit30Min && (datetime.right(2) == "00" || datetime.right(2) == "30"))
                result30MinList.append(datetime);

            begin = begin.addSecs(300);
        }
    }
    else
    {
        while(begin <= end)
        {
            QString datetime = begin.toString("yyyyMMddhhmm");
            result5MinList.append(datetime);
            if(begin <= endLimit30Min && (datetime.right(2) == "00" || datetime.right(2) == "30"))
                result30MinList.append(datetime);

            begin = begin.addSecs(300);
        }
    }

    QString stack = GVAR->GetRemoteStack();

    qry = QString("SELECT _datetime, _type, _rawData, _id FROM RAW WHERE _datetime >= %1"
                           " AND _datetime <= %2"
                           " AND (_cmd <> 'TOFH' AND _cmd <> 'TNOH') %3 AND _stack='%4'"
                           " ORDER BY _datetime,_type DESC")
                   .arg(m_sBeginDate).arg(m_sEndDate).arg(option).arg(stack);

    qDebug() << QDateTime::currentDateTime().toString() << Q_FUNC_INFO << __LINE__ << qry;

    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;

        qDebug() << "30 Min" << result30MinList.length();
        qDebug() << "5 Min" << result5MinList.length();

        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString _datetime = row[0], _type = row[1];

            bool isEmpty = false;
            QString _rawData = row[2];
            QString _id = row[3];

            // 프레임에 Header 정보만 있고 Body(실질데이터)가 비어있을 때 기준 70 Bytes
            if (_rawData == "" || _rawData.size() < 71)
            {
                isEmpty = true;
                qry = QString("DELETE FROM RAW WHERE _id='%1'").arg(_id);

                m_dbMngr->executeSelectQuery(qry);
            }

            if (!isEmpty)
            {
                if(_type == "HAF")
                    result30MinList.removeOne(_datetime);
                else
                    result5MinList.removeOne(_datetime);
            }
        }
        mysql_free_result(res);

        qDebug() << "remove 30 Min" << result30MinList.length();
        qDebug() << "remove 5 Min" << result5MinList.length();


        foreach (QString dt, result5MinList)
            mTDAH->regenerateTDAH(5, QDateTime::fromString(dt, "yyyyMMddhhmm"), stack);

        GVAR->SetIsPoweredOff(false);

        foreach (QString dt, result30MinList)
            mTDAH->regenerateTDAH(30, QDateTime::fromString(dt, "yyyyMMddhhmm"), stack);
    }
}

void PDUH::collectSendData()
{
    QStringList qryList;
    qryList.append(QString("DELETE FROM DUMH"));
    m_dbMngr->executeQuery(qryList);

    QDateTime curDt = QDateTime::currentDateTime();

    qint64 end5Min = curDt.toSecsSinceEpoch();
    end5Min -= 300;
    end5Min -= end5Min % 300;
    QString endDate5Min = QDateTime::fromSecsSinceEpoch(end5Min).toString("yyyyMMddhhmm");

    qint64 end30Min = curDt.toSecsSinceEpoch();
    end30Min -= 1800;
    end30Min -= end30Min % 1800;
    QString endDate30Min = QDateTime::fromSecsSinceEpoch(end30Min).toString("yyyyMMddhhmm");

    if(m_sEndDate < endDate30Min)
        endDate30Min = m_sEndDate;

    if(m_sEndDate < endDate5Min)
        endDate5Min = m_sEndDate;

    m_qMap.clear();
    QString option = "", qry = "";
    if(m_sType == "FIV")
    {
        option = "AND _type ='FIV'";
        querySendData(option, endDate5Min);
    }
    else if(m_sType == "HAF")
    {
        option = "AND _type ='HAF'";
        querySendData(option, endDate30Min);
    }
    else
    {
        option = "AND _type ='FIV'";
        querySendData(option, endDate5Min);
        option = "AND _type ='HAF'";
        querySendData(option, endDate30Min);
    }
}

void PDUH::createSendData()
{
    QString qry = QString("SELECT _rawData FROM DUMH WHERE _result=0");
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;

        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString rawData = row[1];
            QByteArray _data = QByteArray::fromHex(rawData.toUtf8());
        }
        mysql_free_result(res);
    }
}

void PDUH::querySendData(QString option, QString endDate)
{
    QStringList qryList;
    QString qry = QString("SELECT _id, _rawData FROM RAW WHERE _datetime >= %1"
                        " AND _datetime <= %2"
                        " AND (_cmd <> 'TOFH' AND _cmd <> 'TNOH') %3 AND _stack='%4'"
                        " ORDER BY _datetime,_type DESC;")
                .arg(m_sBeginDate).arg(endDate).arg(option).arg(GVAR->GetRemoteStack());
    //    qDebug() << Q_FUNC_INFO << __LINE__ << qry;

    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;

        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString _id = row[0];
            QString rawData = row[1];

            qryList.append(convertTDUH(_id.toInt(), QByteArray::fromHex(rawData.toUtf8())));
        }
        m_dbMngr->executeQuery(qryList);
        mysql_free_result(res);
    }
}

QMap<int, QByteArray> PDUH::getSendMapData()
{
    return m_qMap;
}

void PDUH::resultUpdate(int id)
{
    QStringList qryList;
    qryList.append(QString("UPDATE RAW SET _result=1 WHERE _id=%1").arg(id));
    m_dbMngr->executeQuery(qryList);
}

QString PDUH::getCmdType()
{
    return m_sType;
}

QString PDUH::convertTDUH(int id, QByteArray data)
{
    QString ret;
    QByteArray TDUH = data.left(data.length() - 2);
    TDUH.replace("TDAH", "TDUH");
    TDUH.replace("TFDH", "TDUH");
    TDUH.replace("TODH", "TDUH");

    unsigned short chkSum = dutil::getCRC16(TDUH.data(), TDUH.length());
    TDUH.append((chkSum & 0xFFFF) >> 8);
    TDUH.append(chkSum & 0x00FF);

    size_t hashLen = static_cast<unsigned long>(TDUH.length());
    char *tduh = static_cast<char*>(malloc(hashLen*2+1));
    m_dbMngr->hexString(tduh, TDUH.data(), TDUH.length());

    m_qMap.insert(id, QByteArray::fromHex(tduh));
    ret = QString("INSERT INTO DUMH (_datetime, _rawData) VALUES ('%1', '%2')")
                   .arg(QDateTime::currentDateTime().toString("yyMMddhhmmss")).arg(tduh);

    free(tduh);
    return ret;
}
