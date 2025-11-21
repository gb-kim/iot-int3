#include "string.h"
#include "GlobalVariable.h"
#include <QDebug>

GlobalVariable* GlobalVariable::m_pInstance = nullptr;

GlobalVariable::GlobalVariable() :
        m_nAppStartTime(0),
        m_fTcTemperature(0.0),
        m_fRtdTemperature(0.0),
        m_bIsRemote(false),
        m_sRemoteStack(""),
        // m_sRemoteType(""),
        m_nTddhStatus(0),
        m_nTofhStatus(0)
{
    memset(&m_arrAnalogIn, 0x00, sizeof(m_arrAnalogIn));
    memset(&m_arrDigitalOut, 0x00, sizeof(m_arrDigitalOut));

//    for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
//    {
//        m_mModbusData1[i] = -9999;
//        m_mModbusData2[i] = -9999;
//        m_mModbusData3[i] = -9999;
//        m_mModbusData4[i] = -9999;

//        m_mOldModbusData1[i] = -9999;
//        m_mOldModbusData2[i] = -9999;
//        m_mOldModbusData3[i] = -9999;
//        m_mOldModbusData4[i] = -9999;
//    }

    QList<QVariant> initModbusData;
    for (int i = 0; i < E_SLAVE_CHANNEL_CNT; i++)
    {
        m_nCnt.append(0);
        initModbusData.append(0);
    }

    for (int i = 0; i < E_SLAVE_MAX_CNT; i++)
    {
        m_mModbusData.append(initModbusData);
        m_mOldModbusData.append(initModbusData);
    }

    m_bIsPoweredOff = false;
    for (int i=0; i<dwtype::STACK_MAX; i++)
        m_lstTimeReset.append(false);

    m_bUsbStatus = false;
    m_bMissedDataFlag = false;
    m_bRemoteStatus = false;
    m_bRemoteIgnoreCount = 0;
}

GlobalVariable::~GlobalVariable()
{
	if (m_pInstance != nullptr)
	{
		delete m_pInstance;
	}
}

GlobalVariable* GlobalVariable::GetInstance()
{
	if (m_pInstance == nullptr)
	{
		m_pInstance = new GlobalVariable();
	}
	return m_pInstance;
}

/////////////////////////////////////////////////////////////////
// setter / getter
/////////////////////////////////////////////////////////////////

void GlobalVariable::SetAppStartTime(uint32_t nVal)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_nAppStartTime = nVal;
}

uint32_t GlobalVariable::GetAppStartTime()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    uint32_t nVal = m_nAppStartTime;
    return nVal;
}

/////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////

void GlobalVariable::SetTcTemperature(double fVal)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_fTcTemperature = fVal;
}

double GlobalVariable::GetTcTemperature()
{
    return m_fTcTemperature;
}

void GlobalVariable::SetRtdTemperature(double fVal)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_fRtdTemperature = fVal;
}

double GlobalVariable::GetRtdTemperature()
{
    return m_fRtdTemperature;
}

void GlobalVariable::clearRemoteStack()
{
    m_sRemoteStack.clear();
}

void GlobalVariable::SetRemoteStack(string val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_sRemoteStack = QString::fromStdString(val);
}

QString GlobalVariable::GetRemoteStack()
{
    return m_sRemoteStack;
}

void GlobalVariable::SetRemote(bool val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_bIsRemote = val;
}

bool GlobalVariable::GetRemote()
{
    return m_bIsRemote;
}

void GlobalVariable::SetRemoteDate(QString stackCode, QDateTime begin, QDateTime end)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_sRemoteBeginDate[stackCode] = begin;
    m_sRemoteEndDate[stackCode] = end;
}

void GlobalVariable::GetRemoteDate(QString stackCode, QDateTime &begin, QDateTime &end)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    if (m_sRemoteBeginDate.contains(stackCode))
        begin = m_sRemoteBeginDate[stackCode];

    if (m_sRemoteEndDate.contains(stackCode))
        end = m_sRemoteEndDate[stackCode];
}

