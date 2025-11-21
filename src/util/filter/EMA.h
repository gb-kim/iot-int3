#pragma once

namespace dutil
{
	// Exponential Moving Average
	class EMA
	{
	public:
		EMA(double alpha);
		double GetAvg(double input);

	private:
		double                m_fAlpha;
		double                m_fOutput;
		bool                  m_bInitialized;
	};
}
