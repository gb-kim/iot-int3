#ifndef MODBUSSETTINGMODEL_H
#define MODBUSSETTINGMODEL_H

#include <QObject>

class ModbusSettingModel : public QObject
{
    Q_OBJECT
    enum{ E_MODBUS_DEV_LIMIT = 5 };

    Q_PROPERTY(QList<int> mbChannel1 READ getMbChannel1 WRITE setMbChannel1 NOTIFY mbChannel1Changed)
    Q_PROPERTY(QList<int> mbChannel2 READ getMbChannel2 WRITE setMbChannel2 NOTIFY mbChannel2Changed)

    Q_PROPERTY(int commType READ getCommType WRITE setCommType NOTIFY commTypeChanged)
    Q_PROPERTY(int baudrate READ getBaudrate WRITE setBaudrate NOTIFY baudrateChanged)
    Q_PROPERTY(int delayTime READ getDelayTime WRITE setDelayTime NOTIFY delayTimeChanged)

public:
    explicit ModbusSettingModel(QObject *parent = nullptr);
    static ModbusSettingModel* getInstance();

public:
    Q_INVOKABLE void loadModbusInfo();
    Q_INVOKABLE void saveModbusInfo();
    Q_INVOKABLE void setModbusAddr(int type, int ch, int addr);

public:
    QList<int> getMbChannel1();
    QList<int> getMbChannel2();

    int getCommType();
    int getBaudrate();
    int getDelayTime();

public slots:
    void setMbChannel1(QList<int> val);
    void setMbChannel2(QList<int> val);

    void setCommType(int val);
    void setBaudrate(int val);
    void setDelayTime(int val);

private:
    QList<int> m_nListmbChannel1;
    QList<int> m_nListmbChannel2;
    int m_nProtocolType;
    int m_nBaudrate;
    int m_nDelayTime;

signals:
    void mbChannel1Changed();
    void mbChannel2Changed();

    void commTypeChanged();
    void baudrateChanged();
    void delayTimeChanged();
};

#endif // MODBUSSETTINGMODEL_H
