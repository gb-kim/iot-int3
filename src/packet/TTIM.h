#ifndef TTIM_H
#define TTIM_H

#include <QDateTime>

#include "PacketParser.h"
#include "PacketType.h"

#include "ConfigMngr.h"

class TTIM
{
public:
    TTIM();
   QMap<int, QByteArray> getSendMapData();

private:
    QMap<int, QByteArray> m_qMap;
};

#endif // TTIM_H
