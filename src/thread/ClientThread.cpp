#include "ClientThread.h"

#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <QDebug>
#include <QList>
#include <QDateTime>

#include "LogUtil.h"
#include "CRC16.h"

#include "ClientObject.h"
#include "ConfigMngr.h"

ClientThread::ClientThread()
{
    dutil::make_crc_table();
}

ClientThread::~ClientThread()
{
}

int ClientThread::startThread()
{
    return start(ClientThread::thread_fn, this);
}

ClientThread* ClientThread::getInstance()
{
    static ClientThread  obj;
    return &obj;
}

void* ClientThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    ClientThread *pInst = static_cast<ClientThread*>(arg);
    pInst->client_thread();

    return nullptr;
}

void ClientThread::setId(QString id)
{
    m_threadId = id;
}

void ClientThread::client_thread()
{
//    DPRINTF("client check thread has been started1. \r\n");
    st_system_info tmp = ConfigMngr::getInstance()->getSystemInfo();
    QString resetTime = "";
    QString resetHour = "";
    if(tmp.companyCode != "")
    {
        resetHour = QString("%1").arg(tmp.companyCode.toInt() % 3, 2, 10, QChar('0'));
        resetTime = QString("%1%2")
                .arg(tmp.companyCode.right(2).toInt() % 60, 2, 10,  QChar('0'))
                .arg(tmp.companyCode.toInt() % 60, 2, 10,  QChar('0'));
    }

    while(m_bStarted)
    {
        st_trigger_queue event = ClientObject::GetInstance()->getSendEvent(getRunMode());
        if(event.type != -1)
        {
            int count = E_RETRY_CNT;
            while(count>0)
            {
                count--;
                if(startClient(count, event.type, event.isDump, event.stackCode))
                {
                    m_nFailCnt = 0;
                    break;
                }
                sleep(10);
            }

#ifdef FEATURE_BOARD_ONLY
            if(count == 0)
            {
                m_nFailCnt++;
                if((m_nFailCnt % 20) == 0)
                {
                    system("/app/script/ethernet.sh");
                }
                else if((m_nFailCnt > 20) && (QTime::currentTime().toString("hh") == resetHour))
                {
                    QString cmpTime = QTime::currentTime().toString("mmss");
                    if(cmpTime == resetTime)
                    {
                        system("reboot");
                    }
                }
            }
#endif
        }
        else
            sleep(1);
    }

    return;
}
