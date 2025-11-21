#include "MinDataQThread.h"
#include <QDebug>
#include "ConfigMngr.h"
#include "ClientObject.h"

MinDataQThread::MinDataQThread(int idx)
{
    m_nId = idx;
    mTDAH = new TDAH();
    mTDDH = new TDDH();
    mTOFH = new TOFH();

    st_system_info sysInfo = CONFIG->getSystemInfo();
    if(sysInfo.companyCode != "")
    {
        m_stackInfo = CONFIG->getStackInfo(m_nId);
        QList<st_item_info> itemInfo = CONFIG->getItemInfoAlt(m_stackInfo.stackCode);
        m_listItems.clear();
        foreach (auto item, itemInfo) {
            if(item.stack == m_stackInfo.stackCode)
                m_listItems.append(item);
        }
    }
}

MinDataQThread::~MinDataQThread()
{
    delete mTDAH;
    delete mTDDH;
    delete mTOFH;
}

void MinDataQThread::run()
{
    if(m_listItems.length() > 0)
    {
        GVAR->SetTddhStatus(m_nId+1);
        GVAR->SetTofhStatus(m_nId+1);

        createTddhData();
        createTodhData();
        createTofhData();
    }
}

void MinDataQThread::createTddhData()
{
    mTDDH->setThreadId(m_nId);
    mTDDH->createMissedTDDH();

    if(GVAR->GetTddhStatus(m_nId+1))
    {
        mTDDH->generateTransData(false);
//        qDebug() << Q_FUNC_INFO << __LINE__ << m_nId << tddh->getSize();
        if(mTDDH->getSize() > 0)
        {
            CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TDDH);
            CLIENT->setSendEvent(PacketBase::E_MODE_DCS, dwtype::E_DATA_TDDH);
        }
    }
    usleep(1000 * 300);
}

void MinDataQThread::createTodhData()
{
    QDateTime end = QDateTime::currentDateTime();
    QDateTime begin = end.addDays(-E_MISSED_DATE_PERIOD);

    mTDAH->setThreadId(m_nId);
    mTDAH->createMissedData(begin, end);
}

void MinDataQThread::createTofhData()
{   
    mTOFH->setThreadId(m_nId);
    usleep(1000 * 1000 * 5);  // Wait for configuring DB after booting
    mTOFH->createTOFH();

    if(GVAR->GetTofhStatus(m_nId+1))
    {
        mTOFH->generateTransData(false);
//        qDebug() << Q_FUNC_INFO << __LINE__ << m_nId << tofh->getSize();
        if(mTOFH->getSize() > 0)
        {
            CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TOFH);
            CLIENT->setSendEvent(PacketBase::E_MODE_DCS, dwtype::E_DATA_TOFH);
        }
    }
    usleep(1000 * 300);
}
