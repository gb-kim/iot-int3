#include "NTP.h"
#include "LogUtil.h"
#include "ConfigMngr.h"
#include "MonitorCommModel.h"
#include "ClientObject.h"
#include "MissedDataObject.h"

NTP::NTP()
{
    m_dbMngr = new DBMngr();
    m_qProc = new QProcess;
    m_bIsSynced = false;
    connect(m_qProc, SIGNAL(readyReadStandardOutput()), this, SLOT(slotReadyReadStandardOutput()));
    connect(m_qProc, SIGNAL(readyReadStandardError()), this, SLOT(slotReadyReadStandardError()));
    connect(m_qProc, SIGNAL(finished(int, QProcess::ExitStatus)), this, SLOT(slotFinished(int, QProcess::ExitStatus)));
    connect(m_qProc, SIGNAL(error(QProcess::ProcessError)), this, SLOT(slotError(QProcess::ProcessError)));
}

NTP::~NTP()
{
    m_dbMngr->close();
    delete m_dbMngr;
    delete m_qProc;
}

void NTP::sync()
{

//    QString cmd = QString("ntpdate time.bora.net");
//    QString cmd = QString("ntpdate -d time.bora.net");
//    QString cmd = QString("ntpdate -d %1").arg(sysInfo.ntpIp);

    m_bIsSynced = false;

    st_system_info sysInfo = CONFIG->getSystemInfo();
    m_sNtpServerIp = sysInfo.ntpIp;
    if(m_sNtpServerIp != "")
    {
        QString cmd = QString("rdate -p %1").arg(m_sNtpServerIp);
        LOG_NETW("--[NTP SYNC]");
        MonitorCommModel::getInstance()->setCommunicationData("NTP", "SYNC", 4);
        m_nRetryCnt = 0;
        m_qProc->start(cmd);
        m_qProc->waitForFinished();
    }
}

bool NTP::isSyncedTime()
{
    return m_bIsSynced;
}

void NTP::procCheckTime(QDateTime setDt)
{
    deleteOldData(setDt);
    createNewUiTable(setDt);
}

void NTP::removeUnnecessaryData(QDateTime setDt)
{
    QStringList qryList;
    qint64 iSetDt, iEnd5Min, iEnd30Min;
    QString end5Min, end30Min;
    bool withoutRemainder5Min = false;
    bool withoutRemainder30Min = false;

    iSetDt = setDt.toSecsSinceEpoch();

    if (!(iSetDt % 300))
        withoutRemainder5Min = true;

    if (withoutRemainder5Min)
        iEnd5Min = iSetDt - 300;
    else
        iEnd5Min = iSetDt;

    iEnd5Min -= iEnd5Min % 300;
    end5Min = QDateTime::fromSecsSinceEpoch(iEnd5Min).toString("yyyyMMddhhmm");

    if (!(iSetDt % 1800))
        withoutRemainder30Min = true;

    if (withoutRemainder30Min)
        iEnd30Min = iSetDt - 1800;
    else
        iEnd30Min = iSetDt;

    iEnd30Min -= iEnd30Min % 1800;
    end30Min = QDateTime::fromSecsSinceEpoch(iEnd30Min).toString("yyyyMMddhhmm");

    // WorkerThread에서 5분 단위마다 0초 ~ 3초 사이에 자료를 생성하므로
    // 00분, 05분, 10분, ..., 55분으로 시간 변경 시 곧바로 5분 전 데이터를 생성하기 때문에
    // 변경할 시간 이전 시간 단위의 자료까지 지워야 한다
    // 설정 단위가 5분 단위로 나누어 떨어지지 않거나, 초 단위 설정이 있을 경우는
    // 해당 시간 단위 자료까지만 지운다
    qryList.append(QString("DELETE FROM RAW WHERE _datetime >= %1 AND _type='FIV'").arg(end5Min));
    qryList.append(QString("DELETE FROM RAW WHERE _datetime >= %1 AND _type='HAF'").arg(end30Min));
    qryList.append(QString("DELETE FROM TOFH WHERE _datetime >= %1 AND _type='FIV'").arg(end5Min));
    qryList.append(QString("DELETE FROM TOFH WHERE _datetime >= %1 AND _type='HAF'").arg(end30Min));
    qryList.append(QString("DELETE FROM TDDH WHERE _datetime >= %1 AND _type='FIV'").arg(end5Min));
    qryList.append(QString("DELETE FROM TDDH WHERE _datetime >= %1 AND _type='HAF'").arg(end30Min));
    qryList.append(QString("DELETE FROM UI_5MIN WHERE _datetime >= %1").arg(end5Min));
    qryList.append(QString("DELETE FROM UI_30MIN WHERE _datetime >= %1").arg(end30Min));
    // 5초 자료는 5분 자료 만들기에 사용되기 때문에 설정시간 이후로 삭제
    qryList.append(QString("DELETE FROM UI_5SEC_%1 WHERE _datetime > %2").arg(setDt.toString("yyyyMMdd")).arg(setDt.toString("yyyyMMddhhmmss")));

    foreach(auto s, qryList)
        qDebug() << Q_FUNC_INFO << __LINE__ << s;

    m_dbMngr->executeQueryNonblock(qryList);
}

