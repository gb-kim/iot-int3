#ifndef ITEMSETTINGMODEL_H
#define ITEMSETTINGMODEL_H

#include <QObject>
#include <QMap>
#include <qqml.h>

#include "IOT_feature.h"

#include "DBMngr.h"

#include "ConfigMngr.h"

class ItemSettingModel : public QObject
{
    public:
        enum DriveMode
        {
            E_DRIVE_MODE_NORMAL,  //  Normal
            E_DRIVE_MODE_ALTER  //  Alternation
        };

    Q_OBJECT
    Q_PROPERTY(int totalCnt READ getTotalCnt NOTIFY totalCntChanged)
    Q_PROPERTY(int curIndex READ getCurIndex NOTIFY curIndexChanged)

    Q_PROPERTY(int stackIdx READ getStackIdx WRITE setStackIdx)
    Q_PROPERTY(QString stackCode READ getStackCode)
    Q_PROPERTY(int facType READ getFacType WRITE setFacType NOTIFY facTypeChanged)
    Q_PROPERTY(QString facCode READ getFacCode WRITE setFacCode NOTIFY facCodeChanged)
    Q_PROPERTY(QString facNumber READ getFacNumber WRITE setFacNumber NOTIFY facNumberChanged)
    Q_PROPERTY(QString facNumber2 READ getFacNumber2 WRITE setFacNumber2 NOTIFY facNumber2Changed)
    Q_PROPERTY(QString itemCode READ getItemCode WRITE setItemCode NOTIFY itemCodeChanged)
    Q_PROPERTY(QString repFacCode READ getRepFacCode WRITE setRepFacCode NOTIFY repFacCodeChanged)
    Q_PROPERTY(QString min READ getMin WRITE setMin NOTIFY minChanged)
    Q_PROPERTY(QString max READ getMax WRITE setMax NOTIFY maxChanged)
    Q_PROPERTY(QString stdMin READ getStdMin WRITE setStdMin NOTIFY stdMinChanged)
    Q_PROPERTY(QString outMin READ getOutMin WRITE setOutMin NOTIFY outMinChanged)
    Q_PROPERTY(QString outMax READ getOutMax WRITE setOutMax NOTIFY outMaxChanged)
    Q_PROPERTY(bool outUse READ getOutUse WRITE setOutUse NOTIFY outUseChanged)
    Q_PROPERTY(int commType READ getCommType WRITE setCommType NOTIFY commTypeChanged)
    Q_PROPERTY(QString modbusAddr READ getModbusAddr)
    Q_PROPERTY(int modbusAddrIdx READ getModbusAddrIdx WRITE setModbusAddrIdx NOTIFY modbusAddrIdxChanged)
    Q_PROPERTY(QString channel READ getChannel WRITE setChannel NOTIFY channelChanged)
    Q_PROPERTY(int status READ getStatus WRITE setStatus NOTIFY statusChanged)
    Q_PROPERTY(int use READ getUse WRITE setUse NOTIFY useChanged)
    Q_PROPERTY(int send READ getSend WRITE setSend NOTIFY sendChanged)
    Q_PROPERTY(int modbusSendAddr READ getModbusSendAddr WRITE setModbusSendAddr NOTIFY modbusSendAddrChanged)
    Q_PROPERTY(QStringList relationShipStack READ getRelationShipStack WRITE setRelationShipStack NOTIFY relationShipStackChanged)
    Q_PROPERTY(QStringList relationShipRepCode READ getRelationShipRepCode WRITE setRelationShipRepCode NOTIFY relationShipRepCodeChanged)
    Q_PROPERTY(QStringList relationShipFacCode READ getRelationShipFacCode WRITE setRelationShipFacCode NOTIFY relationShipFacCodeChanged)
    Q_PROPERTY(int drvMode READ getDrvMode WRITE setDrvMode NOTIFY drvModeChanged)

    Q_PROPERTY(QStringList dischargeCodeList READ getDischargeCodeList NOTIFY dischargeCodeListChanged)
    Q_PROPERTY(QStringList dischargeDescList READ getDischargeDescList NOTIFY dischargeDescListChanged)
    Q_PROPERTY(QStringList preventionCodeList READ getPreventionCodeList NOTIFY preventionCodeListChanged)
    Q_PROPERTY(QStringList preventionDescList READ getPreventionDescList NOTIFY preventionDescListChanged)
    Q_PROPERTY(QStringList ventilationCodeList READ getVentilationCodeList NOTIFY ventilationCodeListChanged)
    Q_PROPERTY(QStringList ventilationDescList READ getVentilationDescList NOTIFY ventilationDescListChanged)
    Q_PROPERTY(QStringList itemCodeList READ getItemCodeList NOTIFY itemCodeListChanged)
    Q_PROPERTY(QStringList itemDescList READ getItemDescList NOTIFY itemDescListChanged)

    Q_PROPERTY(QStringList stackList READ getStackList)
    Q_PROPERTY(QStringList modbusAddrList READ getModbusAddrList)
    Q_PROPERTY(int slaveType READ getSlaveType WRITE setSlaveType NOTIFY slaveTypeChanged)

    Q_ENUM(DriveMode)

public:
    explicit ItemSettingModel(QObject *parent = nullptr);
    ~ItemSettingModel();
    static ItemSettingModel* getInstance();

public:
    Q_INVOKABLE void loadItems();
    Q_INVOKABLE void clearItems();

