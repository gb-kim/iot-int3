#ifndef TDAH_H
#define TDAH_H

#include <QDateTime>
#include <QMap>
#include <QByteArray>
#include <cmath>

#include "PacketParser.h"
#include "PacketType.h"
#include "DBMngr.h"
#include "CRC16.h"
#include "ConfigMngr.h"
#include "IOT_feature.h"
#include "GlobalVariable.h"
#include "ItemSettingModel.h"

class TDAH
{
public:
    enum{
        E_NORMAL_TDAH = 0,
        E_DUMMY_TDAH,
        E_NTP_TDAH
    };
public:
    TDAH();
    ~TDAH();

    void setThreadId(int id);
    QMap<int, QByteArray> getSendMapData();
    void resultUpdate(int id);
    void resultUpdateDisp(int id);
    void convertFromTDAH_toTFDH(int id, QByteArray data);
    void createTDAH(QDateTime curDatetime);
    void createMissedTDAH(QDateTime curDatetime, st_stack_info stack, QString type);
    void createDummyTDAH(QString curDatetime, st_stack_info stack, QString type);
    void insertDummyTdahUi5MinData(QString curDatetime, QString stackCode, QList<st_item_info> itemList, QList<st_5min> &minData, QStringList &removeItems);
    // void insertDummyTdahUi30MinData(QString curDatetime, QString stackCode, QList<st_item_info> itemList, QList<st_30min> &minData, QStringList &removeItems);
    void insertDummyTdahUi30MinData(QList<st_30min> minData);
    QStringList getTodhMissedDateList(QDateTime begin, QDateTime end, QString stackCode, QString type);
    void createMissedData(QDateTime begin, QDateTime end);
    void generateTransData(bool withTdfh=false, bool withTnoh=false);
    void generateTransDataToDisp(bool is30Min = false);
    void generateTodhData(QString stack);
    void generateTfdhTransData();

    void regenerateTDAH(int type, QDateTime datetime, QString stack);


private:
    void readCollectData(QDateTime dt);
    QList<st_5sec> read5SecData(st_item_info itemInfo, QString &typeName, bool ignoreDisconn=false);
    st_5min create5MinUiData(st_item_info itemInfo, QList<st_5sec> secData, QString &typeName);

    void create5Min(QDateTime curDt, st_stack_info stackInfo, QList<st_item_info> itemList, QStringList &exceptionItem);
    void checkPreventStatus(QList<st_5min> &minData);
    void insert5MinUiData(QDateTime curDt, QList<st_5min> minData);
    void create5MinRawData(QDateTime curDt, st_stack_info stackInfo, QList<st_5min> minData, QString typeName, bool isDisp=false);
    void removeUnsend5MinItem(QStringList removeItems, QList<st_5min>& minData);

    void create30Min(QDateTime curDt, st_stack_info stackInfo, QList<st_item_info> itemList, QStringList exceptionItem);
    QList<st_5min> get30MinItemData(QDateTime curDt, st_item_info item);
    QList<st_30min> create30MinUiData(QDateTime curDt, QList<st_item_info> itemList, QString &typeName, st_stack_info stackInfo);
    void insert30MinUiData(QList<st_30min> ui30MinData);
    bool check5MinSendCondition(QDateTime curDt, st_stack_info stackInfo, QList<st_30min> ui30MinData);
    void create30MinRawData(QDateTime curDt, st_stack_info stackInfo, QList<st_30min> uiData, QString typeName, bool isDisp=false);
    void createTNOHRawData(QDateTime curDt, st_stack_info stackInfo, QList<st_30min> uiData, bool isSend);
    void removeUnsend30MinItem(QStringList removeItems, QList<st_30min>& uiData);
    void checkTofh();

private:
    DBMngr *m_dbMngr;
    QMap<int, QByteArray> m_qMap;
    st_system_info m_sysInfo;
    int m_nThreadId = -1;
    bool m_bIsTofh;

#if FEATURE_SLAVE_CT_PORT_ERR_MONITOR
    bool m_bIsOverVoltage = false;
#endif

//    QList<st_5sec> m_arr5SecData;
//    QList<st_5min> m_arr5MinData;
};

#endif // TDAH_H
