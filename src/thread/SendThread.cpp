#include "SendThread.h"
#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <QDebug>
#include <QList>
#include <QDateTime>

#include "dw_features.h"
#include "dw_types.h"
#include "LogUtil.h"
#include "TimeUtil.h"
#include "StrUtil.h"
#include "CalUtil.h"
#include "NumUtil.h"
#include "CommonModel.h"
#include "GlobalVariable.h"
#include "PacketType.h"

#if F_RUN_ON_AGAING_TEST_MODE
#include "PSET.h"
#include <QTime>
#endif

SendThread::SendThread()
{
    mTDAH = new TDAH();
    mTDDH = new TDDH();
    mTDAHForDisp = new TDAH();
//    m_NTP = new NTP();

    for(int i=0;i<4;i++)
    {
        m_nTFDTTimeHour[i] = -1;
        m_nTFDTTimeMin[i] = 01;
    }

    m_nNtpTimeHour = 0;
    m_nNtpTimeMin = 0;
    m_bIsSyncingNtp = false;
    m_bIsSyncedNtp = false;
    m_bIsSyncingTTIM = false;
    m_nTDDHTimeMin = 0;
    m_bIsSyncingTDDH = false;
    m_bIsExistItems = false;

    m_nIsUpdated = CONFIG->getEtcValue("TUPG").toInt();
    m_nIsPrbt = CONFIG->getEtcValue("PRBT").toInt();

    getInitInfo();
}

SendThread::~SendThread()
{
    delete mTDAH;
    delete mTDDH;
    delete mTDAHForDisp;
}

int SendThread::startThread()
{
    return start(SendThread::thread_fn, this);
}

SendThread* SendThread::getInstance()
{
    static SendThread  obj;
    return &obj;
}

void* SendThread::thread_fn(void *arg)
{
    if (!arg) return nullptr;

    SendThread *pInst = static_cast<SendThread*>(arg);
    pInst->send_thread();

    return nullptr;
}

void SendThread::send_thread()
{
    DPRINTF("send thread has been started. \r\n");

    time_t     now;
    struct tm  ltime;

    checkTUPG();
    checkPRBT();


    m_tickTdah.SetExpiredPeriod(60);
    m_tickTdah.ResetStartTime();
    m_tickTfth.SetExpiredPeriod(60);
    m_tickTfth.ResetStartTime();

    m_tickSelfMonitoring.SetExpiredPeriod(60);
    m_tickSelfMonitoring.ResetStartTime();

    while(m_bStarted)
    {
        time(&now);
        dutil::localtime_r(&now, &ltime);

        if(CONFIG->isChangedSysInfo() || CONFIG->isChangedItemInfo(0x20))
            getInitInfo();

        // time sync
        checkNTP(ltime);

        checkTFDH(ltime);

        checkTDDH(ltime);

        sendData(ltime);

        sendDataToDisp(ltime);

        usleep(1000 * 1000 * 1);  // wait for 1 sec
    }
    return;
}

void SendThread::getInitInfo()
{
    st_system_info sysInfo = CONFIG->getSystemInfo();

    m_nCompanyCode = sysInfo.companyCode.toInt(0);
    m_nTDDHTimeMin = m_nCompanyCode % 60;
    m_nNtpTimeHour = sysInfo.ntpTime.left(2).toInt();
    m_nNtpTimeMin = sysInfo.ntpTime.right(2).toInt();
    m_sLastUpdatedDate = sysInfo.ntpLastUpdatedDate;

    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
    for(int i=0;i<stackInfo.length();i++)
    {
        if(stackInfo.at(i).stackCode != "")
        {
            QString tfdtTime = stackInfo.at(i).tfdtTime;
            if(stackInfo.at(i).tfdtTime.length() == 3)
                tfdtTime = "0" + stackInfo.at(i).tfdtTime;
            else if(stackInfo.at(i).tfdtTime.length() == 2)
                tfdtTime = "00" + stackInfo.at(i).tfdtTime;
            else if(stackInfo.at(i).tfdtTime.length() == 1)
                tfdtTime = "000" + stackInfo.at(i).tfdtTime;
            else
                tfdtTime = stackInfo.at(i).tfdtTime;

            m_nTFDTTimeHour[i] = tfdtTime.left(2).toInt();
            m_nTFDTTimeMin[i] = tfdtTime.right(2).toInt();
        }
    }

    if(CONFIG->getItemInfoAlt().length() > 0)
        m_bIsExistItems = true;
    else
        m_bIsExistItems = false;
}

void SendThread::checkTUPG()
{
    if(m_nIsUpdated)
    {
        qDebug() << Q_FUNC_INFO << __LINE__ << m_nIsUpdated;
        CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TUPG);
        m_nIsUpdated = false;
    }
}

void SendThread::checkPRBT()
{
    if(m_nIsPrbt)
    {
        qDebug() << Q_FUNC_INFO << __LINE__ << m_nIsPrbt;
        CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2);
        CONFIG->setEtcInfoToJson("PRBT", "0");
        m_nIsPrbt = false;
    }
}

