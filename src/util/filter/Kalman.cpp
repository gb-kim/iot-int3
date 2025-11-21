#include "Kalman.h"

dutil::Kalman::Kalman()
{
	SetPQR(1.0, 0.005, 0.08);
}

dutil::Kalman::Kalman(double p, double q, double r)
{
	SetPQR(p, q, r);
}

dutil::Kalman::~Kalman()
{
}

void dutil::Kalman::Reset(double val)
{
	P = 1.0;
	x = val;
}

void dutil::Kalman::SetPQR(double p, double q, double r)
{
	P = p; // posteriori error convarance
	Q = q; // the process noise covariance
	R = r; // the measurement noise covariance

	x = 0.0;
}

double dutil::Kalman::GetAvg(double input)
{
	double K = 0.0;

	P = P + Q;
	K = P / (P + R);
	x = x + K * (input - x);
	P = (1 - K)*P;

	return x;
}
