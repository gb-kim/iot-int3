#include "IOPacketBase.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "StrUtil.h"

IOPacketBase::IOPacketBase() :
        m_nSlaveID(0), m_nCmdType(0), m_chk1(0), m_chk2(0)
{
}

IOPacketBase::IOPacketBase(uint8_t slaveID, uint8_t cmdType) :
        m_nSlaveID(slaveID), m_nCmdType(cmdType), m_chk1(0), m_chk2(0)
{
}

IOPacketBase::~IOPacketBase()
{
}

int32_t IOPacketBase::FromPacket(char *pData, int32_t nData)
{
    int32_t  idx = 0;
    char     pTmp[10];

    if (nData < 9) return -1;

    if (pData[idx] != dwtype::CODE_STX) return -2;

    idx++;
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2);
    m_nSlaveID = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    idx += 2;
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2);
    m_nCmdType = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    // parse only for packet base type
    if ( (m_nCmdType == dwtype::M_CMD_STOP_REQ)   ||
         (m_nCmdType == dwtype::M_CMD_STATUS_REQ)
       )
    {
        idx += 2;
        if (pData[idx] != dwtype::CODE_ETX) return -3;

        idx++;
        dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);
        if ( (m_chk1 != pData[idx]) || (m_chk2 != pData[idx + 1]) ) return -4;

        idx += 2;
        if (pData[idx] != dwtype::CODE_CR) return -5;
    }

    return 0;
}

bool IOPacketBase::ToPacket(char *pData, int32_t &nData)
{
    int32_t  idx = 0;

    if (nData < 9 + 1) return false;

    pData[idx] = dwtype::CODE_STX; idx++;
    sprintf(&pData[idx], "%02X", m_nSlaveID); idx += 2;
    sprintf(&pData[idx], "%02X", m_nCmdType); idx += 2;

    pData[idx] = dwtype::CODE_ETX; idx++;
    dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);

    pData[idx] = m_chk1 ; idx++;
    pData[idx] = m_chk2 ; idx++;
    pData[idx] = dwtype::CODE_CR; idx++;
    pData[idx] = 0; // to make null terminated string

    nData = idx;
    return true;
}
