#include "EMA.h"

dutil::EMA::EMA(double alpha) : m_fAlpha(alpha), m_fOutput(0), m_bInitialized(false)
{
}

double dutil::EMA::GetAvg(double input)
{
	if (m_bInitialized)
	{
		m_fOutput = m_fAlpha * input + (1 - m_fAlpha) * m_fOutput;
	}
	else
	{
		m_fOutput = input;
		m_bInitialized = true;
	}
	return m_fOutput;
}
