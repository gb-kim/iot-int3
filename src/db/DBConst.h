#ifndef DBCONST_H
#define DBCONST_H

#define DB_NAME "IOT"

#define DATA_TDAT "TDAT"
#define DATA_TODT "TODT"
#define DATA_DISP_TDAT "DISP_TDAT"

#define DATA_TDAH "TDAH"
#define DATA_TODH "TODH"
#define DATA_DISP_TDAH "DISP_TDAH"

#define CREATE_TBL_SYSTEM   "CREATE TABLE IF NOT EXISTS SYSTEM( "               \
                            "_id INTEGER NOT NULL PRIMARY KEY"                  \
                            ",_company TEXT"                                    \
                            ",_pw TEXT"                                         \
                            ",_fwVer VARCHAR(20)"                               \
                            ",_verDate TEXT"                                    \
                            ",_hashCode BLOB"                                   \
                            ",_verUpdated INTEGER"                              \
                            ",_manCode TEXT"                                    \
                            ",_gwModel VARCHAR(20)"                             \
                            ",_ntpIp TEXT"                                      \
                            ",_ntpPort TEXT"                                    \
                            ",_ntpTime TEXT"                                    \
                            ",_ntpUpdatedTime INTEGER DEFAULT 0"                \
                            ",_tupgIp TEXT"                                     \
                            ",_tupgPort TEXT"                                   \
                            ",_tupgOldIp TEXT"                                  \
                            ",_tupgOldPort TEXT"                                \
                            ",_PRBT INTEGER DEFAULT 0"                          \
                            ")"

#define CREATE_TBL_STACK    "CREATE TABLE IF NOT EXISTS STACK("                 \
                            "_id INTEGER NOT NULL PRIMARY KEY"                  \
                            ",_stack TEXT"                                      \
                            ",_tfdtTime VARCHAR(4) DEFAULT '9999'"              \
                            ",_sendType INTEGER DEFAULT 1"                      \
                            ",_disWaitTime INTEGER DEFAULT 30"                  \
                            ",_preWaitTime INTEGER DEFAULT 30"                  \
                            ")"

#define CREATE_TBL_ITEMS    "CREATE TABLE IF NOT EXISTS ITEMS("                 \
                            "_stack VARCHAR(3) DEFAULT '' "                     \
                            ",_facType INTEGER"                                 \
                            ",_facCode TEXT"                                    \
                            ",_facNumber TEXT"                                  \
                            ",_itemCode BINARY NOT NULL"                        \
                            ",_itemDesc TEXT"                                   \
                            ",_rep INTEGER"                                     \
                            ",_repFacCode TEXT"                                 \
                            ",_min REAL"                                        \
                            ",_max REAL"                                        \
                            ",_stdMin REAL DEFAULT 3.9"                         \
                            ",_outMin REAL DEFAULT 0"                           \
                            ",_outMax REAL DEFAULT 100"                         \
                            ",_outUse INTEGER DEFAULT 1"                        \
                            ",_commType INTEGER"                                \
                            ",_modbusAddr VARCHAR(4) DEFAULT 0"                 \
                            ",_channel VARCHAR(5)"                              \
                            ",_maintenance INTEGER"                             \
                            ",_use INTEGER"                                     \
                            ",_send INTEGER"                                    \
                            ",_modbusSendAddr INTEGER DEFAULT -1"               \
                            ",_drvMode INTEGER DEFAULT 0"                    \
                            ")"

#define CREATE_TBL_NETWORK  "CREATE TABLE IF NOT EXISTS NETWORKS("              \
                            "_dest INTEGER"                                     \
                            ",_desc TEXT"                                       \
                            ",_ip TEXT"                                         \
                            ",_port TEXT"                                       \
                            ",_sub_mask TEXT"                                   \
                            ",_gateway TEXT"                                    \
                            ",_use INTEGER"                                     \
                            ")"

