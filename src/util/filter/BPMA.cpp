#include <string.h>
#include <stdlib.h>

#include "BPMA.h"
#include "util/NumUtil.h"

#define  BPMA_DEFAULT_BANDWIDTH   (0.4)

dutil::BPMA::BPMA() :
    m_nWindowSize(100),
    m_fBandWidth(BPMA_DEFAULT_BANDWIDTH),
    m_bIsBufFull(false),
    m_nBufIdx(0)
{
    m_pBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));
    m_pTmpBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));

    if ( (m_fBandWidth >= 1.0) || (m_fBandWidth <= 0.0) ) m_fBandWidth = BPMA_DEFAULT_BANDWIDTH;
}

dutil::BPMA::BPMA(uint32_t nSize, double fBandWidth) :
    m_nWindowSize(nSize),
    m_fBandWidth(fBandWidth),
    m_bIsBufFull(false),
    m_nBufIdx(0)
{
    m_pBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));
    m_pTmpBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));

    if ( (m_fBandWidth >= 1.0) || (m_fBandWidth <= 0.0) ) m_fBandWidth = BPMA_DEFAULT_BANDWIDTH;
}

dutil::BPMA::~BPMA()
{
    if (m_pBuf) free(m_pBuf);
    if (m_pTmpBuf) free(m_pTmpBuf);
}

int dutil::BPMA::Size()
{
    return m_nBufIdx;
}

bool dutil::BPMA::IsBufFull()
{
    return m_bIsBufFull;
}

void dutil::BPMA::Reset(uint32_t nSize, double fBandWidth)
{
    if (m_pBuf) free(m_pBuf);
    if (m_pTmpBuf) free(m_pTmpBuf);

    m_nWindowSize = nSize;
    m_fBandWidth  = fBandWidth;
    m_bIsBufFull  = false;
    m_nBufIdx     = 0;
    m_pBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));
    m_pTmpBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));

    if ( (m_fBandWidth >= 1.0) || (m_fBandWidth <= 0.0) ) m_fBandWidth = BPMA_DEFAULT_BANDWIDTH;
}

void dutil::BPMA::AddData(double data)
{
    m_pBuf[m_nBufIdx] = data;
    m_nBufIdx++;
    if (m_nBufIdx == static_cast<int32_t>(m_nWindowSize))
    {
        m_bIsBufFull = true;
        m_nBufIdx = 0;
    }
}

double dutil::BPMA::GetAvg()
{
    int32_t  start, end;
    int32_t  cnt, tmp;
    double   total = 0.0;
    double   ret = 0;

    if (m_bIsBufFull == false)
    {
        //start = (m_nBufIdx - (int32_t)(m_nBufIdx * m_fBandWidth)) / 2.0;
        tmp   = static_cast<int32_t>(m_nBufIdx * m_fBandWidth);
        start = static_cast<int32_t>((m_nBufIdx - tmp) / 2.0);
        end   = m_nBufIdx - start;
        cnt   = end - start;

        if (cnt > 0)
        {
            memcpy(m_pTmpBuf, m_pBuf, m_nWindowSize * sizeof(double));
            qsort(m_pTmpBuf, static_cast<size_t>(m_nBufIdx), sizeof(double), dutil::CMP_DOUBLE_ASCENDING);
            for (int i = start; i < end; i++)
            {
                total += m_pTmpBuf[i];
            }
            ret = total / cnt;
        }
        else
        {
            for (int i = 0; i < m_nBufIdx; i++)
            {
                total += m_pBuf[i];
            }
            ret = total / m_nBufIdx;
        }
    }
    else
    {
        //start = (m_nWindowSize - (int32_t)(m_nWindowSize * m_fBandWidth)) / 2.0;
        tmp   = static_cast<int32_t>(m_nWindowSize * m_fBandWidth);
        start = static_cast<int32_t>((static_cast<int32_t>(m_nWindowSize) - tmp) / 2.0);
        end   = static_cast<int32_t>(m_nWindowSize) - start;
        cnt   = end - start;

        if (cnt > 0)
        {
            memcpy(m_pTmpBuf, m_pBuf, m_nWindowSize * sizeof(double));
            qsort(m_pTmpBuf, m_nWindowSize, sizeof(double), dutil::CMP_DOUBLE_ASCENDING);
            for (int i = start; i < end; i++)
            {
                total += m_pTmpBuf[i];
            }
            ret = total / cnt;
        }
    }

    return ret;
}
