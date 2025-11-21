#pragma once

namespace dutil
{
	// Exponential Weighted Moving Average
	class EWMA
	{
	public:
		EWMA(double alpha);
		EWMA(double alpha, double initialOutput);
		double GetAvg(double input);

	private:
		double                m_fAlpha;
		double                m_fOutput;
		bool                  m_bInitialized;
	};
}
