#ifndef MODBUSPOWERMETERTHREAD_H
#define MODBUSPOWERMETERTHREAD_H

#include <QObject>
#include <QThread>
#include <QSerialPort>

class ModbusPowerMeterThread : public QThread
{
    Q_OBJECT
    enum{
        E_ADDR_POWER_M = 32,
        E_ADDR_POWER_G = 530,
    };

public:
    explicit ModbusPowerMeterThread();
    void setDevice(QString portName);

private:
    bool open(QSerialPort *serial);
    QByteArray createInputRegisterCmd(int addr, int len);
    void parserRecvData(QByteArray recvData, int recvType);

protected:
    void run() override;

private:
    QString m_sPortName;
    int m_nSlaveAddress;

signals:

};

#endif // MODBUSPOWERMETERTHREAD_H
