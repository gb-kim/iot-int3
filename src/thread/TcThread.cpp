#include "TcThread.h"
#include <unistd.h>
#include <stdlib.h>
#include "GlobalVariable.h"
#include "NumUtil.h"
#include "LogUtil.h"

TcThread::TcThread()
{
    m_devTc = new MAX31855("/dev/spidev1.1");
}

TcThread::~TcThread()
{
    BaseThread::terminate();
    delete(m_devTc);
    m_devTc = nullptr;
}

int TcThread::startThread()
{
    int  ret = 0;
    ret = start(TcThread::thread_fn, this);

    return ret;
}

TcThread* TcThread::getInstance()
{
    static TcThread  obj;
    return &obj;
}

void* TcThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    TcThread  *pInst = static_cast<TcThread*>(arg);
    pInst->worker_thread();

    return nullptr;
}


void TcThread::worker_thread()
{
    DPRINTF("Tc thread has been started. \r\n");
    while (m_bStarted)
    {
        double  tcTemp = 0.0;
        double  arrTcData[TC_BUF_SIZE];
        memset(arrTcData, 0x00, sizeof(arrTcData));
        // 1. get RTD data each 100 times.
        for(int i = 0; i < TC_BUF_SIZE; i++)
        {
            arrTcData[i] = m_devTc->getTemperature();
        }

        // 2. sort data.
        qsort(reinterpret_cast<void*>(arrTcData), TC_BUF_SIZE, sizeof(double), dutil::CMP_DOUBLE_DESCENDING);

        // 3. check invalid data.
        int  invalidCnt = 0;
        for(int i = 0; i < TC_BUF_SIZE; i++)
        {
            if(arrTcData[i] == 100000)
            {
                invalidCnt++;
            }
        }

        // 4. pick up.
        int  refVal = TC_BUF_SIZE - invalidCnt;
        int offset = (refVal/2) + (invalidCnt-1);
        tcTemp = arrTcData[offset];

        // 5. set global variable.
        GlobalVariable::GetInstance()->SetTcTemperature(tcTemp);

        // 6. wait 500 ms
        usleep(500 * 1000);
    }
    return;
}
