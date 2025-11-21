#ifndef ANALOGINPUTMODEL_H
#define ANALOGINPUTMODEL_H

#include <QObject>
#include <QMutex>

#include "ConfigMngr.h"
#include "ItemSettingModel.h"

#include "dw_types.h"

class AnalogInputModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int curIndex READ getCurIndex WRITE setCurIndex NOTIFY curIndexChanged)
    Q_PROPERTY(QList<double> value READ getValue NOTIFY valueChanged)
    Q_PROPERTY(QList<double> offset READ getOffset NOTIFY offsetChanged)
    Q_PROPERTY(int inputType READ getInputType WRITE setInputType NOTIFY inputTypeChanged)
    
    Q_PROPERTY(int slaveType READ getSlaveType WRITE setSlaveType NOTIFY slaveTypeChanged)
    Q_PROPERTY(QList<double> modbusValue READ getModbusValue NOTIFY modbusValueChanged)
    Q_PROPERTY(double slaveCh8 READ getSlaveCh8 WRITE setSlaveCh8 NOTIFY slaveCh8Changed)
    Q_PROPERTY(double slaveCh9 READ getSlaveCh9 WRITE setSlaveCh9 NOTIFY slaveCh9Changed)

public:
    Q_INVOKABLE void loadConfig();
    Q_INVOKABLE void loadAddr();
    Q_INVOKABLE void goToPrevAddr();
    Q_INVOKABLE void goToNextAddr();
    Q_INVOKABLE void setOffset(int channel, double value);
    Q_INVOKABLE void saveData();
    Q_INVOKABLE void resetIndex();


    Q_INVOKABLE void clearAnalogInputData();

public:
    explicit AnalogInputModel(QObject *parent = nullptr);
    static AnalogInputModel* getInstance();

    void setAnalogInputValue(double aiData[dwtype::AI_CH_MAX]);
    void setModbusInputValue(double modbusData[dwtype::SLAVE_CH_MAX]);

    void updateAnalogInputSetting();

    int getCurIndex();
    QList<double> getValue();
    QList<double> getOffset();
    int getInputType();
    
    int getSlaveType();
    QList<double> getModbusValue();
    double getSlaveCh8();
    double getSlaveCh9();

public slots:
    void setInputType(int value);
    void setSlaveType(int type);
    void setSlaveCh8(double value);
    void setSlaveCh9(double value);

    void setCurIndex(int value);

private:
    int getChMax();

private:
    QMutex m_mutex;
    QList<double> m_fArrValue;
    QList<double> m_fArrOffset;
    QList<double> m_fArrModbusValue;
    int m_nInputType;
    int m_nCurIndex;
    int m_nCurSlaveType;
    QMap<QString, QString> m_mapSlaveType;

    double m_fSlaveCh8;
    double m_fSlaveCh9;

    QList<st_analog_info> m_AnalogInfo;

signals:
    void curIndexChanged();
    void valueChanged();
    void offsetChanged();
    void inputTypeChanged();
    void rtdValueChanged();
    void slaveTypeChanged();
    void modbusValueChanged();
    void slaveCh8Changed();
    void slaveCh9Changed();
};

#endif // ANALOGINPUTMODEL_H
