#include "AnalogInputType2Thread.h"
#include "GlobalVariable.h"
#include "AnalogInputModel.h"

#include <QDebug>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>

AnalogInputType2Thread::AnalogInputType2Thread()
{
    m_bExhibitionMode = CONFIG->getEtcValue("EXHIBITION MODE").toInt();

    for(int i=0;i<dwtype::AI_CH_MAX;i++)
        m_bpma[i].Reset(30,6);
}

int AnalogInputType2Thread::startThread()
{
    return start(AnalogInputType2Thread::thread_fn, this);
}

AnalogInputType2Thread* AnalogInputType2Thread::getInstance()
{
    static AnalogInputType2Thread  obj;
    return &obj;
}

void* AnalogInputType2Thread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    AnalogInputType2Thread *pInst = static_cast<AnalogInputType2Thread*>(arg);
    pInst->analogInputType2_thread();

    return nullptr;
}

void AnalogInputType2Thread::analogInputType2_thread()
{
    DPRINTF("analog input thread has been started. \r\n");
    int tick = 0;
    while(m_bStarted)
    {
        //  1. get Analog Input data
        getAnalogData();
        tick++;

        if(tick <= 10)
        {
            tick =0;
            double aiData[dwtype::AI_CH_MAX] = {0.0, };

            for(int i=0;i<dwtype::AI_CH_MAX;i++)
                aiData[i] = m_bpma[i].GetAvg();

            //  2. calibration analog value
            calcAnalogInValue(aiData);

            //  3. set Analog input data in global variable
            GVAR->SetAnalogInput(aiData);
        }
        usleep(1000 * 100);  // wait for 1000ms
    }
    return;
}

bool AnalogInputType2Thread::setMuxChannel(int base, int channel)
{
    bool ret = true;
    int i;
//    char mux_value[4] = {0};
    for (i = 0; i < 3; i++)
    {
        char path[128];
        sprintf(path, "%s%d", MUX_BASE_PATH, base + i);
//        qDebug("%s \n", path);
        int fd = open(path, O_WRONLY);
        if (fd < 0) {
            ret = false;
        }
        char value = '0' + ((channel >> i) & 1); // 하위 비트가 앞에 오도록
//        qDebug("%c \n", value);
//        mux_value[i] = value;
        if (write(fd, &value, 1) < 0) {
            ret = false;
            close(fd);
        }
        close(fd);
    }
//    qDebug("MUX channels set to %c%c%c\n", mux_value[2], mux_value[1], mux_value[0]);

    return ret;
}

void AnalogInputType2Thread::findDevPath(char *adcAddr, char* outAddr)
{
    char path[256];
    DIR *dir;
    struct dirent *entry;
    sprintf(path, "%s%s", ADC_BASE_PATH, adcAddr);
    dir = opendir(path);
    if (!dir) {
        qDebug("Failed to open directory: %s\n", path);
    }
    else
    {
        while ((entry = readdir(dir)) != NULL) {
            if (strncmp(entry->d_name, "iio:device", 10) == 0) {
                sprintf(outAddr, "%s/%s/in_voltage_raw", path, entry->d_name);
                break;
            }
        }
        closedir(dir);
    }
}

int AnalogInputType2Thread::readAdcValue(char *adcPath)
{
    int ret = -1;
    char buf[64];
    int fd = open(adcPath, O_RDONLY);
    if (fd >= 0)
    {
        if (read(fd, buf, sizeof(buf)) < 0)
        {
            qDebug("Failed to read ADC value");
        }
    }
    else
    {
        qDebug("Failed to open ADC device : %s", adcPath);
    }

    close(fd);
    ret = atoi(buf);
    return ret;
}

void AnalogInputType2Thread::getAnalogData()
{
    //  get 8 channel data.

#if (F_RUN_ON_WINDOWS)
    m_bpma[0].AddData(((double)rand()/RAND_MAX)+4);
    m_bpma[1].AddData(((double)rand()/RAND_MAX)+12);
    m_bpma[2].AddData(((double)rand()/RAND_MAX)+8);
    m_bpma[3].AddData(((double)rand()/RAND_MAX)+7);
    m_bpma[4].AddData(20);
    m_bpma[5].AddData(((double)rand()/RAND_MAX)+2);
    m_bpma[6].AddData(((double)rand()/RAND_MAX)+15);
    m_bpma[7].AddData(4);
#else
    if(m_bExhibitionMode)
    {
        m_bpma[0].AddData(((double)rand()/RAND_MAX)+4);
        m_bpma[1].AddData(((double)rand()/RAND_MAX)+12);
        m_bpma[2].AddData(((double)rand()/RAND_MAX)+8);
        m_bpma[3].AddData(((double)rand()/RAND_MAX)+7);
        m_bpma[4].AddData(20);
        m_bpma[5].AddData(((double)rand()/RAND_MAX)+2);
        m_bpma[6].AddData(((double)rand()/RAND_MAX)+15);
        m_bpma[7].AddData(4);
    }
    else
    {
        const char *adcAddresses[] = {"50", "51", "54"};
        char address[256];

        for(int i=0;i<dwtype::AI_CH_MAX;i++)
        {
            int channel = i + E_AI_OFFSET;
            int adcNum = 0;
            int muxBase = 0;
            int muxChannel = 0;

            if (channel >= 3 && channel <= 10)
            {
                adcNum = 0;
                muxBase = 0; // 0번부터 시작
                muxChannel = channel - 3;
            }
            else if (channel >= 11 && channel <= 12)
            {
                adcNum = 1;
                muxBase = 3; // 3번부터 시작
                muxChannel = channel - 11;
            }
            else if (channel >= 13 && channel <= 20)
            {
                adcNum = 2;
                muxBase = 6; // 6번부터 시작
                muxChannel = channel - 13;
            }

            memset(address, 0x00, sizeof(address));
            sprintf(address, "%s%s", ADC_ADDRESS_PREFIX, adcAddresses[adcNum]);

            char *adcPath = static_cast<char*>(calloc(256, sizeof(char)));
            findDevPath(address, adcPath);
//            qDebug("%d %d %s \n", muxBase, muxChannel, adcPath);

            if(setMuxChannel(muxBase, muxChannel))
            {
                int AdcValue = readAdcValue(adcPath);
//                double voltage = (AdcValue / 4095.0) * 5000.0; // 밀리볼트 단위로 변환
//                double voltage2 = (AdcValue - AI_5V_ICT) / AI_5V_SLP;
                double current = (AdcValue / 4095.0) * 24.0;   // 밀리암페어 단위로 변환
                double current2 = (current - AI_20MA_ICT) / AI_20MA_SLP;
//                data[i] = current2;
                m_bpma[i].AddData(current2);
//                qDebug("ADC Number: %d, Read ADC value: %d, Voltage: %.2f mV, Current: %.2f mA\n", i, AdcValue, voltage, current);
            }
            free(adcPath);
        }
    }
#endif
}

void AnalogInputType2Thread::calcAnalogInValue(double *data)
{
    QList<st_analog_info> analogInfo = CONFIG->getAnalogInfo(0);

    for (uint8_t i = 0; i < dwtype::AI_CH_MAX; i++)
    {
        data[i] = data[i] + analogInfo.at(i).offset;
    }
}
