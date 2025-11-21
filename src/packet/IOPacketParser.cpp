#include <string.h>
#include <stdlib.h>
#include "IOPacketParser.h"
#include "PacketType.h"
#include "MCmdRes.h"
#include "IOCmdRes.h"

IOPacketBase* IOPacketParser::FromPacket(char* pData, int32_t nData)
{
    IOPacketBase*  pPacket = nullptr;
    char         pBuf[3] = {0};
    uint8_t      slaveID;
    uint8_t      cmdType;

    memcpy(pBuf, &pData[1], 2); pBuf[2] = 0;
    slaveID = static_cast<uint8_t>(strtoul(pBuf, nullptr, 16));

    memcpy(pBuf, &pData[3], 2); pBuf[2] = 0;
    cmdType = static_cast<uint8_t>(strtoul(pBuf, nullptr, 16));

    switch (slaveID)
    {
    case dwtype::SLAVE_ID_INTEGRATED_IOB:
        if (cmdType == dwtype::IO_CMD_RES) pPacket = new IOCmdRes();
        break;

    case dwtype::SLAVE_ID_FILTER_WHEEL_MOTOR:
    case dwtype::SLAVE_ID_ACU_WHEEL_MOTOR:
        if      (cmdType == dwtype::M_CMD_MOVE_RES          ) pPacket = new MCmdRes();
        else if (cmdType == dwtype::M_CMD_MOVE_TO_SENSOR_RES) pPacket = new MCmdRes();
        else if (cmdType == dwtype::M_CMD_MOVE_TO_STEP_RES  ) pPacket = new MCmdRes();
        else if (cmdType == dwtype::M_CMD_STATUS_RES        ) pPacket = new MCmdRes();
        else if (cmdType == dwtype::M_CMD_STOP_RES          ) pPacket = new MCmdRes();
        break;
    }

    if ( (pPacket != nullptr) && (pPacket->FromPacket(pData, nData) != 0) )
    {
        delete pPacket;
        return nullptr;
    }

    return pPacket;
}
