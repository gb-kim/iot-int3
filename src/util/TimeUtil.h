#ifndef TIME_UTIL_H
#define TIME_UTIL_H

#include <time.h>

class TimeTick
{
public:
    TimeTick();
    TimeTick(double expiredPeriod);
    ~TimeTick();
    void   ResetStartTime();

    double GetElapsedTime();
    double GetElapsedTimeVal();
    int    GetTickSec();

    void   SetExpiredPeriod(double expiredPeriod);
    bool   CheckExpired();
    void   WaitForExpiredTick();

private:
    struct timeval    m_tStart;
    struct timeval    m_tEnd;
    double            m_elapsedTime;
    double            m_expiredPeriod;
};

namespace dutil
{
    void localtime_r(const time_t *_Time, struct tm *_Tm);
    int  SetSystemTime(int year, int mon, int day, int hour, int min, int sec);
}

#endif //TIME_UTIL_H
