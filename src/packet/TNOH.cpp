#include "TNOH.h"

TNOH::TNOH(QString stackCode) : m_sStackCode(stackCode)
{
    m_dbMngr = new DBMngr();
    m_qMap.clear();
}

TNOH::~TNOH()
{
    m_dbMngr->close();
    delete m_dbMngr;
}


void TNOH::generateTransData()
{
    QStringList qryList;
    qryList.append(QString("DELETE FROM DUMH_TNOH"));
    m_dbMngr->executeQuery(qryList);
    qryList.clear();
    m_qMap.clear();

    if(!m_sStackCode.isEmpty())
    {
        QDateTime begin, end;
        GVAR->GetRemoteDate(m_sStackCode, begin, end);

        QString qry = QString("SELECT _id, _rawData FROM RAW WHERE _datetime >= %1"
                            " AND _datetime <= %2 AND _stack='%3'"
                            " AND _cmd = 'TNOH'"
                            " ORDER BY _datetime ASC")
                    .arg(begin.toString("yyyyMMddhhmm")).arg(end.toString("yyyyMMddhhmm"))
                    .arg(m_sStackCode);

    //    qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);

        MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
        if (res != nullptr)
        {
            MYSQL_ROW row;
            while( (row=mysql_fetch_row(res)) != nullptr)
            {
                QString _id = row[0];
                QString _rawData = row[1];

                m_qMap.insert(_id.toInt(), QByteArray::fromHex(_rawData.toUtf8()));
                qryList.append(QString("INSERT INTO DUMH_TNOH (_datetime, _rawData) VALUES ('%1', '%2')")
                            .arg(QDateTime::currentDateTime().toString("yyMMddhhmmss")).arg(_rawData));
            }
            m_dbMngr->executeQuery(qryList);
            mysql_free_result(res);

            // insertTransData();
        }
    }
}

void TNOH::insertTransData()
{
    QString qry =  QString("SELECT _id, _rawData FROM DUMH_TNOH WHERE _result=0");
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        m_qMap.clear();
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString id = row[0], data = row[1];
            m_qMap.insert(id.toInt(), QByteArray::fromHex(data.toUtf8()));
        }
    }
}

QMap<int, QByteArray> TNOH::getSendMapData()
{
    return m_qMap;
}

int TNOH::getSize()
{
    return  m_qMap.size();
}

void TNOH::resultUpdate(int id)
{
    QStringList qryList;

    qryList.append(QString("UPDATE RAW SET _result=1 WHERE _id=%1").arg(id));

    m_dbMngr->executeQuery(qryList);
}
