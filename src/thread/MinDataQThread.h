#ifndef MINDATAQTHREAD_H
#define MINDATAQTHREAD_H

#include <QObject>
#include <QThread>
#include "IOT_feature.h"
#include "DBMngr.h"

#include "TDAH.h"
#include "TDDH.h"
#include "TOFH.h"

class MinDataQThread : public QThread
{
    enum { E_MISSED_DATE_PERIOD = 3 };

    Q_OBJECT
public:
    MinDataQThread(int idx);
    ~MinDataQThread();

private:
    void createTddhData();
    void createTofhData();
    void createTodhData();

protected:
    void run() override;

private:
    int m_nId;
    TDAH *mTDAH;
    TDDH *mTDDH;
    TOFH *mTOFH;

    st_system_info m_sysInfo;
    st_stack_info m_stackInfo;
    QList<st_item_info> m_listItems;

signals:

};

#endif // MINDATAQTHREAD_H
