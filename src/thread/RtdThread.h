#ifndef RTDTHREAD_H
#define RTDTHREAD_H

#include <stdint.h>
#include "dw_features.h"
#include "squeue.h"
#include "BaseThread.h"
#include "BaseSerial.h"
#include "max31865.h"

class RtdThread : public BaseThread, public BaseSerial
{
    enum{ RTD_BUF_SIZE = 100 };
public:
    RtdThread();
    ~RtdThread();

public:
    int startThread();

    static RtdThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void worker_thread();

    MAX31865* m_devRtd;

private:

};

#endif // RTDTHREAD_H
