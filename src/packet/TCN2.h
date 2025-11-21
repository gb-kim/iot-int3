#ifndef TCN2_H
#define TCN2_H

#include <QDateTime>
#include <QMap>
#include <QByteArray>

#include "PacketParser.h"
#include "PacketType.h"
#include "ItemSettingModel.h"

#include "SEED128_CBC.h"

#include "ConfigMngr.h"

class TCN2
{
    enum
    {
        E_SEED_128_INPUT_LEN = 16,
        E_SEED_128_OUTPUT_LEN = 16,
    };

public:
    TCN2(QString stackCode);
    QMap<int, QByteArray> getSendMapData();

private:
    QByteArray createTCN2Data(st_system_info sysInfo, st_stack_info stackInfo, QList<st_net_info> networks);

    QByteArray getHeaderData(QString company, QString stack);
    QByteArray getBodyData(st_system_info sysInfo, st_stack_info stackInfo, QList<st_net_info> networks);
    QByteArray getItemData(QString stackCode);
    QByteArray getPassword(QByteArray pw);

    QByteArray seed128Encrypt(QByteArray val, int len);

private:
    QMap<int, QByteArray> m_qMap;
};

#endif // TCN2_H
