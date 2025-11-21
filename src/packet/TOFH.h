#ifndef TOFH_H
#define TOFH_H

#include <QObject>
#include <QDateTime>

#include "PacketParser.h"
#include "PacketType.h"
#include "DBMngr.h"
#include "ConfigMngr.h"

class TOFH
{
    enum { E_CREATE_DATE_COUNT = -3 };
    enum {
        E_PERIOD_5MIN = 300,
        E_PREIOD_30IN = 1800
    };
public:
    TOFH(QString stackCode = "");
    ~TOFH();

    void setThreadId(int id);
    void createTOFH();
    void generateTransData(bool isDump);
    QMap<int, QByteArray>  getSendMapData();
    void resultUpdate(int id);
    void resultUpdateDumpTable(int id);
    int getSize();

private:
    DBMngr *m_dbMngr;
    QMap<int, QByteArray> m_qMap;
    st_system_info m_sysInfo;
    int m_nThreadId = -1;
    bool m_bIsDump;
    QString m_sStackCode;


private:
    void makeTofh5Min(QString stackCode, QString createDate, QString createTime, int cnt, QString timdData);
    void makeTofh30Min(QString stackCode, QString createDate, QString createTime, int cnt, QString timdData);

    void appendSendData(QString qry);
    QMap<QString, QStringList> getMissedTofhMinData(QString stackCode, QString type);
    QStringList getCreateDateTime(QString stackCode, QString type);
};

#endif // TOFF_H
