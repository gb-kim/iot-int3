#ifndef TCTHREAD_H
#define TCTHREAD_H

#include <stdint.h>
#include "dw_features.h"
#include "squeue.h"
#include "BaseThread.h"
#include "BaseSerial.h"
#include "max31855.h"

class TcThread : public BaseThread, public BaseSerial
{
    enum{ TC_BUF_SIZE = 100 };

public:
    TcThread();
    ~TcThread();

public:
    int startThread();

    static TcThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void worker_thread();

    MAX31855* m_devTc;

private:
};

#endif // TCTHREAD_H
