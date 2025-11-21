#pragma once

#include <stdint.h>
#include <queue>

namespace dutil
{
    // High Pass Moving Average
    class HPMA
	{
	public:
        HPMA();
        HPMA(uint32_t nSize, double fBandWidth);
        HPMA(uint32_t nSize, double fBandWidth, double fCutWidth);
        ~HPMA();

        void   Reset(uint32_t nSize, double fBandWidth, double fCutWidth);
        void   AddData(double data);
        double GetAvg();

	private:
        uint32_t              m_nWindowSize;
        double                m_fBandWidth;
        double                m_fCutWidth;
        bool                  m_bIsBufFull;
        int32_t               m_nBufIdx;
        double                *m_pBuf;
        double                *m_pTmpBuf;
	};
}
