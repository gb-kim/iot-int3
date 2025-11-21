#include "MonitorHistoryModel.h"

MonitorHistoryModel::MonitorHistoryModel(QObject *parent) : QObject(parent)
{
    m_dbMngr = new DBMngr();
}

MonitorHistoryModel::~MonitorHistoryModel()
{
    delete m_dbMngr;
}

void MonitorHistoryModel::readHistoryData()
{
    QString qry = QString("SELECT * FROM HISTORY ORDER BY _id DESC");
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;

        m_arrDateTime.clear();
        m_arrDirection.clear();
        m_arrCtx.clear();

        st_system_info tmp;
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString _rawData = row[2];
            m_arrDateTime.append(row[1]);
            m_arrDirection.append("RX");
            m_arrCtx.append(QByteArray::fromHex(_rawData.toUtf8()));
        }
        mysql_free_result(res);
        m_nTotalCnt = m_arrDateTime.length();

        emit totalCntChanged();
    //    emit datetimeChanged();
    //    emit directionListChanged();
    //    emit ctxListChanged();

    }
}


MonitorHistoryModel* MonitorHistoryModel::getInstance()
{
    static MonitorHistoryModel  obj;
    return &obj;
}

int MonitorHistoryModel::getTotalCnt()
{
    return m_nTotalCnt;
}

QStringList MonitorHistoryModel::getDatetimeList()
{
    return m_arrDateTime;
}

QStringList MonitorHistoryModel::getDirectionList()
{
    return m_arrDirection;
}

QStringList MonitorHistoryModel::getCtxList()
{
    return m_arrCtx;
}
