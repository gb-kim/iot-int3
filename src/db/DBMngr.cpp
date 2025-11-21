#include "DBMngr.h"
#include "ConfigMngr.h"

DBMngr::DBMngr()
{
    m_isbloked = false;
    connectMysql();
}

DBMngr::~DBMngr()
{
//    delete m_dbConn;
}

void DBMngr::init()
{
    // create default DB Table
    createDefaultTable();

    // update default DB Table columns
//    updateTableColumn();

    // insert default protocol facility & item Code;
    insertDefaultDischargeCode();
    insertDefaultPreventioneCode();
    insertDefaultVentilationCode();
    insertDefaultItemCode();
    insertDefaultUserCode();

    // insert default Db Table data;
//    insertDefaultData();

    // insert default Analog Input
//    insertDefaultAnalogInput();

    // update setting data
//    updateSettingData();

    // check version
//    checkVersion();

#if FEATURE_FACTORY
//    checkFactoryMode();
#endif
}

void DBMngr::close()
{
    mysql_close(m_dbConn);
}

void DBMngr::connectMysql()
{
    if( !(m_dbConn = mysql_init(static_cast<MYSQL*>(nullptr)))){        //초기화 함수
        printf("init fail\n");
    }

    m_dbConn->reconnect = 1;
#ifdef FEATURE_DESKTOP
    if(!mysql_real_connect(m_dbConn, "localhost", "root", "root", nullptr, 3306, nullptr, 0)){
        printf("connect error. : %s\n", mysql_error(m_dbConn));     //DB접속 (MYSQL*, host, id, pw, null, port, 0)
    }
#else
    if(!mysql_real_connect(m_dbConn, "localhost", "root", "", nullptr, 3306, nullptr, 0)){
        printf("connect error. : %s\n", mysql_error(m_dbConn));     //DB접속 (MYSQL*, host, id, pw, null, port, 0)
    }
#endif

    if(mysql_select_db(m_dbConn, "IOT") != 0){
        mysql_close(m_dbConn);
        printf("select_db fail. : %s\n", mysql_error(m_dbConn));
    }
}


MYSQL_RES* DBMngr::_select(char *qry)
{
    MYSQL* conn = getDbConn();
    MYSQL_RES *res = nullptr;
    if(!mysql_query(conn, qry))
        res = mysql_store_result(conn);
    else
    {
#ifdef FEATURE_BOARD_ONLY
        qDebug("_select : qry fail [%s]%s", mysql_error(conn), qry);
#endif
    }

    return res;
}

void DBMngr::_exec(char *qry)
{
    MYSQL* conn = getDbConn();
    if(mysql_query(conn, qry ))
    {
        int errnum = mysql_errno(conn);
        if((errnum != ER_NO_SUCH_TABLE)
                && (errnum != ER_DUP_ENTRY)
                && (errnum != ER_DUP_FIELDNAME)
                && (errnum != ER_MULTIPLE_PRI_KEY))
            qDebug("_exec : qry fail[%d][%s] %s", errnum, mysql_error(conn), qry);
        if(errnum == 145)
        {
            mysql_query(conn, QString("repair table UI_5SEC_%1;").arg(QDate::currentDate().toString("yyyyMMdd")).toUtf8());
            mysql_query(conn, QString("repair table RAW;").toUtf8());
        }
        else if(errnum == 130 || errnum == 126 || errnum == 127)
        {
            mysql_query(conn, QString("DROP TABLE UI_5SEC_%1;").arg(QDate::currentDate().toString("yyyyMMdd")).toUtf8());

            CONFIG->setDbBlock();
            sleep(2);
            exit(1);
        }
        else if(errnum == 1194)
            mysql_query(conn, QString("REPAIR TABLE UI_5SEC_%1;").arg(QDate::currentDate().toString("yyyyMMdd")).toUtf8());
    }

}

MYSQL* DBMngr::getDbConn()
{
    if(m_dbConn == nullptr)
        connectMysql();

    return m_dbConn;
}

