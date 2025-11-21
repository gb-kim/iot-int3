#ifndef MODBUSTCPSLAVETHREAD_H
#define MODBUSTCPSLAVETHREAD_H

#include <QObject>
#include <QThread>
#include <QSerialPort>
#include <QSerialPortInfo>
#include "modbus/modbus.h"
#include "modbus/modbus-tcp.h"

class ModbusTcpSlaveThread : public QThread
{
    Q_OBJECT
public:
    ModbusTcpSlaveThread();
    ~ModbusTcpSlaveThread();

private:
    bool initModbusServer();
    void initInputRegData();
    void setInputRegData();

    void flushTcpSocket();


protected:
    void run() override;

private:
    uint16_t MB_BIT_ADDRESS;
    uint16_t MB_BIT_NB;
    uint16_t MB_INPUT_BIT_ADDRESS;
    uint16_t MB_INPUT_BIT_NB;
    uint16_t MB_REGISTERS_ADDRESS;  // holding reg addr (read-write reg)
    uint16_t MB_REGISTERS_NB;      // number of holding reg
    uint16_t MB_INPUT_REGISTERS_ADDRESS;  // input reg addr (read only reg)
    uint16_t MB_INPUT_REGISTERS_NB;      // number of input reg

    modbus_t *m_pModbusCtx;
    modbus_mapping_t *m_pModbusMapping;
    uint16_t *m_pInputRegister;
    uint8_t *m_pQuery;
    int m_nSocket;
    QString m_sModbusLocalIp;
    int m_nModbusLocalPort;
};

#endif // MODBUSTCPSLAVETHREAD_H
