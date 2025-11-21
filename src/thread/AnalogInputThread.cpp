#include "AnalogInputThread.h"
#include "GlobalVariable.h"
#include "AnalogInputModel.h"

#include <QDebug>

AnalogInputThread::AnalogInputThread()
{
    m_bExhibitionMode = CONFIG->getEtcValue("EXHIBITION MODE").toInt();
}

int AnalogInputThread::startThread()
{
    return start(AnalogInputThread::thread_fn, this);
}

AnalogInputThread* AnalogInputThread::getInstance()
{
    static AnalogInputThread  obj;
    return &obj;
}

void* AnalogInputThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    AnalogInputThread *pInst = static_cast<AnalogInputThread*>(arg);
    pInst->analogInput_thread();

    return nullptr;
}

void AnalogInputThread::analogInput_thread()
{
    DPRINTF("analog input thread has been started. \r\n");

    while(m_bStarted)
    {
        double aiData[dwtype::AI_CH_MAX] = {0.0, };

        //  1. get Analog Input data
        getAnalogData(aiData);

        //  2. calibration analog value
        calcAnalogInValue(aiData);

        //  3. set Analog input data in global variable
        GVAR->SetAnalogInput(aiData);

        usleep(1000 * 1000);  // wait for 1000ms
    }
    return;
}

void AnalogInputThread::getAnalogData(double *data)
{
    //  get 8 channel data.

#if (F_RUN_ON_WINDOWS)

    for(int i=0;i<8;i++)
        data[0] = 0.0;

    data[0] = ((double)rand()/RAND_MAX)+4;
    data[1] = ((double)rand()/RAND_MAX)+12;
    data[2] = ((double)rand()/RAND_MAX)+8;
    data[3] = ((double)rand()/RAND_MAX)+7;
    data[4] = 20;
    data[5] = ((double)rand()/RAND_MAX)+2;
    data[6] = ((double)rand()/RAND_MAX)+15;
    data[7] = 4;

#else
    if(m_bExhibitionMode)
    {
        data[0] = ((double)rand()/RAND_MAX)+4;
        data[1] = ((double)rand()/RAND_MAX)+12;
        data[2] = ((double)rand()/RAND_MAX)+8;
        data[3] = ((double)rand()/RAND_MAX)+7;
        data[4] = 20;
        data[5] = ((double)rand()/RAND_MAX)+2;
        data[6] = ((double)rand()/RAND_MAX)+15;
        data[7] = 4;
    }
    else
    {
        char dev[16];
        int fd[8];
        char readData[4];
        for(int i=0;i<dwtype::AI_CH_MAX;i++)
        {
            memset(dev, 0x00, sizeof(dev));
            sprintf(dev, "/dev/ADC_CH%d",i);
            fd[i] = open(dev, O_RDONLY);

            memset(readData, '0', sizeof(readData));
            (void)read(fd[i], readData, sizeof(readData));
            data[i] = stol(readData);
            data[i] = (data[i] / 100);
            close(fd[i]);
//            qDebug() << i << data[i];
        }
    }

#endif
}

void AnalogInputThread::calcAnalogInValue(double *data)
{
    QList<st_analog_info> analogInfo = CONFIG->getAnalogInfo(0);

    for (uint8_t i = 0; i < dwtype::AI_CH_MAX; i++)
    {
        data[i] = data[i] + analogInfo.at(i).offset;
    }
}
