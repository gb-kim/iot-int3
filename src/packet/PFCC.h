#ifndef PFCC_H
#define PFCC_H

#include <QStringList>
#include <QString>

#include "PacketParser.h"
#include "PacketType.h"

class PFCC
{
public:
    PFCC(PacketParser recvData);

    bool isSucc();

private:
    bool m_bIsSucc;
};

#endif // PFCC_H
