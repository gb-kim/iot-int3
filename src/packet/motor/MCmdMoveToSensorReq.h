#ifndef MCMDMOVETOSENSORREQ_H_
#define MCMDMOVETOSENSORREQ_H_

#include "IOPacketBase.h"

class MCmdMoveToSensorReq : public IOPacketBase
{
public:
    typedef enum tagMotorSensorIndex
    {
        MOTOR_SENSOR_INDEX_0 = 0,
        MOTOR_SENSOR_INDEX_1,
    } MotorSensorIndex;

public:
    MCmdMoveToSensorReq();
    MCmdMoveToSensorReq(uint8_t slaveID, uint8_t dir, uint8_t sensorIndex);
    virtual ~MCmdMoveToSensorReq();

    int32_t  FromPacket(char *pData, int32_t nData);
    bool     ToPacket(char *pData, int32_t &nData);

    void     SetDir(uint8_t dir) { m_nDir = dir;  }
    uint8_t  GetDir()            { return m_nDir; }

    void     SetSensorIndex(uint8_t index) { m_nSensorIndex = index; }
    uint8_t  GetSensorIndex()              { return m_nSensorIndex;  }

private:
    uint8_t    m_nDir;
    uint8_t    m_nSensorIndex;
};

#endif // MCMDMOVETOSENSORREQ_H_
