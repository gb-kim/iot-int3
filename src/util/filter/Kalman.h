#pragma once

#include <stdint.h>

namespace dutil
{
	// Kalman Filter
	class Kalman
	{
	public:
		Kalman();
		Kalman(double p, double q, double r);
		~Kalman();

	public:
		void   Reset(double val);
		void   SetPQR(double p, double q, double r);
		double GetAvg(double input);

	private:
		double P;
		double Q;
		double R;

		double x;
	};
}
