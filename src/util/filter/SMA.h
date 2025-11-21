#pragma once

#include <stdint.h>
#include <queue>

namespace dutil
{
	// Simple Moving Average
	class SMA
	{
	public:
		SMA();
		SMA(uint32_t nSize);

		void   Reset(uint32_t nSize);
		double GetAvg(double input);

	private:
		double                m_fTotalSum;
		uint32_t              m_nWindowSize;
		std::queue<double>    m_buf;
	};
}
