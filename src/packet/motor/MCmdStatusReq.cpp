#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "MCmdStatusReq.h"
#include "StrUtil.h"

MCmdStatusReq::MCmdStatusReq() :
        IOPacketBase(0, dwtype::M_CMD_STATUS_REQ)
{
}

MCmdStatusReq::MCmdStatusReq(uint8_t slaveID) :
        IOPacketBase(slaveID, dwtype::M_CMD_STATUS_REQ)
{
}

MCmdStatusReq::~MCmdStatusReq()
{
}

int32_t MCmdStatusReq::FromPacket(char *pData, int32_t nData)
{
    return IOPacketBase::FromPacket(pData, nData);
}

bool MCmdStatusReq::ToPacket(char *pData, int32_t &nData)
{
    return IOPacketBase::ToPacket(pData, nData);
}
