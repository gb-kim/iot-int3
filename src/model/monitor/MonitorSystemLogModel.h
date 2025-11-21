#ifndef MONITORSYSTEMLOG_H
#define MONITORSYSTEMLOG_H

#include <QObject>
#include <QDateTime>
#include <QTextStream>
#include <QFile>
#include <QDebug>
#include <QMutex>

#include "DBMngr.h"

class MonitorSystemLogModel : public QObject
{
public:
    enum{
        E_ERR_SLAVE_COMM,
        E_ERR_CT_OVER_VOLTAGE,
//        E_NOTI_FW_UPDATE,
//        E_NOTI_ITEM_CHAGNED,
//        E_NOTI_VPN_CHANGED,
        E_ERR_MAX
    };

    Q_OBJECT
    Q_PROPERTY(int          alarmCount   READ getAlarmCount     NOTIFY alarmCountChanged)
    Q_PROPERTY(QStringList  alarmDate    READ getAlarmDate      NOTIFY alarmDateChanged)
    Q_PROPERTY(QStringList  alarmName    READ getAlarmName      NOTIFY alarmNameChanged)

    Q_PROPERTY(int dataCount READ getDataCount NOTIFY dataCountChanged)
    Q_PROPERTY(QStringList datetimeList READ getDatetimeList NOTIFY datetimeListChanged)
    Q_PROPERTY(QStringList errList READ getErrList NOTIFY errListChanged)

public:
    Q_INVOKABLE void loadErrData();

private:
    explicit MonitorSystemLogModel(QObject *parent = nullptr);
    ~MonitorSystemLogModel();

public:
    static MonitorSystemLogModel* getInstance();

    void setErrAlarm(int errId);
    void unsetErrAlarm(int errId);

    int getAlarmCount();
    QStringList getAlarmDate();
    QStringList getAlarmName();

    int getDataCount();
    QStringList getDatetimeList();
    QStringList getErrList();

private:
    void appendSystemLog(int errId);
    void updateAlarmList();

private:
    QMutex m_mtx;
    DBMngr* m_dbMngr;

    int m_nAlarmCount;
    QStringList m_nAlarmDate;
    QStringList m_nAlarmName;

    int m_nDataCount;
    QStringList m_datetimeList;
    QStringList m_errList;

    bool m_bErrState[E_ERR_MAX];
    QString m_bErrDateTime[E_ERR_MAX];

signals:
    void alarmCountChanged();
    void alarmDateChanged();
    void alarmNameChanged();

    void dataCountChanged();
    void datetimeListChanged();
    void errListChanged();

};

#endif // MONITORSYSTEMLOG_H

