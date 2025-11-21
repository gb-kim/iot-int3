#ifndef TDDH_H
#define TDDH_H

#include <QDateTime>
#include <QMap>
#include <QByteArray>

#include "PacketParser.h"
#include "PacketType.h"
#include "DBMngr.h"
#include "CRC16.h"
#include "ConfigMngr.h"
#include "IOT_feature.h"
#include "ItemSettingModel.h"

class TDDH
{
    enum { E_CREATE_DATE_COUNT = -30 };
    enum {
        E_5MIN_LIMIT = 288,
        E_30MIN_LIMIT = 48
    };

public:
    enum{
        E_NORMAL_TDAT = 0,
        E_DUMMY_TDAT,
        E_NTP_TDAT
    };

public:
    TDDH(QString stackCode = "");
    ~TDDH();

    void setThreadId(int id);
    void createTDDH();
    void createMissedTDDH();
    QMap<int, QByteArray> getSendMapData();
    void generateTransData(bool isDump);
    void resultUpdate(int id);
    int getSize();

private:
    QList<QDate> getMissedTDDH();
    void createTDDH5Min(QList<QDate> dt, st_stack_info stackInfo);
    QByteArray getBody5MinData(QDate date, QString stackCode);
    QByteArray getCount5MinData(QDate date, QString stackCode);
    QByteArray readItem5MinData(QDate date, QString facCode, QString facNumber, QString itemCode, QString stackCode);

    void createTDDH30Min(QList<QDate> dt, st_stack_info stackInfo);
    QByteArray getBody30MinData(QDate date, QString stackCode);
    QByteArray getCount30MinData(QDate date, QString stackCode);
    QByteArray readItem30MinData(QDate date, QString facCode, QString facNumber, QString itemCode, QString stackCode);
    void appendSendData(QString qry);

private:
    DBMngr *m_dbMngr;
    QMap<int, QByteArray> m_qMap;
    st_system_info m_sysInfo;
    int m_nThreadId = -1;
    QString m_sStackCode;
};

#endif // TDDH_H
