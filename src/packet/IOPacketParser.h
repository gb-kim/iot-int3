#ifndef IOPACKETPARSER_H
#define IOPACKETPARSER_H

#include <stdint.h>
#include "IOPacketBase.h"

class IOPacketParser
{
public:
    IOPacketParser() {}
    ~IOPacketParser() {}

    static IOPacketBase* FromPacket(char* pData, int32_t nData);
};

#endif // IOPACKETPARSER_H
