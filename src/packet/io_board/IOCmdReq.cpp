#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "IOCmdReq.h"
#include "StrUtil.h"

IOCmdReq::IOCmdReq() :
        IOPacketBase(dwtype::SLAVE_ID_INTEGRATED_IOB, dwtype::IO_CMD_REQ),
        m_nDigitalOut(0),
        m_nDigitalLoop(0),
        m_nUVLamp(1)
{
    memset(m_fMA, 0x00, sizeof(m_fMA));
}

IOCmdReq::IOCmdReq(double ma[AO_CHANNEL_MAX], uint32_t digitalOut, uint32_t digitalLoop) :
        IOPacketBase(dwtype::SLAVE_ID_INTEGRATED_IOB, dwtype::IO_CMD_REQ),
        m_nDigitalOut(digitalOut),
        m_nDigitalLoop(digitalLoop),
        m_nUVLamp(1)
{
    memcpy(m_fMA, ma, sizeof(m_fMA));
}

IOCmdReq::~IOCmdReq()
{
}

int32_t IOCmdReq::FromPacket(char *pData, int32_t nData)
{
    int32_t   idx = 5;
    int32_t   nRet = 0;
    char      pTmp[10];
    int32_t   val;

    if (nData < 153) return -1;

    nRet = IOPacketBase::FromPacket(pData, nData);
    if (nRet != 0) return nRet;

    // get analog-out data
    for (int32_t i = 0; i < AO_CHANNEL_MAX; i++)
    {
        memset(pTmp, 0x00, sizeof(pTmp));
        memcpy(pTmp, &pData[idx], 8);
        val = static_cast<int32_t>(strtoul(pTmp, nullptr, 16));
        m_fMA[i] = static_cast<double>(val) / 1000.0;
        idx += 8;
    }

    // get digital-out data
    memcpy(pTmp, &pData[idx], 8);
    m_nDigitalOut = static_cast<uint32_t>(strtoul(pTmp, nullptr, 16));

    // get digital-loop data
    idx += 8;
    memcpy(pTmp, &pData[idx], 8);
    m_nDigitalLoop = static_cast<uint32_t>(strtoul(pTmp, nullptr, 16));

    // get uv lamp status
    idx += 8;
    memset(pTmp, 0x00, sizeof(pTmp));
    memcpy(pTmp, &pData[idx], 2);
    m_nUVLamp = static_cast<uint8_t>(strtoul(pTmp, nullptr, 16));

    // check ETX
    idx += 2;
    if (pData[idx] != dwtype::CODE_ETX) return -4;

    // check checksum
    idx++;
    dutil::MakeCheckSum(pData, idx, m_chk1, m_chk2);
    if ( (m_chk1 != pData[idx]) || (m_chk2 != pData[idx + 1]) ) return -5;

    // check CR
    idx += 2;
    if (pData[idx] != dwtype::CODE_CR) return -6;

    return 0;
}

bool IOCmdReq::ToPacket(char *pData, int32_t &nData)
{
    int32_t   idx = 5;
    uint32_t  val;
    bool      bRet = false;

    if (nData < 153 + 1) return false;

    bRet = IOPacketBase::ToPacket(pData, nData);
    if (bRet == false) return false;

    // set analog-out data
    for (int32_t i = 0; i < AO_CHANNEL_MAX; i++)
    {
        val = static_cast<uint32_t>(m_fMA[i] * 1000.0);
        sprintf(&pData[idx], "%08X", val);
        idx += 8;
    }

    // set digital-out data
    sprintf(&pData[idx], "%08X", m_nDigitalOut);  idx += 8;

    // set digital-loop data
    sprintf(&pData[idx], "%08X", m_nDigitalLoop);  idx += 8;

    // set uv lamp status
    sprintf(&pData[idx], "%02X", m_nUVLamp); idx += 2;

    // set data(ETX / checksum / CR)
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
void IOCmdReq::SetAnalogOut(int8_t ch, double ma)
{
    m_fMA[ch] = ma;
}

double IOCmdReq::GetAnalogOut(int8_t ch)
{
    return m_fMA[ch];
}

void IOCmdReq::SetAnalogOut(double ma[AO_CHANNEL_MAX])
{
    memcpy(m_fMA, ma, sizeof(double) * AO_CHANNEL_MAX);
}

void IOCmdReq::GetAnalogOut(double ma[AO_CHANNEL_MAX])
{
    memcpy(ma, m_fMA, sizeof(double) * AO_CHANNEL_MAX);
}

////////////////////////////////////////////////////////////////////////////////
void IOCmdReq::SetDigitalOutBit(int8_t ch, bool bVal)
{
    if (bVal) m_nDigitalOut |=  (1 << ch);
    else      m_nDigitalOut &= ~(1 << ch);
}

bool IOCmdReq::GetDigitalOutBit(int8_t ch)
{
    return (m_nDigitalOut & (1 << ch));
}

void IOCmdReq::SetDigitalLoopBit(int8_t ch, bool bVal)
{
    if (bVal) m_nDigitalLoop |=  (1 << ch);
    else      m_nDigitalLoop &= ~(1 << ch);
}

bool IOCmdReq::GetDigitalLoopBit(int8_t ch)
{
    return (m_nDigitalLoop & (1 << ch));
}