void DBMngr::createDefaultTable()
{
    QStringList defaultTable;
    defaultTable.append(CREATE_TBL_ITEMS);
    defaultTable.append(CREATE_TBL_NETWORK);
    defaultTable.append(CREATE_TBL_ANALOG_IN);

    for(int i=0;i<E_MISSED_DATA_PERIOD;i++)
        defaultTable.append(CREATE_TBL_UI_SEC(QDateTime::currentDateTime().addDays(-i).toString("yyyyMMdd")));

    defaultTable.append(CREATE_TBL_UI_5MIN);
    defaultTable.append(CREATE_TBL_UI_30MIN);
    defaultTable.append(CREATE_TBL_RAW);
    defaultTable.append(CREATE_TBL_RAW_DISP);
    defaultTable.append(CREATE_TBL_HISTORY);
    defaultTable.append(CREATE_TBL_IOT_CODE);
    defaultTable.append(CREATE_TBL_ETC);

    defaultTable.append(CREATE_TBL_TDDH);
    defaultTable.append(CREATE_TBL_TOFH);
    defaultTable.append(CREATE_TBL_DUMH);
    defaultTable.append(CREATE_TBL_DUMH_TNOH);
    defaultTable.append(CREATE_TBL_DUMH_TOFH);
    defaultTable.append(CREATE_TBL_MODBUS);
    defaultTable.append(CREATE_TBL_SYSTEM);
    defaultTable.append(CREATE_TBL_STACK);
    defaultTable.append(CREATE_TBL_FACTORY);
    defaultTable.append(CREATE_TBL_TMP_UI_SEC);
    defaultTable.append(CREATE_TBL_SYSTEM_LOG);

    executeQueryNonblock(defaultTable);
}

void DBMngr::updateTableColumn()
{
    QStringList qryList;
    qryList.append("ALTER TABLE MODBUS MODIFY COLUMN _address VARCHAR(30);");
    qryList.append("ALTER TABLE ANALOG_IN ADD COLUMN _inputType INTEGER DEFAULT 0 AFTER _addr;");
    qryList.append("ALTER TABLE ITEMS ADD COLUMN _drvMode INTEGER DEFAULT 0 AFTER _modbusSendAddr;");

    executeQueryNonblock(qryList);
}

void DBMngr::insertDefaultDischargeCode()
{
    IOT_DISCHARGE_CODE discharge;
    QMap<QString, QString> disCode = discharge.getDefaultDischargeCode();
    insertDefaultCode(E_CATEGORY_DISCHARGE, disCode);
}

void DBMngr::insertDefaultPreventioneCode()
{
    IOT_PREVENTION_CODE prevention;
    QMap<QString, QString> prevCode = prevention.getDefaultPreventionCode();
    insertDefaultCode(E_CATEGORY_PREVENTION, prevCode);
}

void DBMngr::insertDefaultVentilationCode()
{
    IOT_VENTILATION_CODE ventilation;
    QMap<QString, QString> ventCode = ventilation.getDefaultVentilationCode();
    insertDefaultCode(E_CATEGORY_VENTILATION, ventCode);
}

void DBMngr::insertDefaultItemCode()
{
    IOT_ITEM_CODE items;
    QMap<QString, QString> itemCode = items.getDefaultItemCode();
    insertDefaultCode(E_CATEGORY_ITEM, itemCode);
}

void DBMngr::insertDefaultUserCode()
{
    IOT_ITEM_CODE items;
    QMap<QString, QString> itemCode;
    itemCode["P"]="적산전력";
    insertDefaultCode(E_CATEGORY_ITEM_USER_ADD, itemCode);
}

void DBMngr::insertDefaultCode(int type, QMap<QString,QString> mapData)
{
    QStringList qryList;
    QMap<QString, QString>::const_iterator i = mapData.constBegin();
    while (i != mapData.constEnd()) {
        qryList.append(QString("INSERT INTO IOT_CODE (_type, _key, _value)"
                               " VALUES (%1, '%2', '%3')"
                               " ON DUPLICATE KEY"
                               " UPDATE _type=%1, _value='%3'")
                       .arg(type).arg(i.key()).arg(i.value()) );
        ++i;
    }
    executeQueryNonblock(qryList);
}

