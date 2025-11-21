#ifndef TUPG_H
#define TUPG_H

#include <QDateTime>
#include <QMap>
#include <QByteArray>

#include "PacketParser.h"
#include "PacketType.h"

#include "IOT_feature.h"
#include "SEED128_CBC.h"

class TUPG
{
    enum
    {
        E_SEED_128_INPUT_LEN = 16,
        E_SEED_128_OUTPUT_LEN = 16,
    };

public:
    TUPG();

    QMap<int, QByteArray> getSendMapData();
    void resultUpdate();
    void rollbackProgram();

private:
    QByteArray getHeaderData(st_system_info sysInfo, st_stack_info stackInfo);
    QByteArray getBodyData(st_system_info sysInfo, QList<st_net_info> networks);
    QByteArray getPassword(QByteArray pw);

    QByteArray seed128Encrypt(QByteArray val, int len);

private:
    QMap<int, QByteArray> m_qMap;
};

#endif // TUPG_H
