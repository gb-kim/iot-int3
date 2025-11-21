#ifndef WORKERTHREAD_H
#define WORKERTHREAD_H

#include "dw_types.h"
#include "BaseThread.h"
#include "TimeUtil.h"

#include "ClientObject.h"

//#include "TDAT.h"
//#include "TDDD.h"
#include "NTP.h"

class WorkerThread : public BaseThread
{
private:
    WorkerThread();
    ~WorkerThread();

public:
    int startThread();

    static WorkerThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void worker_thread();
    void getInitInfo();

    void checkTDAH(struct tm ltime);
    void checkTDDH(struct tm ltime);
    void checkMissedData();
    void backupConfig(struct tm ltime);

    void watchdog();

private:
    TimeTick         m_tickCurDateTime;
    TDAH* mTDAH;
    TDDH* mTDDH;

    // Avoid duplicate transmissions.
    bool m_bIsSended;

    // Avoid duplicate crate TDAH.
    bool m_bIsCreatedTDAH;

    // Avoid duplicate crate TDDH.
    bool m_bIsCreatedTDDH;

    bool m_bIsExistItems;
    
    // Avoid duplicate backup config.
    bool m_bBackupFlag;
};

#endif // WORKERTHREAD_H