#define CREATE_TBL_ANALOG_IN "CREATE TABLE IF NOT EXISTS ANALOG_IN ("           \
                             "_id INTEGER NOT NULL PRIMARY KEY AUTO_INCREMENT"  \
                             ",_addr INTEGER"                                   \
                             ",_inputType INTEGER DEFAULT 0"                    \
                             ",_channel INTEGER"                                \
                             ",_min REAL"                                       \
                             ",_max REAL"                                       \
                             ",_A REAL DEFAULT 0"                               \
                             ",_B REAL DEFAULT 1"                               \
                             ",_offset REAL DEFAULT 0"                          \
                             ")"

#define CREATE_TBL_UI_SEC(DATETIME)  QString(TBL_UI_SEC).arg(DATETIME)
#define TBL_UI_SEC          "CREATE TABLE IF NOT EXISTS UI_5SEC_%1 ("           \
                            "_datetime VARCHAR(14)"                             \
                            ",_stack VARCHAR(3)"                                \
                            ",_facCode TEXT"                                    \
                            ",_itemCode BINARY NOT NULL"                        \
                            ",_analogValue REAL"                                \
                            ",_value REAL"                                      \
                            ",_dataStatus INTEGER"                              \
                            ",_operStatus INTEGER"                              \
                            ",_prevenStatus INTEGER"                            \
                            ")"

#define CREATE_TBL_TMP_UI_SEC "CREATE TABLE IF NOT EXISTS TMP_UI_5SEC ("        \
                            "_stack VARCHAR(3)"                                 \
                            ",_facCode TEXT"                                    \
                            ",_itemCode BINARY NOT NULL"                        \
                            ",_analogValue REAL"                                \
                            ",_value REAL"                                      \
                            ",_dataStatus INTEGER"                              \
                            ",_operStatus INTEGER"                              \
                            ",_prevenStatus INTEGER"                            \
                            ")"

#define CREATE_TBL_UI_5MIN  "CREATE TABLE IF NOT EXISTS UI_5MIN ("              \
                            "_datetime VARCHAR(12)"                             \
                            ",_stack VARCHAR(3)"                                \
                            ",_facCode TEXT"                                    \
                            ",_itemCode BINARY NOT NULL"                        \
                            ",_analogValue REAL"                                \
                            ",_value REAL"                                      \
                            ",_dataStatus INTEGER"                              \
                            ",_operStatus INTEGER"                              \
                            ",_prevenStatus INTEGER"                            \
                            ")"

#define CREATE_TBL_UI_30MIN "CREATE TABLE IF NOT EXISTS UI_30MIN ("             \
                            "_datetime VARCHAR(12)"                             \
                            ",_stack VARCHAR(3)"                                \
                            ",_facCode TEXT"                                    \
                            ",_itemCode BINARY NOT NULL"                        \
                            ",_value REAL"                                      \
                            ",_dataStatus INTEGER"                              \
                            ",_operStatus INTEGER"                              \
                            ",_prevenStatus INTEGER"                            \
                            ")"

#define CREATE_TBL_RAW      "CREATE TABLE IF NOT EXISTS RAW ("                  \
                            "_id BIGINT NOT NULL AUTO_INCREMENT UNIQUE KEY"     \
                            ",_createtime VARCHAR(17) "                         \
                            ",_datetime VARCHAR(12) "                           \
                            ",_stack VARCHAR(3) "                               \
                            ",_cmd VARCHAR(4) "                                 \
                            ",_type VARCHAR(3) "                                \
                            ",_result INTEGER DEFAULT 0"                        \
                            ",_rawData BLOB"                                    \
                            ")"

#define CREATE_TBL_RAW_DISP "CREATE TABLE IF NOT EXISTS RAW_DISP ("             \
                            "_id BIGINT NOT NULL AUTO_INCREMENT UNIQUE KEY"     \
                            ",_createtime VARCHAR(17) "                         \
                            ",_datetime VARCHAR(12) "                           \
                            ",_stack VARCHAR(3)"                                \
                            ",_cmd VARCHAR(4) "                                 \
                            ",_type VARCHAR(3) "                                \
                            ",_result INTEGER DEFAULT 0"                        \
                            ",_rawData BLOB"                                    \
                            ")"

