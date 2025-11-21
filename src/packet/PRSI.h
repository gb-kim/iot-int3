#ifndef PRSI_H
#define PRSI_H

#include <QString>

#include "PacketParser.h"
#include "PacketType.h"

#include "IOT_feature.h"

#include "SEED128_CBC.h"

class PRSI
{
    enum
    {
        E_SEED_128_INPUT_LEN = 16,
        E_SEED_128_OUTPUT_LEN = 16,
    };
public:
    PRSI(PacketParser recvData);
};

#endif // PRSI_H