void DBMngr::insertDefaultData()
{
    QString qry;
    qry.append("SELECT _gwModel FROM SYSTEM;");

    MYSQL_RES* res = executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;

        QString modelName = "XGATE";
        if( (row=mysql_fetch_row(res)) != nullptr)
            modelName = row[0];

        mysql_free_result(res);

        QByteArray hashCode = dutil::getBianaryHashCode();
        size_t hashLen = static_cast<unsigned long>(hashCode.length());
        char *hash = static_cast<char*>(malloc(hashLen*2+1));
        hexString(hash, hashCode.data(), hashCode.length());
        QByteArray ps = "111111";
        QStringList qryList;
        qryList.append(QString("INSERT INTO SYSTEM (_id, _pw, _fwVer, _verDate, _hashCode, _manCode, _gwModel)"
                            " VALUES (1, '%1', '%2-LUX-%3', '%4', '%5', 'DX', '%2')"
                            " ON DUPLICATE KEY"
                            " UPDATE _hashCode='%5', _fwVer='%2-LUX-%3', _verDate='%4', _gwModel='%2'")
                    .arg(QString(ps.toBase64())).arg(modelName).arg(SW_VER).arg(RELEASE_DATE)
                    .arg(hash));

        free(hash);

        qryList.append("INSERT IGNORE INTO STACK (_id, _stack) VALUES (1, '')");
        qryList.append("INSERT IGNORE INTO STACK (_id, _stack) VALUES (2, '')");
        qryList.append("INSERT IGNORE INTO STACK (_id, _stack) VALUES (3, '')");
        qryList.append("INSERT IGNORE INTO STACK (_id, _stack) VALUES (4, '')");

        qryList.append("INSERT IGNORE INTO MODBUS (_id, _address) VALUES (1, '1|2|0|0|0')");
        qryList.append("INSERT IGNORE INTO MODBUS (_id, _address) VALUES (2, '3|4|0|0|0')");
        qryList.append("INSERT IGNORE INTO MODBUS (_id, _address) VALUES (3, '0')");
        qryList.append("INSERT IGNORE INTO MODBUS (_id, _address) VALUES (4, '0')");

        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('VER','')");               //  version
        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('VIEW TYPE','0')");        //  0 : analog, 1 : value
        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('DEBUGGING PORT','0')");   //  0 : none, 1 : eth0, 2 : eth1
        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('POWER METER','0')");      //  0 : disable, 1 : enable
        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('VPN POPUP','0')");        //  0 : non checked, 1 : checked
        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('EXHIBITION','0')");       //  0 : normal mode, 1 : exhibition mode
        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('PROTOCOL','0')");         //  0 : modbus, 1 : receive signal
        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('CONFIG',' ')");            //  config file name

        //  V0 : MODBUS - 115200
        //  V1 : MODBUS - 9600
        //  V2 : SIGNAL - 9600, default value 1.1
        //  V3 : SIGNAL - 9600, default value 0.0
    #if FEATURE_FACTORY
        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('BAUDRATE','0')");         //  0 : 9600, 1 : 115200
        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('SLAVE TYPE','V1')");
    #else
        qryList.append("INSERT IGNORE INTO ETC (_key,_value) VALUES ('SLAVE TYPE','')");
    #endif


        executeQuery(qryList);
    }
}

