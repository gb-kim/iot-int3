#ifndef MISSEDTODHTHREAD_H
#define MISSEDTODHTHREAD_H

#include "BaseThread.h"
#include "dw_types.h"
#include "BaseThread.h"
#include "TimeUtil.h"

#include "IOT_feature.h"
#include "ConfigMngr.h"
#include "GlobalVariable.h"

class MissedTodhThread : public BaseThread
{
public:
    MissedTodhThread();

public:
    void setCreateDateTime(QStringList listMissedDate);
    int startThread();

    static MissedTodhThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void missedTodh_thread();

    void createTODH();
    void createTofhData();

private:
    QStringList m_strListMissedDate;
};

#endif // MISSEDTODHTHREAD_H
