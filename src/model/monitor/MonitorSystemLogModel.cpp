#include "MonitorSystemLogModel.h"

MonitorSystemLogModel::MonitorSystemLogModel(QObject *parent) : QObject(parent)
{
    m_dbMngr = new DBMngr();

    for(int i=0;i<E_ERR_MAX;i++)
    {
        m_bErrState[i] = false;
        m_bErrDateTime[i] = "";
    }
}

MonitorSystemLogModel::~MonitorSystemLogModel()
{
    delete m_dbMngr;
}

MonitorSystemLogModel* MonitorSystemLogModel::getInstance()
{
    static MonitorSystemLogModel obj;
    return &obj;
}

void MonitorSystemLogModel::setErrAlarm(int errId)
{
    m_mtx.lock();
    if (m_bErrState[errId] != true)
    {
        m_bErrState[errId] = true;
        m_bErrDateTime[errId] = QDateTime::currentDateTime().toString("yyMMdd / hh:mm:ss");
        appendSystemLog(errId);
    }
    m_mtx.unlock();
    updateAlarmList();
}

void MonitorSystemLogModel::unsetErrAlarm(int errId)
{
    m_mtx.lock();
    if (m_bErrState[errId] != false)
    {
        m_bErrState[errId] = false;
        m_bErrDateTime[errId] = "";
        appendSystemLog(errId);
    }
    m_mtx.unlock();
    updateAlarmList();
}

void MonitorSystemLogModel::updateAlarmList()
{
    int32_t         cnt = 0;
    QStringList  lstAlarmName;
    QStringList  lstRisingTime;

    for (int32_t i = 0; i < E_ERR_MAX; i++)
    {
        if (m_bErrState[i] == true)
        {
            cnt++;
            if(i == E_ERR_SLAVE_COMM)
                lstAlarmName.append("슬레이브 통신 불량");
            else if(i == E_ERR_CT_OVER_VOLTAGE)
                lstAlarmName.append("CT 과전류");

            lstRisingTime.append(m_bErrDateTime[i]);
        }
    }
    m_nAlarmCount = cnt;
    m_nAlarmDate = lstRisingTime;
    m_nAlarmName = lstAlarmName;

    emit alarmCountChanged();
    emit alarmDateChanged();
    emit alarmNameChanged();
}

void MonitorSystemLogModel::appendSystemLog(int errId)
{
    QStringList qryList;
    qryList.append(QString("INSERT INTO SYSTEM_LOG (_datetime, _eventId)"
                           " VALUES ('%1', %2)")
                    .arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmss")).arg(errId));

    m_dbMngr->executeQuery(qryList);
}

void MonitorSystemLogModel::loadErrData()
{
    QString qry = QString("SELECT * FROM SYSTEM_LOG ORDER BY _id DESC");
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;

        m_nDataCount = 0;
        m_datetimeList.clear();
        m_errList.clear();

        st_system_info tmp;
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString errId = row[2];
            m_datetimeList.append(row[1]);
            if(errId.toInt() == E_ERR_SLAVE_COMM)
                m_errList.append("슬레이브 통신 불량");
            else if(errId.toInt() == E_ERR_CT_OVER_VOLTAGE)
                m_errList.append("CT 과전류");
            m_nDataCount++;
        }
        mysql_free_result(res);

        emit dataCountChanged();
    }
}

int MonitorSystemLogModel::getAlarmCount()
{
    return m_nAlarmCount;
}

QStringList MonitorSystemLogModel::getAlarmDate()
{
    return m_nAlarmDate;
}

QStringList MonitorSystemLogModel::getAlarmName()
{
    return m_nAlarmName;
}

int MonitorSystemLogModel::getDataCount()
{
    return m_nDataCount;
}

QStringList MonitorSystemLogModel::getDatetimeList()
{
    return m_datetimeList;
}

QStringList MonitorSystemLogModel::getErrList()
{
    return m_errList;
}

