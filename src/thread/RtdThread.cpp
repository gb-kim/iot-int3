#include "RtdThread.h"
#include <unistd.h>
#include "GlobalVariable.h"
#include "NumUtil.h"
#include "LogUtil.h"
#include <cmath>

RtdThread::RtdThread()
{
    m_devRtd = new MAX31865("/dev/spidev1.0");
}

RtdThread::~RtdThread()
{
    BaseThread::terminate();
    delete(m_devRtd);
    m_devRtd = nullptr;
}

int RtdThread::startThread()
{
    int ret = 0;
    ret = start(RtdThread::thread_fn, this);

    return ret;
}

RtdThread* RtdThread::getInstance()
{
    static RtdThread  obj;
    return &obj;
}

void* RtdThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    RtdThread *pInst = static_cast<RtdThread*>(arg);
    pInst->worker_thread();

    return nullptr;
}


void RtdThread::worker_thread()
{
    DPRINTF("RTD thread has been started. \r\n");
    while (m_bStarted)
    {
        double  rtdTemp = 0.0;
        double  arrRtdData[RTD_BUF_SIZE];
        memset(arrRtdData, 0x00, sizeof(arrRtdData));
        // 1. get RTD data each 100 times.
        for(int i = 0; i < RTD_BUF_SIZE; i++)
        {
            arrRtdData[i] = m_devRtd->getTemperature();
        }

        // 2. sort data.
        qsort(reinterpret_cast<void*>(arrRtdData), RTD_BUF_SIZE, sizeof(double), dutil::CMP_DOUBLE_DESCENDING);

        // 3. check invalid data.
        int  invalidCnt = 0;
        for(int i = 0; i < RTD_BUF_SIZE; i++)
        {
            if(arrRtdData[i] == 100000)
            {
                invalidCnt++;
            }
        }

        // 4. pick up.
        int  refVal = RTD_BUF_SIZE - invalidCnt;
        int offset = (refVal/2) + (invalidCnt-1);
        rtdTemp = round(arrRtdData[offset]*100) / 100;

        // 5. set global variable.
        GlobalVariable::GetInstance()->SetRtdTemperature(rtdTemp);
        // 6. wait 500 ms
        usleep(500 * 1000);
    }
    return;
}
