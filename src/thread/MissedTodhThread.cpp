#include "MissedTodhThread.h"
#include "LogUtil.h"
#include "ClientObject.h"

MissedTodhThread::MissedTodhThread()
{

}

int MissedTodhThread::startThread()
{
    return start(MissedTodhThread::thread_fn, this);
}

void MissedTodhThread::setCreateDateTime(QStringList listMissedDate)
{
    m_strListMissedDate = listMissedDate;
}

MissedTodhThread* MissedTodhThread::getInstance()
{
    static MissedTodhThread  obj;
    return &obj;
}

void* MissedTodhThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    MissedTodhThread *pInst = static_cast<MissedTodhThread*>(arg);
    pInst->missedTodh_thread();

    return nullptr;
}

void MissedTodhThread::missedTodh_thread()
{
//    DPRINTF("missedTodh thread has been started. \r\n");
//    qDebug() << m_strListMissedDate.length();
    qDebug() <<  Q_FUNC_INFO << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.z") << "min begin" << m_strListMissedDate.at(0);

        createTODH();
//        createTofhData();

    qDebug() <<  Q_FUNC_INFO << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.z") << "min end" << m_strListMissedDate.at(0);
    return;
}

void MissedTodhThread::createTODH()
{
    QStringList listMissedDate = m_strListMissedDate;
    qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.z") << Q_FUNC_INFO << __LINE__ << "START";
    if(listMissedDate.length() > 0)
    {
        TDAH *tdah = new TDAH();
//        tdah->createMissedData(listMissedDate);
        delete tdah;
    }
    qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.z") << Q_FUNC_INFO << __LINE__ << "END";
}

void MissedTodhThread::createTofhData()
{
    QStringList listMissedDate = m_strListMissedDate;
    listMissedDate.pop_front();
    qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.z") << Q_FUNC_INFO << __LINE__ << "START";
    if(listMissedDate.length() > 0)
    {
        TOFH *tofh = new TOFH();
//        tofh->setCreateDate(listMissedDate.at(0).left(8));
//        tofh->setCreateDateTime(listMissedDate);
        tofh->createTOFH();
        tofh->generateTransData(false);
        if(tofh->getSize() > 0)
        {
            CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TOFH);
            CLIENT->setSendEvent(PacketBase::E_MODE_DCS, dwtype::E_DATA_TOFH);
        }
        usleep(1000 * 300);
        delete tofh;
    }
    qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.z") << Q_FUNC_INFO << __LINE__ << "END";
}
