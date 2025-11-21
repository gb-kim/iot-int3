#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "MCmdRes.h"
#include "StrUtil.h"

MCmdRes::MCmdRes() :
        IOPacketBase(0, 0),
        m_nStatus(STATUS_IDLE),
        m_nErrorCode(dwtype::ERR_NONE)
{
}

MCmdRes::MCmdRes(uint8_t slaveID, uint8_t cmdType) :
        IOPacketBase(slaveID, cmdType),
        m_nStatus(STATUS_IDLE),
        m_nErrorCode(dwtype::ERR_NONE)
{
}

MCmdRes::~MCmdRes()
{
}

int32_t MCmdRes::FromPacket(char *pData, int32_t nData)
{
    int32_t  idx = 5;
    int32_t  nRet = 0;
    char     pTmp[10];

    if (nData < 13) return -1;

    nRet = IOPacketBase::FromPacket(pData, nData);
    if (nRet != 0) return nRet;

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2);
    m_nStatus = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    idx += 2;
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2);
    m_nErrorCode = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    idx += 2;
    if (pData[idx] != dwtype::CODE_ETX) return -4;

    idx++;
    dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);
    if ( (m_chk1 != pData[idx]) || (m_chk2 != pData[idx + 1]) ) return -5;

    idx += 2;
    if (pData[idx] != dwtype::CODE_CR) return -6;

    return 0;
}

bool MCmdRes::ToPacket(char *pData, int32_t &nData)
{
    int32_t  idx = 5;
    bool     bRet = false;

    if (nData < 13 + 1) return false;

    bRet = IOPacketBase::ToPacket(pData, nData);
    if (bRet == false) return false;

    sprintf(&pData[idx], "%02X", m_nStatus   ); idx += 2;
    sprintf(&pData[idx], "%02X", m_nErrorCode); idx += 2;

    pData[idx] = dwtype::CODE_ETX; idx++;
    dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);

    pData[idx] = m_chk1 ; idx++;
    pData[idx] = m_chk2 ; idx++;
    pData[idx] = dwtype::CODE_CR; idx++;
    pData[idx] = 0; // to make null terminated string

    nData = idx;
    return true;
}
