#ifndef MODBUSRTUMASTERTHREAD_H
#define MODBUSRTUMASTERTHREAD_H

#include <QObject>
#include <QThread>
#include <QList>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include "modbus/modbus.h"
#include "util/LogUtil.h"

class ModbusRtuMasterThread : public QThread
{
    Q_OBJECT
    enum{ E_SLAVE_CHANNEL_CNT = 16 };
    enum{ E_SLAVE_CHANNEL_CNT_OLD = 10 };

public:
    ModbusRtuMasterThread();
    ~ModbusRtuMasterThread();

public:
    void setDevice(QString portName, int idx);

private:
    void getRtuSlaveAddr();
    void showRecvModbusLog(int addr, int slaveType, int len, uint16_t* data);

    void appendOffset(int ch, double *data);

protected:
    void run() override;



private:
    bool m_bIsStarted;
    QString m_sPortName;
    int m_nClientId;
    QList<int> m_nRtuSlaveAddrList;
    int m_nDelayTime;

    bool m_bIsFirst;


signals:

public slots:
};

#endif // MODBUSRTUMASTERTHREAD_H
