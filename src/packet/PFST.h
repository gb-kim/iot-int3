#ifndef PFST_H
#define PFST_H

#include <string>
#include <list>
#include <QStringList>
#include <QString>
#include <QByteArray>
#include <QMap>

#include "PacketParser.h"
#include "PacketType.h"

#include "ConfigMngr.h"

class PFST
{
public:
    PFST(PacketParser recvData);

    bool isSucc();

private:
    bool m_bIsSucc;
};

#endif // PFST_H