void DBMngr::insertDefaultAnalogInput()
{
    QString qry = "SELECT * FROM ANALOG_IN";
    MYSQL_RES* res = executeSelectQuery(qry);
    if (res != nullptr)
    {
        int len = res->row_count;
        mysql_free_result(res);

        QStringList qryList;
        switch (len)
        {
        case 0:
            for(int i=0;i<E_SLAVE_LIMIT;i++)
            {
                if(i == 0)
                {
                    for(int j=0;j<dwtype::AI_CH_MAX;j++)
                    {
                        qry = QString("INSERT IGNORE INTO ANALOG_IN (_addr, _inputType, _channel, _min, _max, _A, _B, _offset)"
                                            " VALUES (%1, 0, %2, 4.00, 20.00, 0, 1, 0)").arg(i).arg(j);
                        qryList.append(qry);
                    }
                }
                else
                {
                    for(int j=0;j<dwtype::SLAVE_CH_MAX;j++)
                    {
                        if(j >= dwtype::SLAVE_CH_MAX-2)
                        {
                            qry = QString("INSERT IGNORE INTO ANALOG_IN (_addr, _inputType, _channel, _min, _max, _A, _B, _offset)"
                                            " VALUES (%1, 0, %2, 4.00, 20.00, 0, 1, 0)").arg(i).arg(j);
                        }
                        else
                        {
                            qry = QString("INSERT IGNORE INTO ANALOG_IN (_addr, _inputType, _channel, _min, _max, _A, _B, _offset)"
                                            " VALUES (%1, 1, %2, 0.00, 100.00, 0, 1, 0)").arg(i).arg(j);
                        }
                        qryList.append(qry);
                    }
                }
            }

            break;

        case 8:
        case 40:
            qryList.append("DELETE FROM ANALOG_IN");
            executeQuery(qryList);
            qryList.clear();

            for(int i=0;i<E_SLAVE_LIMIT;i++)
            {
                if(i == 0)
                {
                    for(int j=0;j<dwtype::AI_CH_MAX;j++)
                    {
                        qry = QString("INSERT IGNORE INTO ANALOG_IN (_addr, _inputType, _channel, _min, _max, _A, _B, _offset)"
                                            " VALUES (%1, 0, %2, 4.00, 20.00, 0, 1, 0)").arg(i).arg(j);
                        qryList.append(qry);
                    }
                }
                else
                {
                    for(int j=0;j<dwtype::SLAVE_CH_MAX;j++)
                    {
                        if(j >= dwtype::SLAVE_CH_MAX-2)
                        {
                            qry = QString("INSERT IGNORE INTO ANALOG_IN (_addr, _inputType, _channel, _min, _max, _A, _B, _offset)"
                                            " VALUES (%1, 0, %2, 4.00, 20.00, 0, 1, 0)").arg(i).arg(j);
                        }
                        else
                        {
                            qry = QString("INSERT IGNORE INTO ANALOG_IN (_addr, _inputType, _channel, _min, _max, _A, _B, _offset)"
                                            " VALUES (%1, 1, %2, 0.00, 100.00, 0, 1, 0)").arg(i).arg(j);
                        }
                        qryList.append(qry);
                    }
                }
            }
            break;
        }

        if(qryList.length() > 0)
            executeQuery(qryList);
    }
}

void DBMngr::updateSettingData()
{
    QStringList qryList;
    qryList.append("UPDATE MODBUS SET _address = '1|2' WHERE _id=1;");
    qryList.append("UPDATE MODBUS SET _address = '3|4' WHERE _id=2;");
    executeQuery(qryList);
}

