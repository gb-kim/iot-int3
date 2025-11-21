#ifndef TFCR_H
#define TFCR_H

#include <QStringList>
#include <QString>
#include <list>

#include "PacketParser.h"
#include "PacketType.h"

#include "IOT_feature.h"
#include "ItemSettingModel.h"

class TFCR
{
public:
    TFCR(QString stackCode = "");

    QMap<int, QByteArray> getSendMapData();

private:

private:
    QMap<int, QByteArray> m_qMap;
};

#endif // TFCR_H
