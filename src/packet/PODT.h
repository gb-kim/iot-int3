#ifndef PODT_H
#define PODT_H

#include <string>
#include <list>
#include <QStringList>
#include <QString>
#include <QByteArray>
#include <QMap>

#include "PacketParser.h"
#include "PacketType.h"

#include "ConfigMngr.h"

class PODT
{
public:
    PODT(PacketParser recvData);
};

#endif // PODT_H
