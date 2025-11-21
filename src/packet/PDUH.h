#ifndef PDUH_H
#define PDUH_H

#include <string>
#include <list>
#include <QStringList>
#include <QString>
#include <QByteArray>
#include <QMap>

#include "TDAH.h"

#include "DBMngr.h"

#include "PacketParser.h"
#include "PacketType.h"

using namespace std;

class PDUH
{
public:
    PDUH(PacketParser recvData);
    ~PDUH();

    QMap<int, QByteArray> getSendMapData();
    void resultUpdate(int id);
    QString getCmdType();

private:
    QString convertTDUH(int id, QByteArray data);
    void checkMissedData(QDateTime begin, QDateTime end);
    void collectSendData();
    void createSendData();
    void querySendData(QString option, QString endDate);

private:
    TDAH* mTDAH;
    QString m_sBeginDate;
    QString m_sEndDate;
    QString m_sType;

    DBMngr *m_dbMngr;
    QMap<int, QByteArray> m_qMap;
};

#endif // PDUH_H
