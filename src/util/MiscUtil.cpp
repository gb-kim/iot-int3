#include "MiscUtil.h"
#include "dw_features.h"
#include "LogUtil.h"
#include "PacketType.h"

#include <unistd.h>
#include <QSerialPortInfo>
#include <QString>


QStringList dutil::GetAvailableSerialPorts()
{
    QStringList  portList;
    QString      str;

    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : infos)
    {
        str = info.portName();
        portList.push_back(str);
    }
    return portList;
}
