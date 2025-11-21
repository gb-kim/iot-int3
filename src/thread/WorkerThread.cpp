#include "WorkerThread.h"
#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <QDebug>
#include <QList>
#include <QDateTime>

#include "dw_features.h"
#include "dw_types.h"
#include "LogUtil.h"
#include "TimeUtil.h"
#include "StrUtil.h"
#include "CalUtil.h"
#include "NumUtil.h"
#include "CommonModel.h"
#include "GlobalVariable.h"
#include "PacketType.h"
#include "MissedDataObject.h"

#include "MonitorSystemLogModel.h"

#if F_RUN_ON_AGAING_TEST_MODE
#include "PSET.h"
#include <QTime>
#endif

WorkerThread::WorkerThread()
{
    mTDAH = new TDAH();
    mTDDH = new TDDH();

    m_bIsSended = false;
    m_bIsCreatedTDAH = false;
    m_bIsCreatedTDDH = false;

    m_bIsExistItems = false;

    getInitInfo();
}

WorkerThread::~WorkerThread()
{
    delete mTDAH;
    delete mTDDH;
}

int WorkerThread::startThread()
{
    return start(WorkerThread::thread_fn, this);
}

WorkerThread* WorkerThread::getInstance()
{
    static WorkerThread  obj;
    return &obj;
}

void* WorkerThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    WorkerThread *pInst = static_cast<WorkerThread*>(arg);
    pInst->worker_thread();

    return nullptr;
}

void WorkerThread::worker_thread()
{
    DPRINTF("worker thread has been started. \r\n");

    time_t     now;
    struct tm  ltime;

    while(m_bStarted)
    {
        time(&now);
        dutil::localtime_r(&now, &ltime);

        if(CONFIG->isChangedSysInfo() || CONFIG->isChangedItemInfo(0x04))
            getInitInfo();

        checkTDAH(ltime);
        checkTDDH(ltime);
        checkMissedData();
        backupConfig(ltime);
        usleep(1000 * 1000 * 1);  // wait for 1 sec
    }

    return;
}

void WorkerThread::getInitInfo()
{
    if(CONFIG->getItemInfoAlt().length() > 0)
        m_bIsExistItems = true;
    else
        m_bIsExistItems = false;
}

void WorkerThread::checkTDAH(struct tm ltime)
{
    if(m_bIsExistItems)
    {
        if((((ltime.tm_min % 5) == 0) && (ltime.tm_sec < 3))
                && (!m_bIsCreatedTDAH))
        {
            m_bIsCreatedTDAH = true;
            mTDAH->createTDAH(QDateTime::currentDateTime().addSecs(-300));
            GVAR->SetIsPoweredOff(false);
            watchdog();
        }
        else if(((ltime.tm_min % 5) != 0) && (ltime.tm_sec > 3))
            m_bIsCreatedTDAH = false;
    }
}


void WorkerThread::checkTDDH(struct tm ltime)
{
    if(((ltime.tm_hour == 0) && (ltime.tm_min == 1))
            && (!m_bIsCreatedTDDH))
    {
        m_bIsCreatedTDDH = true;
        mTDDH->createTDDH();
    }
    else if(!(ltime.tm_min == 1))
        m_bIsCreatedTDDH = false;
}

void WorkerThread::checkMissedData()
{
    if (GVAR->GetMissedDataFlag())
    {
        GVAR->SetMissedDataFlag(false);
        MissedDataObject::createMissedObject();
    }
}

void WorkerThread::backupConfig(struct tm ltime)
{
    // once a day
    if(((ltime.tm_hour == 23) && (ltime.tm_min == 57))
            && (!m_bBackupFlag))
    {
        m_bBackupFlag = true;
        

        if (QFile::exists(JSON_CFG_FILE_PATH))
        {
            QString cmd;
            cmd.append(QString("cp %1 %1_daily.bak").arg(JSON_CFG_FILE_PATH));
            system(cmd.toUtf8());
        }

        if (QFile::exists(JSON_STACK_CFG_FILE_PATH))
        {
            QString cmd;
            cmd.append(QString("cp %1 %1_daily.bak").arg(JSON_STACK_CFG_FILE_PATH));
            system(cmd.toUtf8());
        }

        if (QFile::exists(JSON_ITEM_CFG_FILE_PATH))
        {
            QString cmd;
            cmd.append(QString("cp %1 %1_daily.bak").arg(JSON_ITEM_CFG_FILE_PATH));
            system(cmd.toUtf8());
        }

        if (QFile::exists(JSON_AI_CFG_FILE_PATH))
        {
            QString cmd;
            cmd.append(QString("cp %1 %1_daily.bak").arg(JSON_AI_CFG_FILE_PATH));
            system(cmd.toUtf8());
        }

        if (QFile::exists(JSON_TEMP_ETC_CFG_FILE_PATH))
        {
            QString cmd;
            cmd.append(QString("cp %1 %1_daily.bak").arg(JSON_TEMP_ETC_CFG_FILE_PATH));
            system(cmd.toUtf8());
        }
    }
    else if(!(ltime.tm_min == 57))
        m_bBackupFlag = false;
}

void WorkerThread::watchdog()
{
    QFile* pFile = new QFile("/app/bin/WorkerThread");
    if(pFile->open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        pFile->write("1");
    }

    pFile->close();
    delete pFile;

}