void NTP::slotReadyReadStandardOutput()
{
    QByteArray newData = m_qProc->readAllStandardOutput();
    qDebug() << Q_FUNC_INFO << __LINE__ << newData;

    LOG_NETW("--NTP %s ", newData.data());
    MonitorCommModel::getInstance()->setCommunicationData("NTP", newData.data(), newData.length());

    QDateTime curDateTime = QDateTime::currentDateTime();
//    QDateTime setDateTime = QDateTime::fromString(newData, Qt::TextDate);
    QString dt = QDateTime::fromString(newData, Qt::TextDate).toString("yyyy-MM-dd hh:mm:ss");

    QDateTime setDt = QDateTime::fromString(dt, "yyyy-MM-dd hh:mm:ss");
    qDebug() << Q_FUNC_INFO << __LINE__ <<  "\nFrom DateTime: " << curDateTime << "\nTo DateTime: " << setDt;

//    quint64 curDt = curDateTime.toSecsSinceEpoch();
//    quint64 setDt = setDateTime.toSecsSinceEpoch();

//    int a = setDt - curDt;
//    int b = curDt - setDt;

    // 5분 이상 차이 날 경우만 시간 변경.
//    if((a > 300) || (b > 300))
    // {
    if (setDt.isValid())
    {
        // 5초 이내 연속 변경 시 sleep 함수에서 비정상 동작이 발생하여 프로그램 재시작
        if(qAbs(setDt.secsTo(curDateTime)) < 5)
            return;
        
        for (int i=0; i<dwtype::STACK_MAX; i++)
            GVAR->SetTimeReset(i, true);

        CONFIG->setDbBlock();
        sleep(3);

        // 변경된 시간 만큼 DB 데이터 삭제 or 전원단절로 추가 필요.
        procCheckTime(setDt);

        // Into the past
        if(setDt.toSecsSinceEpoch() <= curDateTime.toSecsSinceEpoch())
            removeUnnecessaryData(setDt);

        CONFIG->setDbUnBlock();

#if (!F_RUN_ON_WINDOWS)
        system(QString("date -s '%1'").arg(dt).toUtf8());
        system(QString("hwclock -w -u /dev/rtc0").toUtf8());
#endif

        for (int i=0; i<dwtype::STACK_MAX; i++)
            GVAR->SetTimeReset(i, false);

        GVAR->SetTimeReset5Sec(true);
        GVAR->SetTimeResetCurDt(curDateTime);
        GVAR->SetMissedDataFlag(true);
    }
    // }
}

void NTP::slotReadyReadStandardError()
{
    QByteArray newData = m_qProc->readAllStandardError();
    qDebug() << Q_FUNC_INFO << __LINE__ << newData;
    LOG_NETW("--NTP %s ", newData.data());
    MonitorCommModel::getInstance()->setCommunicationData("NTP", newData.data(), newData.length());
}

