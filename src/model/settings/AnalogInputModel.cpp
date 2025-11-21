#include "AnalogInputModel.h"

AnalogInputModel::AnalogInputModel(QObject *parent) : QObject(parent)
{
    loadConfig();
}

void AnalogInputModel::loadConfig()
{
    m_nCurIndex = 0;
    m_AnalogInfo = CONFIG->getAnalogInfo();
    foreach (auto s, m_AnalogInfo)
    {
        if(s.addr == m_nCurIndex)
        {
            m_fArrOffset.append(s.offset);
        }
    }

    for(int i=0;i<dwtype::AI_CH_MAX;i++)
        m_fArrValue.append(0.0);

    for(int i=0;i<dwtype::SLAVE_CH_MAX;i++)
        m_fArrModbusValue.append(0.0);

    m_nInputType = 0;
    m_nCurSlaveType = 0;
    m_mapSlaveType = CONFIG->getSlaveTypeInfo();
}

AnalogInputModel* AnalogInputModel::getInstance()
{
    static AnalogInputModel  obj;
    return &obj;
}

void AnalogInputModel::loadAddr()
{
    bool bIsExistAddr = false;
    m_fArrOffset.clear();

    foreach (auto s, m_AnalogInfo)
    {
        if(s.addr == m_nCurIndex)
        {
            m_fArrOffset.append(s.offset);
            bIsExistAddr = true;
        }
    }

    QString slaveId = QString::number(m_nCurIndex);
    if (m_mapSlaveType.contains(slaveId))
        m_nCurSlaveType = m_mapSlaveType[slaveId].toInt();
    else
        m_nCurSlaveType = 0;

    if(bIsExistAddr == false)
    {
        int len = (m_nCurSlaveType == 0)?10:16;

        for(int i=0;i<len;i++)
        {
            st_analog_info tmp;
            tmp.addr = m_nCurIndex;
            tmp.channel = i;
            tmp.offset = 0.0;
            m_fArrOffset.append(tmp.offset);
            m_AnalogInfo.append(tmp);
        }
    }

    emit slaveTypeChanged();
    emit offsetChanged();
    emit inputTypeChanged();
    emit curIndexChanged();
}

void AnalogInputModel::goToPrevAddr()
{
    if(m_nCurIndex != 0)
    {
        updateAnalogInputSetting();
        m_nCurIndex--;
        loadAddr();

//        int portCnt = getChMax();
        double values[dwtype::SLAVE_CH_MAX] = {0.0,};
        if (m_nCurIndex == 0)
            setAnalogInputValue(values);
        else
            setModbusInputValue(values);
    }
}

void AnalogInputModel::goToNextAddr()
{
    if(m_nCurIndex <= 10)
    {
        updateAnalogInputSetting();
        m_nCurIndex++;
        loadAddr();

//        int portCnt = getChMax();
        double values[dwtype::SLAVE_CH_MAX] = {0.0,};
        if (m_nCurIndex == 0)
            setAnalogInputValue(values);
        else
            setModbusInputValue(values);
    }
}

void AnalogInputModel::saveData()
{
    if (m_nCurIndex)
    {
        LOG_DATA("start SlaveSetting");
        CONFIG->setSlaveTypeInfoToJson(m_mapSlaveType);
        ItemSettingModel::getInstance()->modifyItemBySlaveType(m_mapSlaveType);
    }
    else
        LOG_DATA("start AnalogSetting");

    updateAnalogInputSetting();
    CONFIG->setAnalogInfoToJson(m_AnalogInfo);
}

void AnalogInputModel::resetIndex()
{
    bool bIsExistAddr = false;
    m_nCurIndex = 0;
    m_nInputType = 0;
    m_nCurSlaveType = 0;
    m_mapSlaveType = CONFIG->getSlaveTypeInfo();
    m_fArrOffset.clear();

    foreach (auto s, m_AnalogInfo)
    {
        if(s.addr == m_nCurIndex)
        {
            m_fArrOffset.append(s.offset);
            bIsExistAddr = true;
        }
    }

    if(bIsExistAddr == false)
    {
        int len = (m_nCurSlaveType == 0)?10:16;

        for(int i=0;i<len;i++)
        {
            st_analog_info tmp;
            tmp.addr = m_nCurIndex;
            tmp.channel = i;
            tmp.offset = 0.0;
            m_fArrOffset.append(tmp.offset);
            m_AnalogInfo.append(tmp);
        }
    }
}

void AnalogInputModel::setOffset(int channel, double value)
{
    m_fArrOffset[channel] = value;
    emit offsetChanged();
}