#define CREATE_TBL_HISTORY  "CREATE TABLE IF NOT EXISTS HISTORY ("              \
                            "_id BIGINT NOT NULL PRIMARY KEY AUTO_INCREMENT"    \
                            ",_datetime VARCHAR(14)"                            \
                            ",_rawData BLOB"                                    \
                            ")"

#define CREATE_TBL_IOT_CODE "CREATE TABLE IF NOT EXISTS IOT_CODE ("             \
                            "_type INTEGER"                                     \
                            ",_key VARBINARY(3) PRIMARY KEY"                    \
                            ",_value TEXT"                                      \
                            ")"

#define CREATE_TBL_TDDH     "CREATE TABLE IF NOT EXISTS TDDH ("                 \
                            "_id BIGINT NOT NULL PRIMARY KEY AUTO_INCREMENT"    \
                            ",_createtime VARCHAR(17) "                         \
                            ",_datetime VARCHAR(12)"                            \
                            ",_stack VARCHAR(3)"                                \
                            ",_type VARCHAR(3)"                                 \
                            ",_result INTEGER DEFAULT 0"                        \
                            ",_rawData BLOB"                                    \
                            ")"

#define CREATE_TBL_TOFH     "CREATE TABLE IF NOT EXISTS TOFH ("                 \
                            "_id BIGINT NOT NULL PRIMARY KEY AUTO_INCREMENT"    \
                            ",_createtime VARCHAR(17) "                         \
                            ",_datetime VARCHAR(12)"                            \
                            ",_stack VARCHAR(3)"                                \
                            ",_type VARCHAR(3)"                                 \
                            ",_result INTEGER DEFAULT 0"                        \
                            ",_rawData BLOB"                                    \
                            ")"

#define CREATE_TBL_DUMH_TOFH "CREATE TABLE IF NOT EXISTS DUMH_TOFH ("           \
                            "_id BIGINT NOT NULL PRIMARY KEY AUTO_INCREMENT"    \
                            ",_createtime VARCHAR(17) "                         \
                            ",_datetime VARCHAR(12)"                            \
                            ",_stack VARCHAR(3)"                                \
                            ",_type VARCHAR(3)"                                 \
                            ",_result INTEGER DEFAULT 0"                        \
                            ",_rawData BLOB"                                    \
                            ")"

#define CREATE_TBL_DUMH     "CREATE TABLE IF NOT EXISTS DUMH ("                 \
                            "_id BIGINT NOT NULL PRIMARY KEY AUTO_INCREMENT"    \
                            ",_datetime VARCHAR(12)"                            \
                            ",_result INTEGER DEFAULT 0"                        \
                            ",_rawData BLOB"                                    \
                            ")"

#define CREATE_TBL_DUMH_TNOH "CREATE TABLE IF NOT EXISTS DUMH_TNOH ("           \
                            "_id BIGINT NOT NULL PRIMARY KEY AUTO_INCREMENT"    \
                            ",_datetime VARCHAR(12)"                            \
                            ",_result INTEGER DEFAULT 0"                        \
                            ",_rawData BLOB"                                    \
                            ")"

#define CREATE_TBL_MODBUS   "CREATE TABLE IF NOT EXISTS MODBUS ("               \
                            "_id BIGINT NOT NULL AUTO_INCREMENT UNIQUE KEY"     \
                            ",_address VARCHAR(30) DEFAULT 0"                   \
                            ")"

#define CREATE_TBL_ETC      "CREATE TABLE IF NOT EXISTS ETC ("                  \
                            "_key VARCHAR(20) PRIMARY KEY"                      \
                            ",_value TEXT"                                      \
                            ")"

#define CREATE_TBL_FACTORY  "CREATE TABLE IF NOT EXISTS FACTORY ("              \
                            "_key VARCHAR(20) PRIMARY KEY"                      \
                            ",_value TEXT"                                      \
                            ")"

#define CREATE_TBL_SYSTEM_LOG "CREATE TABLE IF NOT EXISTS SYSTEM_LOG ("         \
                            "_id BIGINT NOT NULL PRIMARY KEY AUTO_INCREMENT"    \
                            ",_datetime VARCHAR(14)"                            \
                            ",_eventId INTEGER"                                 \
                            ")"
#endif // DBCONST_H
