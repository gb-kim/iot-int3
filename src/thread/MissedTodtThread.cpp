#include "MissedTodtThread.h"
#include "LogUtil.h"
#include "ClientObject.h"

MissedTodtThread::MissedTodtThread()
{

}

int MissedTodtThread::startThread()
{
    return start(MissedTodtThread::thread_fn, this);
}

void MissedTodtThread::setCreateDateTime(QStringList listMissedDate)
{
    m_strListMissedDate = listMissedDate;
}

MissedTodtThread* MissedTodtThread::getInstance()
{
    static MissedTodtThread  obj;
    return &obj;
}

void* MissedTodtThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    MissedTodtThread *pInst = static_cast<MissedTodtThread*>(arg);
    pInst->missedTodt_thread();

    return nullptr;
}

void MissedTodtThread::missedTodt_thread()
{
////    DPRINTF("missedTodt thread has been started. \r\n");
//    qDebug() << m_strListMissedDate.length();
//    qDebug() <<  Q_FUNC_INFO << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.z") << "min begin" << m_strListMissedDate.at(0);

//    st_system_info sysInfo = CONFIG->getSystemInfo();
//    QList<st_item_info> items = CONFIG->getItemInfoAlt();

//    if((sysInfo.companyCode == "")
//            ||(sysInfo.stackCode == "")
//            ||(items.length() == 0))
//        return;

//    createTODT();

////    DPRINTF("missedTodt thread has been finished. \r\n");
//    qDebug() <<  Q_FUNC_INFO << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.z") << "min end" << m_strListMissedDate.at(0);
//    return;
}

void MissedTodtThread::createTODT()
{
//    QStringList listMissedDate = m_strListMissedDate;
//    if(listMissedDate.length() > 0)
//    {
//        TDAT *tdat = new TDAT();
//        tdat->createMissedData(listMissedDate, TDAT::E_DUMMY_TDAT);
//        delete tdat;
//    }
}