int AnalogInputModel::getSlaveType()
{
    return m_nCurSlaveType;
}

void AnalogInputModel::clearAnalogInputData()
{
    m_fArrValue.clear();
    for(int i=0;i<dwtype::SLAVE_CH_MAX;i++)
        m_fArrValue.append(0.0);
}

void AnalogInputModel::setCurIndex(int value)
{
    m_mutex.lock();
    m_nCurIndex = value;
    m_mutex.unlock();
    emit curIndexChanged();
}

void AnalogInputModel::setAnalogInputValue(double aiData[dwtype::AI_CH_MAX])
{
    m_mutex.lock();
    for(int i=0;i<dwtype::AI_CH_MAX;i++)
        m_fArrValue[i] = aiData[i];
    m_mutex.unlock();
    emit valueChanged();
}

void AnalogInputModel::setModbusInputValue(double modbusData[dwtype::SLAVE_CH_MAX])
{
    m_mutex.lock();
    for(int i=0;i<dwtype::SLAVE_CH_MAX;i++)
        m_fArrModbusValue[i] = modbusData[i];
    m_mutex.unlock();
    emit modbusValueChanged();
}

void AnalogInputModel::setSlaveType(int type)
{
    m_mutex.lock();
    m_nCurSlaveType = type;
    m_mapSlaveType[QString::number(m_nCurIndex)] = QString::number(type);


    for(int i=m_AnalogInfo.length()-1;i>=0;i--)
    {
        if(m_AnalogInfo.at(i).addr == m_nCurIndex)
        {
            m_AnalogInfo.removeAt(i);
        }
    }

    m_fArrOffset.clear();
    int len = (m_nCurSlaveType == 0)?10:16;

    for(int i=0;i<len;i++)
    {
        st_analog_info tmp;
        tmp.addr = m_nCurIndex;
        tmp.channel = i;
        tmp.offset = 0.0;
        m_fArrOffset.append(tmp.offset);
        m_AnalogInfo.append(tmp);
    }

    m_mutex.unlock();
    emit slaveTypeChanged();
    emit modbusValueChanged();
}

void AnalogInputModel::setSlaveCh8(double value)
{
    m_mutex.lock();
    m_fSlaveCh8 = value;
    m_mutex.unlock();
    emit slaveCh8Changed();
}

void AnalogInputModel::setSlaveCh9(double value)
{
    m_mutex.lock();
    m_fSlaveCh9 = value;
    m_mutex.unlock();
    emit slaveCh9Changed();
}

void AnalogInputModel::updateAnalogInputSetting()
{
    int index = 0;
    for(int i=0;i<m_AnalogInfo.length();i++)
    {
        double term[4];
        memset(term, 0x00, sizeof(term));
        if(m_AnalogInfo[i].addr == m_nCurIndex)
        {
            m_AnalogInfo[i].channel = index;
            m_AnalogInfo[i].offset = m_fArrOffset.at(index);

            index++;
        }
    }
}

int AnalogInputModel::getChMax()
{
    int ret = dwtype::SLAVE_CH_MAX_OLD;
    int slaveType = CONFIG->getSlaveType(QString::number(m_nCurIndex)).toInt();

    if (slaveType != dwtype::E_SLAVE_TYPE_CT8AI2)
        ret = dwtype::SLAVE_CH_MAX;

    return ret;
}

int AnalogInputModel::getCurIndex()
{
    return m_nCurIndex;
}

QList<double> AnalogInputModel::getValue()
{
    return m_fArrValue;
}

QList<double> AnalogInputModel::getOffset()
{
    return m_fArrOffset;
}

int AnalogInputModel::getInputType()
{
    return m_nInputType;
}

QList<double> AnalogInputModel::getModbusValue()
{
    return m_fArrModbusValue;
}

double AnalogInputModel::getSlaveCh8()
{
    return m_fSlaveCh8;
}

double AnalogInputModel::getSlaveCh9()
{
    return m_fSlaveCh9;
}

void AnalogInputModel::setInputType(int value)
{
    m_nInputType = value;

    if(value == 0)  //  4~20 mA DC
    {
        for(int i=0;i<dwtype::AI_CH_MAX;i++)
        {
            m_fArrOffset[i] = 0.0;
        }
    }
    else    //  0 ~ 100mA AC
    {
        for(int i=0;i<dwtype::AI_CH_MAX;i++)
        {
            m_fArrOffset[i] = 0.0;
        }
    }

    updateAnalogInputSetting();
    loadAddr();

    emit inputTypeChanged();
}