void GlobalVariable::SetRemoteType(QString stackCode, QString type)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_sRemoteType[stackCode] = type;
}

QString GlobalVariable::GetRemoteType(QString stackCode)
{
    QString ret = "";
    if (m_sRemoteType.contains(stackCode))
        ret = m_sRemoteType[stackCode];

    return ret;
}

void GlobalVariable::SetTddhStatus(int val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_nTddhStatus += val;
}

bool GlobalVariable::GetTddhStatus(int val)
{
    std::mutex lg;
    lg.lock();
    m_nTddhStatus -= val;
    int n = m_nTddhStatus;
    lg.unlock();


    bool ret = false;
    if(n == 0)
        ret = true;
    return ret;
}

void GlobalVariable::SetTofhStatus(int val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_nTofhStatus += val;
}

bool GlobalVariable::GetTofhStatus(int val)
{
    std::mutex lg;
    lg.lock();
    m_nTofhStatus -= val;
    int n = m_nTofhStatus;
    lg.unlock();

    bool ret = false;
    if(n == 0)
        ret = true;
    return ret;
}

void GlobalVariable::SetModbusSendData(QMap<int, int> mapData)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_qModbusSendData.clear();
    m_qModbusSendData = mapData;
}

QMap<int, int> GlobalVariable::GetModbusSendData()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    return m_qModbusSendData;
}

void GlobalVariable::SetPowerMeterValueGiga(uint16_t value)
{
    m_sPowerMeterValueGiga = value;
}

uint16_t GlobalVariable::GetPowerMeterValueGiga()
{
    return m_sPowerMeterValueGiga;
}

void GlobalVariable::SetPowerMeterValue(unsigned int value)
{
    m_sPowerMeterValue = value;
}

unsigned int GlobalVariable::GetPowerMeterValue()
{
    return m_sPowerMeterValue;
}

void GlobalVariable::SetIsPoweredOff(bool val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_bIsPoweredOff = val;
}

bool GlobalVariable::GetIsPoweredOff()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    return m_bIsPoweredOff;
}

void GlobalVariable::SetTimeReset(int stackIndex, bool val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);

    if (m_lstTimeReset.size() > stackIndex)
        m_lstTimeReset[stackIndex] = val;
}

bool GlobalVariable::GetTimeReset(int stackIndex)
{
    bool ret = false;
    
    std::lock_guard<std::mutex>  lg(m_mutex);
    if (m_lstTimeReset.size() > stackIndex)
        ret = m_lstTimeReset.at(stackIndex);
    
    return ret;
}
void GlobalVariable::SetTimeReset5Sec(bool val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_bTimeReset5Sec = val;
}

bool GlobalVariable::GetTimeReset5Sec()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    return m_bTimeReset5Sec;
}

void GlobalVariable::SetTimeResetCurDt(QDateTime val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_timeResetCurDt = val;
}

QDateTime GlobalVariable::GetTimeResetCurDt()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    return m_timeResetCurDt;
}

void GlobalVariable::SetUsbStatus(bool val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_bUsbStatus = val;
}

bool GlobalVariable::GetUsbStatus()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    return m_bUsbStatus;
}

void GlobalVariable::SetUsbInfo(QStringList val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_sUsbInfo = val;
}

QStringList GlobalVariable::GetUsbInfo()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    return m_sUsbInfo;
}

void GlobalVariable::SetHeaderInfo(QStringList val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_sHeaderInfo = val;
}

QStringList GlobalVariable::GetHeaderInfo()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    return m_sHeaderInfo;
}

void GlobalVariable::SetMissedDataFlag(bool val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_bMissedDataFlag = val;
}

bool GlobalVariable::GetMissedDataFlag()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    return m_bMissedDataFlag;
}

