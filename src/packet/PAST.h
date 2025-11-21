#ifndef PAST_H
#define PAST_H

#include <QStringList>
#include <QString>
#include <list>

#include "PacketParser.h"
#include "PacketType.h"

#include "IOT_feature.h"

class PAST
{
public:
    PAST(PacketParser recvData);
    bool isSucc();

private:
    bool m_bIsSucc;

};

#endif // PAST_H
