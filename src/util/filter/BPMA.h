#pragma once

#include <stdint.h>
#include <queue>

namespace dutil
{
    // Band Pass Moving Average
    class BPMA
	{
	public:
        BPMA();
        BPMA(uint32_t nSize, double fBandWidth);
        ~BPMA();

        void   Reset(uint32_t nSize, double fBandWidth);
        void   AddData(double data);
        double GetAvg();
        int    Size();
        bool   IsBufFull();

	private:
        uint32_t              m_nWindowSize;
        double                m_fBandWidth;
        bool                  m_bIsBufFull;
        int32_t               m_nBufIdx;
        double                *m_pBuf;
        double                *m_pTmpBuf;
        double                m_fCmpValue;
	};
}