void GlobalVariable::SetRemoteStatus(bool val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_bRemoteStatus = val;
}

bool GlobalVariable::GetRemoteStatus()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    return m_bRemoteStatus;
}

int GlobalVariable::GetRemoteIgnoreCount()
{
    int ret = m_bRemoteIgnoreCount;
    std::lock_guard<std::mutex>  lg(m_mutex);

    // Modulo 100 for preventing overflow
    m_bRemoteIgnoreCount = (m_bRemoteIgnoreCount + 1) % 100;

    return ret;
}

void GlobalVariable::resetRemoteIgnoreCount()
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    m_bRemoteIgnoreCount = 0;
}

/////////////////////////////////////////////////////////////////
void GlobalVariable::SetAnalogInput(double arr[dwtype::AI_CH_MAX])
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    memcpy(m_arrAnalogIn, arr, sizeof(m_arrAnalogIn));
}

void GlobalVariable::SetAnalogInput(uint8_t ch, double val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    if (ch < dwtype::AI_CH_MAX) m_arrAnalogIn[ch] = val;
}

void GlobalVariable::GetAnalogInput(double arr[dwtype::AI_CH_MAX])
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    memcpy(arr, m_arrAnalogIn, sizeof(m_arrAnalogIn));
}

double GlobalVariable::GetAnalogInput(uint8_t ch)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    double  ret = 0.0;
    if (ch < dwtype::AI_CH_MAX)
    {
        ret = m_arrAnalogIn[ch];
    }
    return ret;
}

void GlobalVariable::SetDigitalOut(bool arr[dwtype::DO_CH_MAX])
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    memcpy(m_arrDigitalOut, arr, sizeof(m_arrDigitalOut));
}

void GlobalVariable::SetDigitalOut(uint8_t ch, bool val)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    if (ch < dwtype::DO_CH_MAX) m_arrDigitalOut[ch] = val;
}

void GlobalVariable::GetDigitalOut(bool arr[dwtype::DO_CH_MAX])
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    memcpy(arr, m_arrDigitalOut, sizeof(m_arrDigitalOut));
}

bool GlobalVariable::GetDigitalOut(uint8_t ch)
{
    std::lock_guard<std::mutex>  lg(m_mutex);
    bool  ret = false;
    if (ch < dwtype::DO_CH_MAX)
    {
        ret = m_arrDigitalOut[ch];
    }
    return ret;
}

void GlobalVariable::setModbusData(int slaveAddr, QList<QVariant> data)
{
    int index = slaveAddr - 1;

    m_mutex.lock();
    m_mModbusData[index] = data;
    m_mutex.unlock();
}

QList<QVariant> GlobalVariable::getModbusData(int slaveAddr)
{
    int index = slaveAddr - 1;
    QList<QVariant> ret;
    
    if (m_mModbusData.size() > index)
        ret = m_mModbusData[index];
    else
        ret = QList<QVariant>();

    m_mutex.lock();

    if(ret.size() != 0) // =length(), =count()
    {
        m_mOldModbusData[index] = m_mModbusData[index];
        m_mModbusData[index].clear();
        m_nCnt[index] = 0;
    }
    else
    {
        if(m_nCnt[index] == E_REUSE_DATA_CNT)
        {
            m_mOldModbusData[index].clear();

            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData[index].append(-9999);
            
            m_nCnt[index] = 0;
        }

        ret = m_mOldModbusData[index];
        m_nCnt[index]++;
    }

    m_mutex.unlock();

    return ret;
}

void GlobalVariable::setModbusData1(QMap<int, QVariant> data)
{
    m_mutex.lock();
    m_mModbusData1 = data;
    m_mutex.unlock();
}

