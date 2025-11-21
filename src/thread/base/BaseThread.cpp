#include "BaseThread.h"
#include <QDebug>

BaseThread::BaseThread() : m_bStarted(false), m_hThread(0)
{
}

int BaseThread::start(void *(* func)(void *), void *arg)
{
    int			    ret;
    pthread_attr_t  attr;

    if (m_bStarted) return 0;
    ret = pthread_attr_init(&attr);
    if (ret != 0)
    {
        return -1;
    }

    ret = pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    if (ret != 0)
    {
        pthread_attr_destroy(&attr);
        return -2;
    }

    m_bStarted = true;
    ret = pthread_create(&m_hThread, &attr, func, arg);
    if (ret != 0)
    {
        pthread_attr_destroy(&attr);
        m_bStarted = false;
        return -3;
    }

    pthread_attr_destroy(&attr);

    return 0;
}

int BaseThread::terminate()
{
    int    ret;
    void   *tret;

    if (m_bStarted == false) return 0;

    ret = pthread_cancel(m_hThread);
    if (ret != 0)
    {
        return -1;
    }

    ret = pthread_join(m_hThread, &tret);
    if (ret != 0)
    {
        return -2;
    }

    m_bStarted  = false;
    m_hThread   = 0;

    return 0;
}
