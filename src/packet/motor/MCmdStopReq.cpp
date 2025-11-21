#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "MCmdStopReq.h"
#include "StrUtil.h"

MCmdStopReq::MCmdStopReq() :
        IOPacketBase(0, dwtype::M_CMD_STOP_REQ)
{
}

MCmdStopReq::MCmdStopReq(uint8_t slaveID) :
        IOPacketBase(slaveID, dwtype::M_CMD_STOP_REQ)
{
}

MCmdStopReq::~MCmdStopReq()
{
}

int32_t MCmdStopReq::FromPacket(char *pData, int32_t nData)
{
    return IOPacketBase::FromPacket(pData, nData);
}

bool MCmdStopReq::ToPacket(char *pData, int32_t &nData)
{
    return IOPacketBase::ToPacket(pData, nData);
}
