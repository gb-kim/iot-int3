#ifndef CONFIGMNGR_H
#define CONFIGMNGR_H

#include <QObject>
#include <QList>
#include <QMutex>
#include <QDir>
#include <QFile>

#include "CalUtil.h"
#include "LogUtil.h"
#include "DBMngr.h"
#include "IOT_feature.h"
#include "JsonUtil.h"
#include "FileUtil.h"

#define CONFIG        ConfigMngr::getInstance()

using namespace std;

class ConfigMngr : public QObject
{
    Q_OBJECT
    enum {
        E_SYSTEM_CONFIG = 0,
        E_STACK_CONFIG,
        E_ITEM_CONFIG,
        E_ANALOG_IN_CONFIG,
    };

    enum { E_DRIVE_MODE_ALTER = 1 };

public:
    enum{
        E_LOCAL_IP_1 = 0,
        E_LOCAL_VPN_SERVER,
        E_LOCAL_IP_2,
        E_LOCAL_DCS_SERVER
    };

public:
    explicit ConfigMngr(QObject *parent = nullptr);
    ~ConfigMngr();

    static ConfigMngr* getInstance();
    void checkConfigFile(QString path);
    void initConfig(QString path);
    void loadConfig(QString path);
    void copyConfig(QString path);
    bool makeConfig();

    bool isChangedSysInfo();
    bool isChangedStackInfo();
    bool isChangedItemInfo(char flag);
    bool isChangedNetInfo();
    bool isChangedModbus(char flag);
    bool isChangedAnalogInput(char flag);

    void removeSavedData();
    void setUpdateGWModel(QString gwModel);

    st_system_info getSystemInfo();
    QList<st_stack_info> getStackInfo();
    st_stack_info getStackInfo(int idx);
    st_stack_info getStackInfo(QString stackCode);

    QList<st_item_info> getItemInfo(QString stack);
    QList<st_item_info> getItemInfo();
    QList<st_item_info> getItemInfoAlt(QString stack);
    QList<st_item_info> getItemInfoAlt();
    void setItemInfoAlt(QList<st_item_info> itemList);
    void setItemInfoAltRep(st_item_info item);

    QList<st_net_info> getNetworkInfo();

    QList<st_analog_info> getAnalogInfo();
    QList<st_analog_info> getAnalogInfo(int idx);

    QMap<QString, QString> getSlaveTypeInfo();

    QString getModbusAddress(int idx);
    QStringList getModbusAddress();
    QList<QString> getModbusAddressList();
    QList<st_coeff> getSlaveCoefficient();

    QDateTime getDisWaitTime(QString stackCode);
    QDateTime getPrevWaitTime(QString stackCode);

    int getOverallViewType();

    int getDebuggingPort();

    bool getPowerMeterMode();

    void createInterfaceFile();
    void createRouteTable();

    bool getExhibitionMode();

    bool getVpnPopupStatus();

    int getProtocolType();
    bool getFactoryCheckStatus();

    int getBaudRate();

    bool getModbusTcpStatus();

    int getMonitoringMode();
    void setMonitoringMode(int mode);

    void updateDbEtcTable(QString key, QString value);

    void setSystemInfoToJson(st_system_info data);
    void setStackInfoToJson(QList<st_stack_info> data);
    void setItemInfoToJson(QList<st_item_info> data, bool isSave=false);
    void changeItemStakCode(QString prevStackCode, QString stackCode);
    void setNetworkInfoToJson(QList<st_net_info> data, bool isLocalChanged);
    void setModbusInfoToJson(int idx, QString val);
    void setAnalogInfoToJson(QList<st_analog_info> data);
    void setEtcInfoToJson(QString key, QString value);
    void setSlaveTypeInfoToJson(QMap<QString, QString> slaveTypeMap);
    void setTempEtcInfoToJson(QString key, QString value);

    void loadSystemInfoFromJson();
    void loadStackInfoFromJson();
    void loadItemInfoFromJson();
    void loadNetworkInfoFromJson();
    void loadModbusInfoFromJson();
    void loadEtcInfoFromJson();
    void loadAnalogInfoFromJson();
    void loadTempEtcInfoFromJson();

    QString getEtcValue(QString key);
    QString getSlaveType(QString slaveId);
    QString getTempEtcValue(QString key);

    void setDbBlock();
    void setDbUnBlock();
    bool getDbBlock();

    QJsonObject getJsonObject(QString path);
    void setJsonObject(QJsonObject &obj, QString path);

private:
    void readSystemInfoToJson(QJsonObject obj);
    void readStackInfoToJson(QJsonObject obj);
    void readItemInfoToJson(QJsonObject obj);
    void readNetworkInfoToJson(QJsonObject obj);
    void readModbusInfoToJson(QJsonObject obj);
    void readAnalogInfoToJson(QJsonObject obj);
    void readEtcToJson(QJsonObject obj);
    void readSlaveTypeToJson(QJsonObject obj);
    void readTempEtcToJson(QJsonObject obj);

    bool checkSystemInfo(QString path);
    bool checkStackInfo(QString path);
    bool checkItemInfo(QString path);
    bool checkAnalogInfo(QString path);
    bool checkTempEtcInfo(QString path);
    bool checkIPv4Format(QString addr);
    bool verifyModbusTcpAddr(QString ip, QString port, QString netmask, QString gateway);

    // ----------------------------------------------------
    // old read config from db
    // ----------------------------------------------------
    void readSystemInfo();
    void readStackInfo();
    void readItemInfo();
    void readNetworkInfo();
    void readAnalogInfo();
    void readModbusAddr();
    void readEtc();

private:
    DBMngr* m_dbMngr;
    QMutex m_mutex;
    QMutex m_mutexItem;

    int m_nBlockLoop;

    bool m_bSysInfoChanged;
    bool m_bStackInfoChanged;
    char m_cItemInfoChanged;
    bool m_bNetInfoChanged;
    char m_cModbusChanged;
    char m_cAnalogInputChanged;

    st_system_info m_systemInfo;
    QList<st_stack_info> m_stackInfo;
    QList<st_item_info> m_itemInfo;
    QList<st_item_info> m_itemInfoAlt;
    QList<st_net_info> m_networkInfo;
    QList<st_analog_info> m_analogInfo;

    QStringList m_modbusAddr;

    QJsonObject m_systemObj;
    QJsonObject m_stackObj;
    QJsonObject m_itemObj;
    QJsonObject m_analogInObj;
    QJsonObject m_tmpEtcObj;

    QMap<QString, QString> m_etc;
    QMap<QString, QString> m_slaveType;
    QMap<QString, QString> m_tmpEtc;

    int m_nOverallViewType;
    int m_nDebuggingPort;
    bool m_nPowerMeterMode;
    bool m_bVpnPopupStatus;
    bool m_nExhibitionMode;
    int m_nProtocolType;
    bool m_bFactoryStatus;
    int m_nBaudRate;
    bool m_bModbusTcpStatus;
    int m_nMonitoringMode;

    bool m_bIsDbBlocked;

signals:

};

#endif // CONFIGMNGR_H