QMap<int, QVariant> GlobalVariable::getModbusData1()
{
    m_mutex.lock();
    QMap<int, QVariant> ret = m_mModbusData1;

    if(ret.size() != 0)
    {
        m_mOldModbusData1 = ret;
        m_mModbusData1.clear();
        m_nCnt1 = 0;
    }
    else
    {
        if(m_nCnt1 == E_REUSE_DATA_CNT)
        {
            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData1[i] = -9999;

            m_nCnt1 = 0;
        }
        ret = m_mOldModbusData1;
        m_nCnt1++;
    }
    m_mutex.unlock();

    return ret;
}

void GlobalVariable::setModbusData2(QMap<int, QVariant> data)
{
    m_mutex.lock();
    m_mModbusData2 = data;
    m_mutex.unlock();
}

QMap<int, QVariant> GlobalVariable::getModbusData2()
{
    m_mutex.lock();
    QMap<int, QVariant> ret = m_mModbusData2;

    if(ret.size() != 0)
    {
        m_mOldModbusData2 = ret;
        m_mOldModbusData2.clear();
        m_nCnt2 = 0;
    }
    else
    {
        if(m_nCnt2 == E_REUSE_DATA_CNT)
        {
            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData2[i] = -9999;

            m_nCnt2 = 0;
        }
        ret = m_mOldModbusData2;
        m_nCnt2++;
    }
    m_mutex.unlock();

    return ret;
}

void GlobalVariable::setModbusData3(QMap<int, QVariant> data)
{
    m_mutex.lock();
    m_mModbusData3 = data;
    m_mutex.unlock();
}

QMap<int, QVariant> GlobalVariable::getModbusData3()
{
    m_mutex.lock();
    QMap<int, QVariant> ret = m_mModbusData3;
    if(ret.size() != 0)
    {
        m_mOldModbusData3 = ret;
        m_mModbusData3.clear();
        m_nCnt3 = 0;
    }
    else
    {
        if(m_nCnt3 == E_REUSE_DATA_CNT)
        {
            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData3[i] = -9999;
            m_nCnt3 = 0;
        }
        ret = m_mOldModbusData3;
        m_nCnt3++;
    }
    m_mutex.unlock();

    return ret;
}

void GlobalVariable::setModbusData4(QMap<int, QVariant> data)
{
    m_mutex.lock();
    m_mModbusData4 = data;
    m_mutex.unlock();
}

QMap<int, QVariant> GlobalVariable::getModbusData4()
{
    m_mutex.lock();
    QMap<int, QVariant> ret = m_mModbusData4;

    if(ret.size() != 0)
    {
        m_mOldModbusData4 = ret;
        m_mModbusData4.clear();
        m_nCnt4 = 0;
    }
    else
    {
        if(m_nCnt4 == E_REUSE_DATA_CNT)
        {
            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData4[i] = -9999;
            m_nCnt4 = 0;
        }
        ret = m_mOldModbusData4;
        m_nCnt4++;
    }
    m_mutex.unlock();

    return ret;
}

void GlobalVariable::setModbusData5(QMap<int, QVariant> data)
{
    m_mutex.lock();
    m_mModbusData5 = data;
    m_mutex.unlock();
}

QMap<int, QVariant> GlobalVariable::getModbusData5()
{
    m_mutex.lock();
    QMap<int, QVariant> ret = m_mModbusData5;

    if(ret.size() != 0)
    {
        m_mOldModbusData5 = m_mModbusData5;
        m_mModbusData5.clear();
        m_nCnt5 = 0;
    }
    else
    {
        if(m_nCnt5 == E_REUSE_DATA_CNT)
        {
            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData5[i] = -9999;
            m_nCnt5 = 0;
        }
        ret = m_mOldModbusData5;
        m_nCnt5++;
    }
    m_mutex.unlock();

    return ret;
}

void GlobalVariable::setModbusData6(QMap<int, QVariant> data)
{
    m_mutex.lock();
    m_mModbusData6 = data;
    m_mutex.unlock();
}

