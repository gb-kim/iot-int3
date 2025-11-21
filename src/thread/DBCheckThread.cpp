#include "DBCheckThread.h"

#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <QDebug>
#include <QList>
#include <QDateTime>
#include <string>

#include "LogUtil.h"
#include "FileUtil.h"

DBCheckThread::DBCheckThread()
{
    m_dbMngr = new DBMngr();
}

DBCheckThread::~DBCheckThread()
{
    delete m_dbMngr;
}

int DBCheckThread::startThread()
{
    return start(DBCheckThread::thread_fn, this);
}

DBCheckThread* DBCheckThread::getInstance()
{
    static DBCheckThread  obj;
    return &obj;
}

void* DBCheckThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    DBCheckThread *pInst = static_cast<DBCheckThread*>(arg);
    pInst->dbCheck_thread();

    return nullptr;
}

void DBCheckThread::dbCheck_thread()
{
    DPRINTF("db check thread has been started. \r\n");

    QDateTime curDt = QDateTime::currentDateTime();
    //  1. delete data older than 30 days
    deleteOldData(curDt);

    //  2. remove old communication file
    removeOldCommFile(curDt);

    while(m_bStarted)
    {
        curDt = QDateTime::currentDateTime();

        if(curDt.toString("hhmm") == "2359")
        {
            //  1. delete data older than 30 days
            deleteOldData(curDt);

            //  2. create new Table
            createNewTable(curDt);

            //  3. remove old communication file
            removeOldCommFile(curDt);
        }
        usleep(1000 * 1000 * 55);  // wait for 55 sec
    }

    return;
}


void DBCheckThread::deleteOldData(QDateTime curDate)
{
    QStringList qryList;

    qryList.append(QString("DELETE FROM RAW WHERE _datetime < '%1%2'")
                   .arg(curDate.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM RAW WHERE _datetime > '%1'")
                   .arg(curDate.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM RAW_DISP WHERE _datetime < '%1%2'")
                   .arg(curDate.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM RAW_DISP WHERE _datetime > '%1'")
                   .arg(curDate.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM DUMP WHERE _datetime < '%1%2'")
                   .arg(curDate.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM DUMP WHERE _datetime > '%1'")
                   .arg(curDate.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM HISTORY WHERE _datetime < '%1%2'")
                   .arg(curDate.addDays(-31).toString("yyMMdd")).arg("000000"));

    qryList.append(QString("DELETE FROM HISTORY WHERE _datetime > '%1%2'")
                   .arg(curDate.toString("yyMMddhhmm")).arg("0000"));

    qryList.append(QString("DELETE FROM UI_5MIN WHERE _datetime < '%1%2'")
                   .arg(curDate.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM UI_5MIN WHERE _datetime > '%1'")
                   .arg(curDate.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM UI_30MIN WHERE _datetime < '%1%2'")
                   .arg(curDate.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM UI_30MIN WHERE _datetime > '%1'")
                   .arg(curDate.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM DUMH WHERE _datetime < '%1%2'")
                   .arg(curDate.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM DUMH WHERE _datetime > '%1'")
                   .arg(curDate.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM TDDH WHERE _datetime < '%1'")
                   .arg(curDate.addDays(-31).toString("yyyyMMdd")));

    qryList.append(QString("DELETE FROM TDDH WHERE _datetime > '%1'")
                   .arg(curDate.toString("yyyyMMddhhmm")));

    qryList.append(QString("DELETE FROM TOFH WHERE _datetime < '%1%2'")
                   .arg(curDate.addDays(-31).toString("yyyyMMdd")).arg("0000"));

    qryList.append(QString("DELETE FROM TOFH WHERE _createtime > '%1'")
                   .arg(curDate.toString("yyyyMMddhhmm")));

    qryList.append(QString("DROP TABLE IF EXISTS UI_5SEC_%1")
                   .arg(curDate.addDays(-31).toString("yyyyMMdd")));

    qryList.append(QString("DELETE FROM UI_5SEC_%1 WHERE _datetime >= '%2'")
                   .arg(curDate.toString("yyyyMMdd")).arg(curDate.toString("yyyyMMddhhmmss")));

    QStringList tmp = m_dbMngr->getTableList("UI_5SEC");

    foreach (auto tbl, tmp)
    {
        QDate date = QDate::fromString(tbl.right(8), "yyyyMMdd");
        if((date < curDate.addDays(-31).date())
                || (date > curDate.date()))
        {
            qryList.append(QString("DROP TABLE IF EXISTS UI_5SEC_%1")
                           .arg(date.toString("yyyyMMdd")));
        }
    }

    qryList.append(QString("DELETE FROM SYSTEM_LOG WHERE _datetime < '%1'")
                   .arg(curDate.addDays(-180).toString("yyyyMMddhhmm")));

    m_dbMngr->executeQuery(qryList);
}

void DBCheckThread::createNewTable(QDateTime curDate)
{
    QStringList qryList;
    qryList.append(CREATE_TBL_UI_SEC(curDate.addDays(1).toString("yyyyMMdd")));
    m_dbMngr->executeQuery(qryList);
}

void DBCheckThread::removeOldCommFile(QDateTime curDt)
{
    std::string file;
    std::string file1;
#ifndef FEATURE_DESKTOP
    file = "/app/log/vpn_" + curDt.addDays(-31).toString("yyyy_MM_dd").toStdString() + ".txt";
    file1 = "/app/log/iot_data_" + curDt.addDays(-31).toString("yyyyMMdd").toStdString() + ".txt";
#else
    file = "./log/vpn_" + curDt.addDays(-31).toString("yyyy_MM_dd").toStdString() + ".txt";
    file1 = "/app/log/iot_data_" + curDt.addDays(-31).toString("yyyyMMdd").toStdString() + ".txt";
#endif
    LogUtil::GetInstance()->RemoveOldLog(file, 0);
    LogUtil::GetInstance()->RemoveOldLog(file1, 0);

    // 날짜 변경 테스트로 인한 불필요 파일 제거.
    file = "/app/log/vpn_" + curDt.addDays(1).toString("yyyy_MM_dd").toStdString() + ".txt";
    file1 = "/app/log/iot_data_" + curDt.addDays(1).toString("yyyyMM_d").toStdString() + ".txt";
    LogUtil::GetInstance()->RemoveOldLog(file, 0);
    LogUtil::GetInstance()->RemoveOldLog(file1, 0);

}