void NTP::slotFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    qDebug() << Q_FUNC_INFO << __LINE__ << exitCode << exitStatus;
    if(exitCode == 1)
    {
        if(m_nRetryCnt < 1)
        {
            m_nRetryCnt++;
            QString cmd = QString("rdate -p %1").arg(m_sNtpServerIp);
            LOG_NETW("--NTP SYNC");
            MonitorCommModel::getInstance()->setCommunicationData("NTP", "SYNC", 4);
            m_qProc->start(cmd);
            m_qProc->waitForFinished();
        }
        else
        {
            qDebug() << Q_FUNC_INFO << __LINE__ << "TTIM";
            CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TTIM);
        }
    }
}

void NTP::slotError(QProcess::ProcessError error)
{
    qDebug() << Q_FUNC_INFO << __LINE__ << error;
//    m_qProc->kill();
}

void NTP::createNewUiTable(QDateTime setDt)
{
    QDate oldDt = setDt.addDays(-31).date();
    QDate newDt = setDt.date();

    while(oldDt != newDt)
    {
        QStringList qryList;
        qryList.append(CREATE_TBL_UI_SEC(newDt.toString("yyyyMMdd")));
        m_dbMngr->executeQueryNonblock(qryList);
        newDt = newDt.addDays(-1);
    }
}

void NTP::deleteOldData(QDateTime setDt)
{
    QStringList qryList;

    qryList.append(QString("DELETE FROM RAW WHERE _datetime < '%1%2'")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM RAW WHERE _datetime > '%1'")
                   .arg(setDt.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM RAW_DISP WHERE _datetime < '%1%2'")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM RAW_DISP WHERE _datetime > '%1'")
                   .arg(setDt.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM DUMP WHERE _datetime < '%1%2'")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM DUMP WHERE _datetime > '%1'")
                   .arg(setDt.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM HISTORY WHERE _datetime < '%1%2'")
                   .arg(setDt.addDays(-31).toString("yyMMdd")).arg("000000"));

    qryList.append(QString("DELETE FROM HISTORY WHERE _datetime > '%1%2'")
                   .arg(setDt.toString("yyMMddhhmm")).arg("0000"));

    qryList.append(QString("DELETE FROM TDDD WHERE _datetime < '%1'")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")));

    qryList.append(QString("DELETE FROM TDDD WHERE _datetime > '%1'")
                   .arg(setDt.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM TOFF WHERE _datetime < '%1%2'")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM TOFF WHERE _datetime > '%1'")
                   .arg(setDt.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM UI_5MIN WHERE _datetime < '%1%2'")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM UI_5MIN WHERE _datetime > '%1'")
                   .arg(setDt.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM UI_30MIN WHERE _datetime < '%1%2'")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM UI_30MIN WHERE _datetime > '%1'")
                   .arg(setDt.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM DUMH WHERE _datetime < '%1%2'")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM DUMH WHERE _datetime > '%1'")
                   .arg(setDt.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM TDDH WHERE _datetime < '%1'")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")));

    qryList.append(QString("DELETE FROM TDDH WHERE _datetime > '%1'")
                   .arg(setDt.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM TOFH WHERE _datetime < '%1%2'")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM TOFH WHERE _createtime > '%1'")
                   .arg(setDt.toString("yyyyMMddhhmm")));

    qryList.append(QString("DROP TABLE IF EXISTS UI_5SEC_%1")
                   .arg(setDt.addDays(-31).toString("yyyyMMdd")));

    qryList.append(QString("DELETE FROM UI_5SEC_%1 WHERE _datetime >= '%2'")
                   .arg(setDt.toString("yyyyMMdd")).arg(setDt.toString("yyyyMMddhhmmss")));

    QStringList tmp = m_dbMngr->getTableList("UI_5SEC");
    foreach (auto tbl, tmp)
    {
        QDate date = QDate::fromString(tbl.right(8), "yyyyMMdd");
        if((date < setDt.addDays(-31).date())
            || (date > setDt.date()))
        {
            qryList.append(QString("DROP TABLE IF EXISTS UI_5SEC_%1")
                           .arg(date.toString("yyyyMMdd")));
        }
    }

    m_dbMngr->executeQueryNonblock(qryList);
}
