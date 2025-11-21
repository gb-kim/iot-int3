#ifndef ANALOGINPUTTYPE2THREAD_H
#define ANALOGINPUTTYPE2THREAD_H

#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <fcntl.h>

#include "dw_types.h"
#include "BaseThread.h"
#include "TimeUtil.h"
#include "LogUtil.h"
#include "BPMA.h"

#define MUX_BASE_PATH "/sys/devices/virtual/misc/gpiomux/sel"
#define ADC_BASE_PATH "/sys/bus/i2c/drivers/adc121c/"
#define ADC_ADDRESS_PREFIX "4-00" // ADC 주소 접두어

/* ---------------------------
| ch |  sel0 |  sel1 |  sel2 |
|----------------------------|
|  3 |  "0"  |  "0"  |  "0"  |
|  4 |  "1"  |  "0"  |  "0"  |
|  5 |  "0"  |  "1"  |  "0"  |
|  6 |  "1"  |  "1"  |  "0"  |
|  7 |  "0"  |  "0"  |  "1"  |
|  8 |  "1"  |  "0"  |  "1"  |
|  9 |  "0"  |  "1"  |  "1"  |
| 10 |  "1"  |  "1"  |  "1"  |
-----------------------------*/

/* ---------------------------
| ch |  sel3 |  sel4 |  sel5 |
|----------------------------|
| 11 |  "0"  |  "0"  |  "0"  |
| 12 |  "1"  |  "0"  |  "0"  |
| 13 |  "0"  |  "1"  |  "0"  |
| 14 |  "1"  |  "1"  |  "0"  |
| 15 |  "0"  |  "0"  |  "1"  |
| 16 |  "1"  |  "0"  |  "1"  |
| 17 |  "0"  |  "1"  |  "1"  |
| 18 |  "1"  |  "1"  |  "1"  |
-----------------------------*/

/* ---------------------------
| ch |  sel6 |  sel7 |  sel8 |
|----------------------------|
| 19 |  "0"  |  "0"  |  "0"  |
| 20 |  "1"  |  "0"  |  "0"  |
-----------------------------*/

#define AI_5V_SLP  1.0
#define AI_5V_ICT  0.0
#define AI_20MA_SLP  0.9825
#define AI_20MA_ICT  -0.0199

class AnalogInputType2Thread : public BaseThread
{
    enum { E_AI_OFFSET = 13 };
private:
    AnalogInputType2Thread();

public:
    int startThread();

    static AnalogInputType2Thread* getInstance();
    static void* thread_fn(void *arg);

private:
    void analogInputType2_thread();

    int getMuxIndex();
    bool setMuxChannel(int base, int channel);
    void findDevPath(char *adcAddr, char* outAddr);
    int readAdcValue(char *adcPath);

    void getAnalogData();
    void setAnalogData(double *data);

    void calcAnalogInValue(double *data);

private:
    int m_nTestCnt;
    bool m_bExhibitionMode;
    dutil::BPMA m_bpma[dwtype::AI_CH_MAX];
};

#endif // ANALOGINPUTTYPE2THREAD_H
