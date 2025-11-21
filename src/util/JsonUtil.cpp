#include "JsonUtil.h"

bool dutil::getJsonObject(QJsonObject &obj)
{
    QFile file;
    file.setFileName(JSON_CFG_FILE_PATH);

    if(!file.open(QIODevice::ReadOnly)){
        qDebug() << "Json filef couldn't be opened/found";
        return false;
    }

    QByteArray byteArray;
    byteArray = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument jsonDoc;
    jsonDoc = QJsonDocument::fromJson(byteArray, &parseError);
    if(parseError.error != QJsonParseError::NoError){
        qWarning() << "Parse error at " << parseError.offset << ":" << parseError.errorString();
        return false;
    }

    obj = jsonDoc.object();

    return true;
}

void dutil::setJsonObject(QJsonObject &obj)
{
    QFile file;
    file.setFileName(JSON_CFG_FILE_PATH);

    if(!file.open(QIODevice::WriteOnly)){
        qDebug() << "Json filef couldn't be opened/found";
        return;
    }

    QJsonDocument doc(obj);
    QString strJson(doc.toJson(QJsonDocument::Indented));

    QTextStream out(&file);
    out << strJson;
    file.close();
}
