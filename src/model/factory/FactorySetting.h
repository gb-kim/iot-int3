#ifndef FACTORYSETTING_H
#define FACTORYSETTING_H

#include <QObject>
#include <unistd.h>

class FactorySetting : public QObject
{
    enum{
        E_MAIN_BOARD_AI = 0,
        E_SLAVE_1,
        E_SLAVE_2,
        E_SLAVE_3,
        E_SLAVE_4
    };

    Q_OBJECT   
    Q_PROPERTY(bool facStatus READ getFacStatus NOTIFY facStatusChanged)

    Q_PROPERTY(int slaveId READ getSlaveId WRITE setSlaveId NOTIFY slaveIdChanged)
    Q_PROPERTY(int slaveType READ getSlaveType WRITE setSlaveType NOTIFY slaveTypeChanged)
    Q_PROPERTY(bool hasItem READ getHasItem NOTIFY hasItemChanged)
    Q_PROPERTY(QStringList listItemCode READ getListItemCode NOTIFY listItemCodeChanged)
    Q_PROPERTY(QStringList listItemMax READ getListItemMax NOTIFY listItemManChanged)

public:
    Q_INVOKABLE void confirmAnalog(int type, int succ);
    Q_INVOKABLE void readItemInfo();
    Q_INVOKABLE void reboot();
    Q_INVOKABLE bool isValidSlaveId(int slaveId);
    Q_INVOKABLE int getValidIdTotalCnt();

public:
    explicit FactorySetting(QObject *parent = nullptr);
    static FactorySetting* getInstance();

    bool getFacStatus();

    int getSlaveId();
    int getSlaveType();
    bool getHasItem();
    QStringList getListItemCode();
    QStringList getListItemMax();

public slots:
    void setSlaveId(int idx);
    void setSlaveType(int type);

private:
    void saveConfirmInfo(int id);

private:
    bool m_bFactoryStatus;

    int m_nSlaveId;
    int m_nCurSlaveType;
    bool m_bHasItems;
    QStringList m_sListItemCode;
    QStringList m_sListitemMax;
    QList<int> m_listValidSlaveId;

signals:
    void facStatusChanged();

    void slaveIdChanged();
    void slaveTypeChanged();
    void hasItemChanged();
    void listItemCodeChanged();
    void listItemManChanged();
};

#endif // FACTORYSETTING_H

