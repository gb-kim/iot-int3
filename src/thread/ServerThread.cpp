#include "ServerThread.h"

#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <QDebug>
#include <QList>
#include <QDateTime>

#include "LogUtil.h"
#include "CRC16.h"

ServerThread::ServerThread()
{
    dutil::make_crc_table();
}

int ServerThread::startThread()
{
    return start(ServerThread::thread_fn, this);
}

ServerThread* ServerThread::getInstance()
{
    static ServerThread  obj;
    return &obj;
}

void* ServerThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    ServerThread *pInst = static_cast<ServerThread*>(arg);
    pInst->Server_thread();

    return nullptr;
}

void ServerThread::Server_thread()
{
    DPRINTF("vpn server thread has been started. \r\n");

    while(m_bStarted)
    {
        if(!isRunning())
        {
            startServer();
        }
        usleep(1000 * 1000 * 60);  // wait for 60 sec
    }

    return;
}
