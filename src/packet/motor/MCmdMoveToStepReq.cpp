#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "MCmdMoveToStepReq.h"
#include "StrUtil.h"

MCmdMoveToStepReq::MCmdMoveToStepReq() :
        IOPacketBase(0, dwtype::M_CMD_MOVE_TO_STEP_REQ),
        m_nDir(0),
        m_nStepCount(0)
{
}

MCmdMoveToStepReq::MCmdMoveToStepReq(uint8_t slaveID, uint8_t dir, uint32_t stepCount) :
        IOPacketBase(slaveID, dwtype::M_CMD_MOVE_TO_STEP_REQ),
        m_nDir(dir),
        m_nStepCount(stepCount)
{
}

MCmdMoveToStepReq::~MCmdMoveToStepReq()
{
}


int32_t MCmdMoveToStepReq::FromPacket(char *pData, int32_t nData)
{
    int32_t  idx = 5;
    int32_t  nRet = 0;
    char     pTmp[10];

    if (nData < 19) return -1;

    nRet = IOPacketBase::FromPacket(pData, nData);
    if (nRet != 0) return nRet;

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2);
    m_nDir = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    idx += 2;
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 8);
    m_nStepCount = static_cast<uint32_t>(strtoul(pTmp, nullptr, 16));

    idx += 8;
    if (pData[idx] != dwtype::CODE_ETX) return -4;

    idx++;
    dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);
    if ( (m_chk1 != pData[idx]) || (m_chk2 != pData[idx + 1]) ) return -5;

    idx += 2;
    if (pData[idx] != dwtype::CODE_CR) return -6;

    return 0;
}

bool MCmdMoveToStepReq::ToPacket(char *pData, int32_t &nData)
{
    int32_t  idx = 5;
    bool     bRet = false;

    if (nData < 19 + 1) return false;

    bRet = IOPacketBase::ToPacket(pData, nData);
    if (bRet == false) return false;

    sprintf(&pData[idx], "%02X", m_nDir      ); idx += 2;
    sprintf(&pData[idx], "%08X", m_nStepCount); idx += 8;

    pData[idx] = dwtype::CODE_ETX; idx++;
    dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);

    pData[idx] = m_chk1 ; idx++;
    pData[idx] = m_chk2 ; idx++;
    pData[idx] = dwtype::CODE_CR; idx++;
    pData[idx] = 0; // to make null terminated string

    nData = idx;
    return true;
}