    Q_INVOKABLE void saveItem();
    Q_INVOKABLE void addItem();
    Q_INVOKABLE void deleteItem();
    Q_INVOKABLE void deleteItemByStack(QList<QString> stackList);
    Q_INVOKABLE void modifyItemByStack(QList<QString> stackFromList, QList<QString> stackToList);
    Q_INVOKABLE void modifyItemBySlaveType(QMap<QString, QString> slaveTypeMap);
    // Q_INVOKABLE void deleteItemByModbus(QList<QString> modbusAddr);
    Q_INVOKABLE bool checkDupItem();
    Q_INVOKABLE void goToPrevItem();
    Q_INVOKABLE void goToNextItem();

    Q_INVOKABLE void appendItemCode(QString, QString);
    Q_INVOKABLE void removeItemCode(int);

    Q_INVOKABLE void addAltItem(st_item_info);
    Q_INVOKABLE void deleteAltItem(st_item_info);
    Q_INVOKABLE bool checkDrvMode();

    Q_INVOKABLE QStringList getCurItemCodeList(int);
    Q_INVOKABLE QStringList getCurItemDescList(int);
    
    Q_INVOKABLE void resetIndex();
private:
    void createIOTCode();

    void makeRelationShipCode();
    void makeAltItem();
    void makeAltItemRep();

public:
    int getTotalCnt();
    int getCurIndex();
    int getStackIdx();
    QString getStackCode();
    int getFacType();
    QString getFacCode();
    QString getFacNumber();
    QString getFacNumber2();
    QString getItemCode();
    QString getRepFacCode();
    QString getMin();
    QString getMax();
    QString getStdMin();
    QString getOutMin();
    QString getOutMax();
    bool getOutUse();
    int getCommType();
    QString getModbusAddr();
    int getModbusAddrIdx();
    QString getChannel();
    int getStatus();
    int getUse();
    int getSend();
    int getModbusSendAddr();
    int getDrvMode();

    QStringList getRelationShipStack();
    QStringList getRelationShipRepCode();
    QStringList getRelationShipFacCode();
    QMap<QString, QMap<QString, st_item_info>> getAltItemMap();
    void setSyncCreate5Sec(bool flag);
    void makeAltItems(QList<st_item_info> itemList=QList<st_item_info>());

    QStringList getDischargeCodeList();
    QStringList getDischargeDescList();
    QStringList getPreventionCodeList();
    QStringList getPreventionDescList();
    QStringList getVentilationCodeList();
    QStringList getVentilationDescList();
    QStringList getItemCodeList();
    QStringList getItemDescList();

    QStringList getStackList();
    QStringList getModbusAddrList();
    int getSlaveType();

public slots:
    void setStackIdx(int val);
    void setFacType(int val);
    void setFacCode(QString val);
    void setFacNumber(QString val);
    void setFacNumber2(QString val);
    void setItemCode(QString val);
    void setRepFacCode(QString val);
    void setMin(QString val);
    void setMax(QString val);
    void setStdMin(QString val);
    void setOutMin(QString val);
    void setOutMax(QString val);
    void setOutUse(bool val);
    void setCommType(int val);
    void setModbusAddrIdx(int val);
    void setChannel(QString val);
    void setStatus(int val);
    void setUse(int val);
    void setSend(int val);
    void setModbusSendAddr(int val);
    void setDrvMode(int val);

    void setRelationShipStack(QStringList data);
    void setRelationShipRepCode(QStringList data);
    void setRelationShipFacCode(QStringList data);

    void setSlaveType(int type);

private:
    DBMngr *m_dbMngr;
    QMutex m_mutex;
    int m_nCurItemIdx;
    st_item_info m_curItemInfo;
    QList<st_item_info> m_listItems;
    QList<st_item_info> m_listAltItems;

    QStringList m_sRelationShipStack;
    QStringList m_sRelationShipRepCode;
    QStringList m_sRelationShipFacCode;
    QMap<QString, QMap<QString, st_item_info>> m_mapAltItem;  // QMap[facCode][itemCode][st_item_info]
    QMap<QString, QString> m_mapAltItemRepCode;  // QMap[facCode][itemCode]
    bool m_bSyncCreate5Sec;  // Synchronize with create5secData()

    QStringList m_sDischargeCodeList;
    QStringList m_sDischargeDescList;
    QStringList m_sPreventionCodeList;
    QStringList m_sPreventionDescList;
    QStringList m_sVentilationCodeList;
    QStringList m_sVentilationDescList;
    QStringList m_sItemCodeList;
    QStringList m_sItemDescList;
    QStringList m_sCurItemCodeList;
    QStringList m_sCurItemDescList;

    QStringList m_sStackList;
    QStringList m_sModbusAddrList;
    int m_nCurSlaveType;
    QMap<QString, QString> m_mapSlaveType;

    QString m_strPrevFacDesc;

signals:
    void totalCntChanged();
    void curIndexChanged();

    void facTypeChanged();
    void facCodeChanged();
    void facNumberChanged();
    void facNumber2Changed();
    void itemCodeChanged();
    void repFacCodeChanged();
    void minChanged();
    void maxChanged();
    void stdMinChanged();
    void outMinChanged();
    void outMaxChanged();
    void outUseChanged();
    void commTypeChanged();
    void modbusAddrIdxChanged();
    void channelChanged();
    void statusChanged();
    void useChanged();
    void sendChanged();
    void modbusSendAddrChanged();

    void relationShipStackChanged();
    void relationShipRepCodeChanged();
    void relationShipFacCodeChanged();
    void drvModeChanged();

    void itemCodeListChanged();
    void itemDescListChanged();
    void dischargeCodeListChanged();
    void dischargeDescListChanged();
    void preventionCodeListChanged();
    void preventionDescListChanged();
    void ventilationCodeListChanged();
    void ventilationDescListChanged();

    void slaveTypeChanged();
};

#endif // ITEMSETTINGMODEL_H
