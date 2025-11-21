#include "EWMA.h"

dutil::EWMA::EWMA(double alpha) : m_fAlpha(alpha), m_fOutput(0), m_bInitialized(false)
{
}

dutil::EWMA::EWMA(double alpha, double initialOutput) : m_fAlpha(alpha), m_fOutput(initialOutput), m_bInitialized(true)
{
}

double dutil::EWMA::GetAvg(double input)
{
	if (m_bInitialized)
	{
		m_fOutput = m_fAlpha * (input - m_fOutput) + m_fOutput;
	}
	else
	{
		m_fOutput = input;
		m_bInitialized = true;
	}
	return m_fOutput;
}
