#include "TimeUtil.h"
#include "dw_features.h"
#include "dw_types.h"
#include <stdio.h>
#include <sys/time.h> // for using gettimeofday function
#include <unistd.h>
#include <mutex>
#include <string>
#include "StrUtil.h"

TimeTick::TimeTick()
{
    ResetStartTime();
    m_expiredPeriod = 0.0;
}

TimeTick::TimeTick(double expiredPeriod)
{
    ResetStartTime();
    m_expiredPeriod = expiredPeriod;
}

TimeTick::~TimeTick()
{
}

void TimeTick::ResetStartTime()
{
    gettimeofday(&m_tStart , nullptr);
}

double TimeTick::GetElapsedTime()
{
    gettimeofday(&m_tEnd , nullptr);
    m_elapsedTime = (m_tEnd.tv_sec - m_tStart.tv_sec) + (1e-6 * (m_tEnd.tv_usec - m_tStart.tv_usec));
    return m_elapsedTime;
}

double TimeTick::GetElapsedTimeVal()
{
    return m_elapsedTime;
}

int TimeTick::GetTickSec()
{
    return static_cast<int>(GetElapsedTime());
}

void TimeTick::SetExpiredPeriod(double expiredPeriod)
{
    m_expiredPeriod = expiredPeriod;
}

bool TimeTick::CheckExpired()
{
    if ( GetElapsedTime() >= m_expiredPeriod )
        return true;
    else
        return false;
}

void TimeTick::WaitForExpiredTick()
{
    double waitVal = m_expiredPeriod - GetElapsedTime();
    if (waitVal > 0)
    {
        printf("tick wait: %.8f sec \r\n", waitVal);
        usleep(static_cast<unsigned int>(waitVal * 1000000));
    }
}

///////////////////////////////////////////////////////////////

void dutil::localtime_r(const time_t *_Time, struct tm *_Tm)
{
    static std::mutex  slock;
    struct tm  *ltime;
    ltime = localtime(_Time);
    *_Tm = *ltime;
}

int dutil::SetSystemTime(int year, int mon, int day, int hour, int min, int sec)
{
#if (F_RUN_ON_WINDOWS)
    // not support for windows platform
    DW_UNUSED(year); DW_UNUSED(mon); DW_UNUSED(day); DW_UNUSED(hour); DW_UNUSED(min); DW_UNUSED(sec);
    return 0;
#else
    int  nRet = -1;
    if ( ( (1900 <= year) && (year <= 2200) ) &&
         ( (   1 <=  mon) && ( mon <= 12) )   &&
         ( (   1 <=  day) && ( day <= 31) )   &&
         ( (   0 <= hour) && (hour <= 23) )   &&
         ( (   0 <=  min) && ( min <= 59) )   &&
         ( (   0 <=  sec) && ( sec <= 59) )
       )
    {
        // cmd exam: date -s '2021-01-21 17:42:00'
        std::string cmd = dutil::FormatString("date -s '%04d-%02d-%02d %02d:%02d:%02d'",
                                              year, mon, day, hour, min, sec);
        system(cmd.c_str());
        system("hwclock -w --utc -f /dev/rtc0");
        nRet = 0;
    }
    return nRet;
#endif
}
