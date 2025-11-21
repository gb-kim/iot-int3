#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "dw_types.h"
#include "IOCmdRes.h"
#include "StrUtil.h"
#include <QDebug>

IOCmdRes::IOCmdRes() :
        IOPacketBase(dwtype::SLAVE_ID_INTEGRATED_IOB, dwtype::IO_CMD_RES),
        m_fRtdTemperature(dwtype::INVALID_TEMPERATURE),
        m_fTcTemperature(dwtype::INVALID_TEMPERATURE),
        m_nUVLampStatus(1),
        m_nDigitalIn(0),
        m_nErrorCode(dwtype::ERR_NONE)
{
    memset(m_fMA, 0x00, sizeof(m_fMA));
}

IOCmdRes::IOCmdRes(double ma[AI_CHANNEL_MAX], double rtd, double tc, uint32_t digitalIn, uint8_t errCode) :
        IOPacketBase(dwtype::SLAVE_ID_INTEGRATED_IOB, dwtype::IO_CMD_RES),
        m_fRtdTemperature(rtd),
        m_fTcTemperature(tc),
        m_nUVLampStatus(1),
        m_nDigitalIn(digitalIn),
        m_nErrorCode(errCode)
{
    memcpy(m_fMA, ma, sizeof(m_fMA));
}

IOCmdRes::~IOCmdRes()
{
}

int32_t IOCmdRes::FromPacket(char *pData, int32_t nData)
{
    int32_t   idx = 5;
    int32_t   nRet = 0;
    char      pTmp[10];
    int32_t   val;

    if (nData < 163) return -1;

    nRet = IOPacketBase::FromPacket(pData, nData);
    if (nRet != 0) return nRet;

    for (int32_t i = 0; i < AI_CHANNEL_MAX; i++)
    {
        memcpy(pTmp, &pData[idx], 8);
        val = static_cast<int32_t>(strtoul(pTmp, nullptr, 16));
        m_fMA[i] = static_cast<double>(val) / 1000.0;
        idx += 8;
    }

    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 8);
    val = static_cast<int32_t>(strtoul(pTmp, nullptr, 16));
    m_fRtdTemperature = static_cast<double>(val) / 1000.0;

    idx += 8;
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 8);
    val = static_cast<int32_t>(strtoul(pTmp, nullptr, 16));
    m_fTcTemperature = static_cast<double>(val) / 1000.0;

    idx += 8;
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2);
    m_nUVLampStatus = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    idx += 2;
    memcpy(pTmp, &pData[idx], 8);
    m_nDigitalIn = static_cast<uint32_t>(strtoul(pTmp, nullptr, 16));

    idx += 8;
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

bool IOCmdRes::ToPacket(char *pData, int32_t &nData)
{
    int32_t   idx = 5;
    int32_t   val;
    bool      bRet = false;

    if (nData < 163 + 1) return false;

    bRet = IOPacketBase::ToPacket(pData, nData);
    if (bRet == false) return false;

    for (int32_t i = 0; i < AI_CHANNEL_MAX; i++)
    {
        val = static_cast<int32_t>(m_fMA[i] * 1000.0);
        sprintf(&pData[idx], "%08X", val);
        idx += 8;
    }

    val = static_cast<int32_t>(m_fRtdTemperature * 1000.0);
    sprintf(&pData[idx], "%08X", val); idx += 8;

    val = static_cast<int32_t>(m_fTcTemperature * 1000.0);
    sprintf(&pData[idx], "%08X", val); idx += 8;

    sprintf(&pData[idx], "%02X", m_nUVLampStatus); idx += 2;

    sprintf(&pData[idx], "%08X", m_nDigitalIn); idx += 8;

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

////////////////////////////////////////////////////////////////////////////////
void IOCmdRes::SetAnalogIn(int8_t ch, double ma)
{
    m_fMA[ch] = ma;
}

double IOCmdRes::GetAnalogIn(int8_t ch)
{
    return m_fMA[ch];
}

void IOCmdRes::SetAnalogIn(double ma[AI_CHANNEL_MAX])
{
    memcpy(m_fMA, ma, sizeof(double) * AI_CHANNEL_MAX);
}

void IOCmdRes::GetAnalogIn(double ma[AI_CHANNEL_MAX])
{
    memcpy(ma, m_fMA, sizeof(double) * AI_CHANNEL_MAX);
}

////////////////////////////////////////////////////////////////////////////////
void IOCmdRes::SetDigitalInBit(int8_t ch, bool bVal)
{
    if (bVal) m_nDigitalIn |=  (1 << ch);
    else      m_nDigitalIn &= ~(1 << ch);
}

bool IOCmdRes::GetDigitalInBit(int8_t ch)
{
    return (m_nDigitalIn & (1 << ch));
}
