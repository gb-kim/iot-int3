#ifndef DBMNGR_H
#define DBMNGR_H

#include <unistd.h>

#include "IOT_feature.h"
#include "SHA256.h"

#include "DBConst.h"

#include "dw_types.h"
#include "IOT_DISCHARGE_CODE.h"
#include "IOT_PREVENTION_CODE.h"
#include "IOT_VENTILATION_CODE.h"
#include "IOT_ITEM_CODE.h"
#include <QMutex>
#include <QDateTime>

#include "mysql/mysql.h"
#include "mysql/mysqld_error.h"

class DBMngr
{
    enum { E_MISSED_DATA_PERIOD = 7 };  //  days
    enum { E_SLAVE_LIMIT = 5 };
public:
    DBMngr();
    ~DBMngr();

    void init();
    void close();

    MYSQL_RES* executeSelectQuery(QString q, bool isConfiguring=false);
    void executeQueryNonblock(QStringList qryList);
    void executeQuery(QStringList qryList);
    void hexString(char* dest, char* src, int len);

    QStringList getTableList(QString cmpStr);

private:
    void connectMysql();
    MYSQL_RES* _select(char *qry);
    void _exec(char *qry);
    MYSQL* getDbConn();

    void createDefaultTable();
    void updateTableColumn();
    void insertDefaultDischargeCode();
    void insertDefaultPreventioneCode();
    void insertDefaultVentilationCode();
    void insertDefaultItemCode();
    void insertDefaultUserCode();
    void insertDefaultCode(int type, QMap<QString,QString> mapData);
    void insertDefaultData();
    void insertDefaultAnalogInput();
    void updateSettingData();
    void checkVersion();

#if FEATURE_FACTORY
    void checkFactoryMode();
#endif

private:
    QMutex m_mtx;
    MYSQL *m_dbConn;
    bool m_isbloked;
};

#endif // DBMNGR_H
