#ifndef MISSEDTODTTHREAD_H
#define MISSEDTODTTHREAD_H

#include "BaseThread.h"
#include "dw_types.h"
#include "BaseThread.h"
#include "TimeUtil.h"

#include "IOT_feature.h"
#include "ConfigMngr.h"
#include "GlobalVariable.h"

class MissedTodtThread : public BaseThread
{
    enum{ E_MISSED_DATE_PERIOD = 30 };
public:
    MissedTodtThread();

public:
    void setCreateDateTime(QStringList listMissedDate);
    int startThread();

    static MissedTodtThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void missedTodt_thread();

    void createTODT();

private:
    QStringList m_strListMissedDate;
};

#endif // MISSEDTODTTHREAD_H
