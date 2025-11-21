#ifndef DBCHECKTHREAD_H
#define DBCHECKTHREAD_H

#include <QDateTime>

#include "dw_types.h"
#include "BaseThread.h"
#include "TimeUtil.h"

#include "DBMngr.h"

class DBCheckThread : public BaseThread
{
private:
    DBCheckThread();
    ~DBCheckThread();

public:
    int startThread();

    static DBCheckThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void dbCheck_thread();

    void deleteOldData(QDateTime curDate);
    void createNewTable(QDateTime curDate);
    void removeOldCommFile(QDateTime curDt);

private:
    DBMngr *m_dbMngr;

};

#endif // DBCHECKTHREAD_H
