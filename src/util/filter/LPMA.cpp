#include <string.h>
#include <stdlib.h>

#include "LPMA.h"
#include "util/NumUtil.h"

#define  LPMA_DEFAULT_BANDWIDTH   (0.2)

dutil::LPMA::LPMA() :
    m_nWindowSize(100),
    m_fBandWidth(LPMA_DEFAULT_BANDWIDTH),
    m_fCutWidth(0.1),
    m_bIsBufFull(false),
    m_nBufIdx(0)
{
    m_pBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));
    m_pTmpBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));

    if ( (m_fBandWidth >= 1.0) || (m_fBandWidth <= 0.0) ) m_fBandWidth = LPMA_DEFAULT_BANDWIDTH;

    if (m_fBandWidth + m_fCutWidth > 1.0) m_fCutWidth = 0.0;
}

dutil::LPMA::LPMA(uint32_t nSize, double fBandWidth) :
    m_nWindowSize(nSize),
    m_fBandWidth(fBandWidth),
    m_fCutWidth(0.1),
    m_bIsBufFull(false),
    m_nBufIdx(0)
{
    m_pBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));
    m_pTmpBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));

    if ( (m_fBandWidth >= 1.0) || (m_fBandWidth <= 0.0) ) m_fBandWidth = LPMA_DEFAULT_BANDWIDTH;

    if (m_fBandWidth + m_fCutWidth > 1.0) m_fCutWidth = 0.0;
}

dutil::LPMA::LPMA(uint32_t nSize, double fBandWidth, double fCutWidth) :
    m_nWindowSize(nSize),
    m_fBandWidth(fBandWidth),
    m_fCutWidth(fCutWidth),
    m_bIsBufFull(false),
    m_nBufIdx(0)
{
    m_pBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));
    m_pTmpBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));

    if ( (m_fBandWidth >= 1.0) || (m_fBandWidth <= 0.0) ) m_fBandWidth = LPMA_DEFAULT_BANDWIDTH;

    if (m_fBandWidth + m_fCutWidth > 1.0) m_fCutWidth = 0.0;
}

dutil::LPMA::~LPMA()
{
    if (m_pBuf) free(m_pBuf);
    if (m_pTmpBuf) free(m_pTmpBuf);
}

void dutil::LPMA::Reset(uint32_t nSize, double fBandWidth, double fCutWidth)
{
    if (m_pBuf) free(m_pBuf);
    if (m_pTmpBuf) free(m_pTmpBuf);

    m_nWindowSize = nSize;
    m_fBandWidth  = fBandWidth;
    m_fCutWidth   = fCutWidth;
    m_bIsBufFull  = false;
    m_nBufIdx     = 0;
    m_pBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));
    m_pTmpBuf = static_cast<double*>(calloc(m_nWindowSize, sizeof(double)));

    if ( (m_fBandWidth >= 1.0) || (m_fBandWidth <= 0.0) ) m_fBandWidth = LPMA_DEFAULT_BANDWIDTH;

    if (m_fBandWidth + m_fCutWidth > 1.0) m_fCutWidth = 0.0;
}

void dutil::LPMA::AddData(double data)
{
    m_pBuf[m_nBufIdx] = data;
    m_nBufIdx++;
    if (m_nBufIdx == static_cast<int32_t>(m_nWindowSize))
    {
        m_bIsBufFull = true;
        m_nBufIdx = 0;
    }
}

double dutil::LPMA::GetAvg()
{
    int32_t  start, end;
    int32_t  cnt;
    double   total = 0.0;
    double   ret = 0;

    if (m_bIsBufFull == false)
    {
        start = static_cast<int32_t>(m_fCutWidth * m_nBufIdx);
        end   = static_cast<int32_t>((m_fCutWidth + m_fBandWidth) * static_cast<int32_t>(m_nBufIdx));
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
        start = static_cast<int32_t>(m_fCutWidth * m_nWindowSize);
        end   = static_cast<int32_t>((m_fCutWidth + m_fBandWidth) * static_cast<int32_t>(m_nWindowSize));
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
