#ifndef MODBUSRTURECEIVETHREAD_H
#define MODBUSRTURECEIVETHREAD_H

#include <QObject>
#include <QThread>
#include <QSerialPort>

#include "IOT_feature.h"

class ModbusRtuRecieveThread : public QThread
{
    Q_OBJECT
    enum{
        CMD_HOLDING_REGISTER= 0x03,
        CMD_INPUT_REGISTER = 0x04,
        CMD_SINGLE_COIL = 0x05,
    };

    enum{
        E_PROTOCOL_TYPE_MODBUS = 0,
        E_PROTOCOL_TYPE_SIGNAL
    };

    enum{
        E_MAP_AI_CT_CH0 = 0,
        E_MAP_AI_CT_CH1,
        E_MAP_AI_CT_CH2,
        E_MAP_AI_CT_CH3,
        E_MAP_AI_CT_CH4,
        E_MAP_AI_CT_CH5,
        E_MAP_AI_CT_CH6,
        E_MAP_AI_CT_CH7,
        E_MAP_AI_4_20MA_CH8,
        E_MAP_AI_4_20MA_CH9,
//        E_MAP_AI_0_5V,
//        E_MAP_I2C,
//      E_MAP_RTD_ERR_CODE,

        E_MAP_MAX
    };
public:
    explicit ModbusRtuRecieveThread();
    void setDevice(QString portName, int idx);
//    void startSender(QString portName, int idx);

private:
    void getSlaveAddr();
    bool open(QSerialPort *serial);
    void openModbus();
    QByteArray createInputRegisterCmd(int addr);
    void parserRecvData(QByteArray recvData);

    void AnalogInputLinearity(int slaveId, int channel, int &Value);

protected:
    void run() override;

private:
    QString m_sPortName;
    int m_nClientId;
    QList<int> m_nSlaveAddress;

    QList<st_coeff> m_stCoeff;

    int m_nProtocolType;
    int m_nBaudrate;

signals:

};

#endif // MODBUSRTURECEIVETHREAD_H
