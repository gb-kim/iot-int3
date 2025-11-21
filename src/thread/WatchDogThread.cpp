#include "WatchDogThread.h"
#include <QDebug>

WatchDogThread::WatchDogThread()
{
    m_nFd = -1;
}

WatchDogThread::~WatchDogThread()
{

}

void WatchDogThread::run()
{
    m_nFd = open(WATCHDOG_PATH, O_WRONLY);
    while(true)
    {
        if (m_nFd == -1)
            m_nFd = open(WATCHDOG_PATH, O_WRONLY);
        else
            ioctl(m_nFd, WDIOC_KEEPALIVE, 0);

        usleep(1000  * 1000);
    }
}
