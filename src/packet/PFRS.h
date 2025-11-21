#ifndef PFRS_H
#define PFRS_H

#include <QStringList>
#include <QString>
#include <list>
#include <QMultiMap>

#include "PacketParser.h"
#include "PacketType.h"

#include "IOT_feature.h"

class PFRS
{
public:
    PFRS(PacketParser recvData);

    bool isSucc();

private:
    void exportRecvData(list<st_PFRS> pfrs);
    bool checkExistDischargeCode(QList<st_item_info> items, QString stackCode);
    bool checkExistPreventCode(QList<st_item_info> items, QString stackCode);

    void changePFRSCode(QList<st_item_info>& items, QString stackCode);

private:
    bool m_bIsSucc;

    QStringList m_dischargeCode;
    QStringList m_preventionCode;
};

#endif // PFRS_H
