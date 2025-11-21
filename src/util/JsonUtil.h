#ifndef JSONMNGR_H
#define JSONMNGR_H

#include <QByteArray>
#include <QFile>
#include <QDebug>

#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>

#define JSON_CFG_FILE_PATH     "/app/bin/SystemConfig.bat"
#define JSON_STACK_CFG_FILE_PATH     "/app/bin/StackConfig.bat"
#define JSON_ITEM_CFG_FILE_PATH     "/app/bin/ItemConfig.bat"
#define JSON_AI_CFG_FILE_PATH     "/app/bin/AiConfig.bat"
#define JSON_TEMP_ETC_CFG_FILE_PATH     "/app/bin/TempEtcConfig.bat"

#define JSON_CFG_BACKUP_FILE_PATH     "/app/bin/SystemConfig.bat.bak"
#define JSON_STACK_CFG_BACKUP_FILE_PATH     "/app/bin/StackConfig.bat.bak"
#define JSON_ITEM_CFG_BACKUP_FILE_PATH     "/app/bin/ItemConfig.bat.bak"
#define JSON_AI_CFG_BACKUP_FILE_PATH     "/app/bin/AiConfig.bat.bak"
#define JSON_TEMP_ETC_CFG_BACKUP_FILE_PATH     "/app/bin/TempEtcConfig.bat.bak"

#define JSON_CFG_DAILY_BACKUP_FILE_PATH     "/app/bin/SystemConfig.bat_daily.bak"
#define JSON_STACK_CFG_DAILY_BACKUP_FILE_PATH     "/app/bin/StackConfig.bat_daily.bak"
#define JSON_ITEM_CFG_DAILY_BACKUP_FILE_PATH     "/app/bin/ItemConfig.bat_daily.bak"
#define JSON_AI_CFG_DAILY_BACKUP_FILE_PATH     "/app/bin/AiConfig.bat_daily.bak"
#define JSON_TEMP_ETC_CFG_DAILY_BACKUP_FILE_PATH     "/app/bin/TempEtcConfig.bat_daily.bak"

using namespace std;

namespace dutil
{
    bool getJsonObject(QJsonObject &obj);
    void setJsonObject(QJsonObject &obj);
}

#endif // JSONMNGR_H

