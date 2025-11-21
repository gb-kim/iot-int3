#ifndef PSEP_H
#define PSEP_H

#include "PacketParser.h"
#include "PacketType.h"
#include "SEED128_CBC.h"

class PSEP
{
    enum {
        E_PASSWORD_LEN = 10,
        E_PASSWORD_DECRYPT_LEN = 16
    };
public:
    PSEP(PacketParser recvData);
};

#endif // PSEP_H
