#ifndef TNOH_H
#define TNOH_H

#include <string>
#include <list>
#include <QStringList>
#include <QString>
#include <QByteArray>
#include <QMap>

#include "DBMngr.h"
#include "PacketParser.h"
#include "PacketType.h"

#include "ConfigMngr.h"

#include "GlobalVariable.h"

class TNOH
{
public:
    TNOH(QString stackCode = "");
    ~TNOH();

    void generateTransData();
    QMap<int, QByteArray> getSendMapData();
    int getSize();
    void resultUpdate(int id);

private:
    void insertTransData();

private:
    DBMngr *m_dbMngr;

    QMap<int, QByteArray> m_qMap;
    QString m_sStackCode;
};

#endif // TNOH_H
