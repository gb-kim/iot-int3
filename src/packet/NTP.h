#ifndef NTP_H
#define NTP_H

#include <QObject>
#include <QProcess>
#include <QDebug>

#include "IOT_feature.h"
#include "DBMngr.h"

#include "IFaceSingleton.h"

class NTP : public QObject
{
    Q_OBJECT
    enum{ E_RETRY_CNT = 1 };
public:
    NTP();
    ~NTP();

    void sync();
    bool isSyncedTime();

private:
    QProcess *m_qProc;

    int m_nRetryCnt;
    QString m_sNtpServerIp;
    DBMngr *m_dbMngr;
    bool m_bIsSynced;

private:
    void procCheckTime(QDateTime setDt);

    void removeUnnecessaryData(QDateTime setDt);

    void createNewUiTable(QDateTime setDt);
    void deleteOldData(QDateTime setDt);

public slots:
    void slotReadyReadStandardOutput();
    void slotReadyReadStandardError();
    void slotFinished(int, QProcess::ExitStatus);
    void slotError(QProcess::ProcessError);

signals:




};

#endif // NTP_H
