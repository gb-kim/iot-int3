#include "SMA.h"

dutil::SMA::SMA() : m_fTotalSum(0), m_nWindowSize(100)
{
}

dutil::SMA::SMA(uint32_t nSize) : m_fTotalSum(0), m_nWindowSize(nSize)
{
}

void dutil::SMA::Reset(uint32_t nSize)
{
	m_fTotalSum = 0;
	m_nWindowSize = nSize;

	// clear queue
	std::queue<double>  empty;
	std::swap(m_buf, empty);
}

double dutil::SMA::GetAvg(double input)
{
	if (m_buf.size() == m_nWindowSize)
	{
		m_fTotalSum -= m_buf.front();
		m_buf.pop();
	}
	m_buf.push(input);
	m_fTotalSum += input;
	return static_cast<double>(m_fTotalSum / m_buf.size());
}
