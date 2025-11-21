#ifndef PDAT_H
#define PDAT_H

#include <string>
#include <list>
#include <QStringList>
#include <QString>
#include <QByteArray>
#include <QMap>

#include "PacketParser.h"
#include "PacketType.h"

#include "ConfigMngr.h"

class PDAT
{
public:
    PDAT(PacketParser recvData);
};

#endif // PDAT_H
