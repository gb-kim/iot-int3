#ifndef SENDTHREAD_H
#define SENDTHREAD_H

#include "dw_types.h"
#include "BaseThread.h"
#include "TimeUtil.h"

#include "ClientObject.h"

//#include "TDAT.h"
//#include "TDDD.h"
#include "NTP.h"

class SendThread : public BaseThread
{
    enum{
        E_SEND_30MIN_5MIN = 0,  //  30분자료 모두전송 / 5분자료 선별전송
        E_SEND_ALL = 1,         //  5분자료, 30분자료 모두전송
        E_SEND_5MIN = 2         //  5분 자료만 전송
    };

private:
    SendThread();
    ~SendThread();

public:
    int startThread();

    static SendThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void send_thread();
    void getInitInfo();

    void checkTUPG();
    void checkPRBT();
    void checkNTP(struct tm ltime);

    void checkTDAH(struct tm ltime);
    void checkTFDH(struct tm ltime);
    void checkTDDH(struct tm ltime);

    void sendData(struct tm ltime);
    // for self Monitoring
    void sendDataToDisp(struct tm ltime);

private:
    TimeTick m_tickTfth;
    TimeTick m_tickTdah;

    TDAH* mTDAH;
    TDDH* mTDDH;

    // for self Monitoring
    TDAH* mTDAHForDisp;
    TimeTick m_tickSelfMonitoring;

    NTP* m_NTP;

    // TFDT check time
    int m_nTFDTTimeHour[4];
    int m_nTFDTTimeMin[4];

    // TUPG check flag
    bool m_nIsUpdated;

    // PRBT check flag
    bool m_nIsPrbt;

    // Avoid duplicate transmissions.
    bool m_bIsSended;

    // NTP check time
    int m_nNtpTimeHour;
    int m_nNtpTimeMin;
    int m_sLastUpdatedDate;
    bool m_bIsSyncingNtp;
    bool m_bIsSyncedNtp;
    bool m_bIsSyncingTTIM;
    int m_nTDDHTimeMin;
    bool m_bIsSyncingTDDH;

    bool m_bIsExistItems;

    int m_nCompanyCode;
};

#endif // SENDTHREAD_H