void DBMngr::checkVersion()
{
    QString qry = "SELECT _value FROM ETC WHERE _key='VER';";
    MYSQL_RES* res = executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        QString ver = "";

        bool isChanged = true;
        if( (row=mysql_fetch_row(res)) != nullptr)
        {
            ver = row[0];
            if(ver == SW_VER)
                isChanged = false;
        }

        if(isChanged)
        {
            QStringList qryList;
            qryList.append(QString("UPDATE ETC SET _value='%1' WHERE _key='VER'").arg(SW_VER));

            QStringList vers = ver.split(".");
            if(vers.length() > 1)
            {
                qDebug() << Q_FUNC_INFO << __LINE__ << vers[0] << vers[1];
                if(vers[1].toInt() < 26)    //  05.26 버젼 부터 DB 바꿈. QSqllib -> Mysqllib
                {
                    qryList.append("DELETE FROM RAW");
                    qryList.append("DELETE FROM TDDH");
                    qryList.append("DELETE FROM TOFH");
                    qryList.append("DELETE FROM HISTORY");
                }
                else if(vers[1].toInt() <= 28)   //  Slave Board 채널 바뀜.  0~100mA AC 8ch, 4~20 mA DC 2ch
                {
                    qryList.append("DELETE FROM ANALOG_IN");
                }
                else if(vers[1].toInt() <= 31)
                {
    #if !FEATURE_FACTORY
                    qryList.append("UPDATE ETC SET _value='1' WHERE _key='VPN POPUP'");     //  0 : non checked, 1 : checked
    //                qryList.append("UPDATE ETC SET _value='0' WHERE _key='PROTOCOL'");      //  0 : modbus, 1 : receive signal
    #endif
                }
    //            else if(vers[1].toInt() == 32)
    //            {
    //                qryList.append("UPDATE ETC SET _value='1' WHERE _key='VPN POPUP'");     //  0 : non checked, 1 : checked
    //            }
            }
            executeQuery(qryList);
        }

        mysql_free_result(res);
    }
}

#if FEATURE_FACTORY
void DBMngr::checkFactoryMode()
{
    QStringList qryList;
    qryList.append("INSERT IGNORE INTO FACTORY (_key,_value) VALUES ('MAIN AI','0')");
    qryList.append("INSERT IGNORE INTO FACTORY (_key,_value) VALUES ('SLAVE1','0')");
    qryList.append("INSERT IGNORE INTO FACTORY (_key,_value) VALUES ('SLAVE2','0')");
    qryList.append("INSERT IGNORE INTO FACTORY (_key,_value) VALUES ('SLAVE3','0')");
    qryList.append("INSERT IGNORE INTO FACTORY (_key,_value) VALUES ('SLAVE4','0')");

    executeQuery(qryList);
}
#endif

// public
MYSQL_RES* DBMngr::executeSelectQuery(QString q, bool isConfiguring)
{
    bool isBlock = false;

    if (!isConfiguring)
    {
        m_mtx.lock();
        isBlock = ConfigMngr::getInstance()->getDbBlock();
        m_mtx.unlock();
    }

    MYSQL_RES* res = nullptr;
    if(!isBlock)
    {
        char qry[1024];
        memset(qry, 0x00, sizeof(qry));
        strcpy(qry, q.toLatin1());
        res = _select(qry);
    }

    return res;
}

void DBMngr::executeQueryNonblock(QStringList qryList)
{
    for(int i=0;i<qryList.length();i++)
    {
        char *qry = static_cast<char*>(calloc(qryList.at(i).length() *2+1, sizeof(char)));
        strcpy(qry, qryList.at(i).toUtf8());
        _exec(qry);
        free(qry);
    }
}

void DBMngr::executeQuery(QStringList qryList)
{
    m_mtx.lock();
    bool isBlock = ConfigMngr::getInstance()->getDbBlock();
    m_mtx.unlock();

    if(!isBlock)
    {
        for(int i=0;i<qryList.length();i++)
        {
            char *qry = static_cast<char*>(calloc(qryList.at(i).length() *2+1, sizeof(char)));
            strcpy(qry, qryList.at(i).toUtf8());
            _exec(qry);
            free(qry);
        }
    }
}

void DBMngr::hexString(char* dest, char* src, int len)
{
    mysql_hex_string(dest, src, static_cast<unsigned long>(len));
}

QStringList DBMngr::getTableList(QString cmpStr)
{
    QStringList ret;
    MYSQL_RES* res;
    char qry[] = "SHOW TABLES;";
    res = _select(qry);
    MYSQL_ROW row;

    while((row=mysql_fetch_row(res)) != nullptr)
    {
        QString tblName = row[0];
        if(tblName.contains(cmpStr))
            ret.append(tblName);
    }
    return ret;
}