QMap<int, QVariant> GlobalVariable::getModbusData6()
{
    m_mutex.lock();
    QMap<int, QVariant> ret = m_mModbusData6;

    if(ret.size() != 0)
    {
        m_mOldModbusData6 = m_mModbusData6;
        m_mModbusData6.clear();
        m_nCnt6 = 0;
    }
    else
    {
        if(m_nCnt6 == E_REUSE_DATA_CNT)
        {
            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData6[i] = -9999;
            m_nCnt6 = 0;
        }
        ret = m_mOldModbusData6;
        m_nCnt6++;
    }
    m_mutex.unlock();

    return ret;
}

void GlobalVariable::setModbusData7(QMap<int, QVariant> data)
{
    m_mutex.lock();
    m_mModbusData7 = data;
    m_mutex.unlock();
}

QMap<int, QVariant> GlobalVariable::getModbusData7()
{
    m_mutex.lock();
    QMap<int, QVariant> ret = m_mModbusData7;

    if(ret.size() != 0)
    {
        m_mOldModbusData7 = m_mModbusData7;
        m_mModbusData7.clear();
        m_nCnt7 = 0;
    }
    else
    {
        if(m_nCnt7 == E_REUSE_DATA_CNT)
        {
            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData7[i] = -9999;
            m_nCnt7 = 0;
        }
        ret = m_mOldModbusData7;
        m_nCnt7++;
    }
    m_mutex.unlock();

    return ret;
}

void GlobalVariable::setModbusData8(QMap<int, QVariant> data)
{
    m_mutex.lock();
    m_mModbusData8 = data;
    m_mutex.unlock();
}

QMap<int, QVariant> GlobalVariable::getModbusData8()
{
    m_mutex.lock();
    QMap<int, QVariant> ret = m_mModbusData8;

    if(ret.size() != 0)
    {
        m_mOldModbusData8 = m_mModbusData8;
        m_mModbusData8.clear();
        m_nCnt8 = 0;
    }
    else
    {
        if(m_nCnt8 == E_REUSE_DATA_CNT)
        {
            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData8[i] = -9999;
            m_nCnt8 = 0;
        }
        ret = m_mOldModbusData8;
        m_nCnt8++;
    }
    m_mutex.unlock();

    return ret;
}

void GlobalVariable::setModbusData9(QMap<int, QVariant> data)
{
    m_mutex.lock();
    m_mModbusData9 = data;
    m_mutex.unlock();
}

QMap<int, QVariant> GlobalVariable::getModbusData9()
{
    m_mutex.lock();
    QMap<int, QVariant> ret = m_mModbusData9;

    if(ret.size() != 0)
    {
        m_mOldModbusData9 = m_mModbusData9;
        m_mModbusData9.clear();
        m_nCnt9 = 0;
    }
    else
    {
        if(m_nCnt9 == E_REUSE_DATA_CNT)
        {
            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData9[i] = -9999;
            m_nCnt9 = 0;
        }
        ret = m_mOldModbusData9;
        m_nCnt9++;
    }
    m_mutex.unlock();

    return ret;
}

void GlobalVariable::setModbusData10(QMap<int, QVariant> data)
{
    m_mutex.lock();
    m_mModbusData10 = data;
    m_mutex.unlock();
}

QMap<int, QVariant> GlobalVariable::getModbusData10()
{
    m_mutex.lock();
    QMap<int, QVariant> ret = m_mModbusData10;

    if(ret.size() != 0)
    {
        m_mOldModbusData10 = m_mModbusData10;
        m_mModbusData10.clear();
        m_nCnt10 = 0;
    }
    else
    {
        if(m_nCnt10 == E_REUSE_DATA_CNT)
        {
            for(int i=0;i<E_SLAVE_CHANNEL_CNT;i++)
                m_mOldModbusData10[i] = -9999;
            m_nCnt10 = 0;
        }
        ret = m_mOldModbusData10;
        m_nCnt10++;
    }
    m_mutex.unlock();

    return ret;
}
