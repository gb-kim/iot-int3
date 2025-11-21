#ifndef TVER_H
#define TVER_H

#include <QDateTime>
#include <QMap>
#include <QByteArray>
#include "IOT_feature.h"
#include "PacketParser.h"
#include "PacketType.h"

#include "CRC16.h"

#include "SEED128_CBC.h"

class TVER
{
    enum
    {
        E_SEED_128_INPUT_LEN = 16,
        E_SEED_128_OUTPUT_LEN = 16,
    };

public:
    TVER(QString stackCode = "");
    QMap<int, QByteArray> getSendMapData();

private:
    QByteArray createTVERData(st_system_info sysInfo, QString stackCode, QList<st_net_info> networks);
    QByteArray getHeaderData(QString company, QString stack);
    QByteArray getBodyData(st_system_info sysInfo, QList<st_net_info> networks);

    QByteArray seed128Encrypt(QByteArray val, int len);

private:
    QMap<int, QByteArray> m_qMap;
};

#endif // TVER_H
