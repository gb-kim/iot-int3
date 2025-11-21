#ifndef BASETHREAD_H
#define BASETHREAD_H

#include <pthread.h>

class BaseThread
{
public:
    BaseThread();

    int start(void *(* func)(void *), void *arg=nullptr);
    int terminate();

protected:
    bool         m_bStarted;
    pthread_t    m_hThread;
};

#endif // BASETHREAD_H