void SendThread::checkNTP(struct tm ltime)
{
//    if(((m_nNtpTimeHour == ltime.tm_hour) && (m_nNtpTimeMin == ltime.tm_min)
//        && (5 <= ltime.tm_sec))
//            && (!m_bIsSyncingNtp))
//    {
//        qDebug() << "SEND NTP";
//        m_bIsSyncingNtp = true;
//        NTP ntp;
//        ntp.sync();
//        m_bIsSyncedNtp = false;//ntp.isSyncedTime();
//    }
//    else
        if(((m_nNtpTimeHour == ltime.tm_hour) && ((m_nNtpTimeMin+1) == ltime.tm_min))
            && (!m_bIsSyncedNtp) && (!m_bIsSyncingTTIM))
    {
        qDebug() << "SEND TTIM";
        m_bIsSyncingTTIM = true;
        CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TTIM);
    }

    if(m_nNtpTimeMin != ltime.tm_min)
        m_bIsSyncingNtp = false;

    if((m_nNtpTimeMin+2) == ltime.tm_min)
        m_bIsSyncingTTIM = false;
}


void SendThread::checkTFDH(struct tm ltime)
{
    if(m_tickTfth.CheckExpired())
    {
        m_tickTfth.ResetStartTime();
        for(int i=0;i<4;i++)
        {
            if((m_nTFDTTimeHour[i] == ltime.tm_hour)
                && (m_nTFDTTimeMin[i] == ltime.tm_min))
            {
                CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TFDH);
                break;
            }
        }
    }
}

void SendThread::checkTDDH(struct tm ltime)
{
    if(m_bIsExistItems)
    {
        // 서버 과부하 상황에 1시간마다 1번씩 (사업장 % 60)분마다 재전송 시도하도록 수정
        if((ltime.tm_min == m_nTDDHTimeMin) && (ltime.tm_sec < 3) && !m_bIsSyncingTDDH)
        {
            m_bIsSyncingTDDH = true;
            mTDDH->generateTransData(false);
            if(mTDDH->getSize() > 0)
            {
                QMap<int, QByteArray> sendMapData = mTDDH->getSendMapData();

                if(sendMapData.size() != 0)
                    (void)CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TDDH);
            }
        }
        else if((ltime.tm_min != m_nTDDHTimeMin))
            m_bIsSyncingTDDH = false;
    }
}

void SendThread::sendData(struct tm ltime)
{
    if(m_tickTdah.CheckExpired())
    {
        m_tickTdah.ResetStartTime();
        if(m_bIsExistItems)
        {
            // TDAH가 아닌 TFDH, TNOH는 5분마다 다시 보내도록 변경
            // 공단서버 무응답 상황에서 매초마다 못보냈던 TFDH, TNOH도 포함해서 보내게 되면
            // T계열 통신 소켓이 timeout에서 무한정 blocking 당하면서
            // 소켓 개수 제한(2개)을 계속 점유하고 있고
            // 실시간 데이터(TDAH)에도 로직에도 영향을 끼치는 것처럼 보임
            // (어차피 공단서버 무응답이면 TDAH도 TFDH로 변환되지만
            // 무한 blocking 상태에서 P계열 명령이 내려올 때(재부팅 등)
            // 예기치 못할 문제가 발생할 수 있음)

            // TDAH가 전송되는 시간대인 5분 단위에 보내면
            // 서버 과부하로 무응답 or NAK 받을 확률이 높아서
            // 분의 1의 자리가 3분, 8분 단위일 때 보내도록 처리
            if (ltime.tm_min % 5 == 3)
                mTDAH->generateTransData(true, false);
                
            // TNOH는 TDAH가 전송될 때 보내라고 되어있으므로
            // TDHA가 만들어지는 0분, 5분 단위 직후인 1분, 6분 단위에 처리
            else if (ltime.tm_min % 5 == 1)
                mTDAH->generateTransData(false, true);
                
            else
                mTDAH->generateTransData(false, false);

            QMap<int, QByteArray> sendMapData = mTDAH->getSendMapData();

            if(sendMapData.size() != 0)
            {
                if(!CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TDAH))
                {
                    // change TDAH to TFDH
                    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
                    while (i != sendMapData.constEnd())
                    {
                        int id = i.key();
                        QByteArray data = i.value();
                        mTDAH->convertFromTDAH_toTFDH(id, data);
                        ++i;
                    }
                }
            }
        }
    }
}


void SendThread::sendDataToDisp(struct tm ltime)
{
    if(m_tickSelfMonitoring.CheckExpired())
    {
        m_tickSelfMonitoring.ResetStartTime();
        if(m_bIsExistItems)
        {
            if (ltime.tm_min % 5 == 1)
                mTDAHForDisp->generateTransDataToDisp(true);

            QMap<int, QByteArray> sendMapData = mTDAHForDisp->getSendMapData();

            if(sendMapData.size() != 0)
            {
                CLIENT->setSendEvent(PacketBase::E_MODE_DCS, dwtype::E_DATA_TDAH_FOR_DISP);
            }
        }
    }
}
