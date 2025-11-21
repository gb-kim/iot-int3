#ifndef ANALOGINPUTTHREAD_H
#define ANALOGINPUTTHREAD_H

#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <fcntl.h>

#include "dw_types.h"
#include "BaseThread.h"
#include "TimeUtil.h"
#include "LogUtil.h"

class AnalogInputThread : public BaseThread
{

private:
    AnalogInputThread();

public:
    int startThread();

    static AnalogInputThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void analogInput_thread();

    void getAnalogData(double *data);
    void setAnalogData(double *data);

    void calcAnalogInValue(double *data);
    void calcAnalogInValue1(int ch, double *data);

private:
    int m_nTestCnt;
    bool m_bExhibitionMode;
};

#endif // ANALOGINPUTTHREAD_H
