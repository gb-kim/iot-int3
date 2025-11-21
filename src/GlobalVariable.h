#pragma once

#include <stdint.h>
#include <mutex>
#include "dw_types.h"
#include <QString>
#include <QDateTime>
#include <string>
#include <QVariant>
#include <QList>
#include <ConfigMngr.h>

using namespace std;

#define GVAR        GlobalVariable::GetInstance()

class GlobalVariable
{
    enum { E_SLAVE_CHANNEL_CNT = 16 };
    // enum { E_SLAVE_CHANNEL_CNT_OLD = 10 };
    enum { E_SLAVE_MAX_CNT = 10};
    enum { E_REUSE_DATA_CNT = 5 };
private:
	GlobalVariable();
	~GlobalVariable();

public:
	static GlobalVariable* GetInstance();

private:
    static GlobalVariable*    m_pInstance;
    std::mutex                m_mutex;

public:
	// setter / getter
	/////////////////////////////////////////////////////////////////
    void SetAppStartTime(uint32_t nVal);
    uint32_t GetAppStartTime();

	/////////////////////////////////////////////////////////////////
    ///
	/////////////////////////////////////////////////////////////////
    void SetTcTemperature(double fVal);
    double GetTcTemperature();

    void SetRtdTemperature(double fVal);
    double GetRtdTemperature();

    void clearRemoteStack();
    void SetRemoteStack(string val);
    QString GetRemoteStack();

    void SetRemote(bool val);
    bool GetRemote();

    void SetRemoteDate(QString stackCode, QDateTime begin, QDateTime end);
    void GetRemoteDate(QString stackCode, QDateTime &begin, QDateTime &end);

    void SetRemoteType(QString stackCode, QString type);
    QString GetRemoteType(QString stackCode);

    void SetTddhStatus(int val);
    bool GetTddhStatus(int val);

    void SetTofhStatus(int val);
    bool GetTofhStatus(int val);

    void SetModbusSendData(QMap<int, int> mapData);
    QMap<int, int> GetModbusSendData();

    void SetPowerMeterValueGiga(uint16_t value);
    uint16_t GetPowerMeterValueGiga();

    void SetPowerMeterValue(unsigned int value);
    unsigned int GetPowerMeterValue();

    void SetIsPoweredOff(bool val);
    bool GetIsPoweredOff();
    
    void SetTimeReset(int stackIndex, bool val);
    bool GetTimeReset(int stackIndex);

    void SetTimeReset5Sec(bool val);
    bool GetTimeReset5Sec();

    void SetTimeResetCurDt(QDateTime val);
    QDateTime GetTimeResetCurDt();

    void SetUsbStatus(bool val);
    bool GetUsbStatus();

    void SetUsbInfo(QStringList val);
    QStringList GetUsbInfo();

    void SetHeaderInfo(QStringList val);
    QStringList GetHeaderInfo();

    void SetMissedDataFlag(bool val);
    bool GetMissedDataFlag();

    void SetRemoteStatus(bool val);
    bool GetRemoteStatus();

    int GetRemoteIgnoreCount();
    void resetRemoteIgnoreCount();

    /////////////////////////////////////////////////////////////////
    void    SetAnalogInput(double arr[dwtype::AI_CH_MAX]);
    void    SetAnalogInput(uint8_t ch, double val);
    void    GetAnalogInput(double arr[dwtype::AI_CH_MAX]);
    double  GetAnalogInput(uint8_t ch);

    void    SetDigitalOut(bool arr[dwtype::DO_CH_MAX]);
    void    SetDigitalOut(uint8_t ch, bool val);
    void    GetDigitalOut(bool arr[dwtype::DO_CH_MAX]);
    bool    GetDigitalOut(uint8_t ch);
	/////////////////////////////////////////////////////////////////

    // void setModbusData(int ch, QMap<int, QVariant> data);
    // QMap<int, QVariant> getModbusData(int ch);
    void setModbusData(int slaveAddr, QList<QVariant> data);
    QList<QVariant> getModbusData(int slaveAddr);

    void setModbusData1(QMap<int, QVariant> data);
    QMap<int, QVariant> getModbusData1();

    void setModbusData2(QMap<int, QVariant> data);
    QMap<int, QVariant> getModbusData2();

    void setModbusData3(QMap<int, QVariant> data);
    QMap<int, QVariant> getModbusData3();

    void setModbusData4(QMap<int, QVariant> data);
    QMap<int, QVariant> getModbusData4();

    void setModbusData5(QMap<int, QVariant> data);
    QMap<int, QVariant> getModbusData5();

    void setModbusData6(QMap<int, QVariant> data);
    QMap<int, QVariant> getModbusData6();

    void setModbusData7(QMap<int, QVariant> data);
    QMap<int, QVariant> getModbusData7();

    void setModbusData8(QMap<int, QVariant> data);
    QMap<int, QVariant> getModbusData8();

    void setModbusData9(QMap<int, QVariant> data);
    QMap<int, QVariant> getModbusData9();

    void setModbusData10(QMap<int, QVariant> data);
    QMap<int, QVariant> getModbusData10();


private:
    uint32_t    m_nAppStartTime;
    double      m_fTcTemperature;   //  main board SPI Tc.
    double      m_fRtdTemperature;  //  main board SPI Rtd.

    bool        m_bIsRemote;
    QString     m_sRemoteStack;
    QMap<QString, QDateTime>   m_sRemoteBeginDate;
    QMap<QString, QDateTime>   m_sRemoteEndDate;
    QMap<QString, QString>     m_sRemoteType;

    int         m_nTddhStatus;
    int         m_nTofhStatus;
    QMap<int, int> m_qModbusSendData;

    double      m_arrAnalogIn[dwtype::AI_CH_MAX];
    bool        m_arrDigitalOut[dwtype::DO_CH_MAX];

    double      m_dbConnNum;

    // 기능 검증 후 배열로 변경 할 것.
    // QMap<int, QVariant> m_mModbusData;
    QList<QList<QVariant>> m_mModbusData;
    QMap<int, QVariant> m_mModbusData1;
    QMap<int, QVariant> m_mModbusData2;
    QMap<int, QVariant> m_mModbusData3;
    QMap<int, QVariant> m_mModbusData4;
    QMap<int, QVariant> m_mModbusData5;
    QMap<int, QVariant> m_mModbusData6;
    QMap<int, QVariant> m_mModbusData7;
    QMap<int, QVariant> m_mModbusData8;
    QMap<int, QVariant> m_mModbusData9;
    QMap<int, QVariant> m_mModbusData10;

    // 임시 추가. 데이터 2회 누락 될 경우만 초기화함.    
    QList<int> m_nCnt;
    int m_nCnt1;
    int m_nCnt2;
    int m_nCnt3;
    int m_nCnt4;
    int m_nCnt5;
    int m_nCnt6;
    int m_nCnt7;
    int m_nCnt8;
    int m_nCnt9;
    int m_nCnt10;

    QList<QList<QVariant>> m_mOldModbusData;
    QMap<int, QVariant> m_mOldModbusData1;
    QMap<int, QVariant> m_mOldModbusData2;
    QMap<int, QVariant> m_mOldModbusData3;
    QMap<int, QVariant> m_mOldModbusData4;
    QMap<int, QVariant> m_mOldModbusData5;
    QMap<int, QVariant> m_mOldModbusData6;
    QMap<int, QVariant> m_mOldModbusData7;
    QMap<int, QVariant> m_mOldModbusData8;
    QMap<int, QVariant> m_mOldModbusData9;
    QMap<int, QVariant> m_mOldModbusData10;

    // QMap<int, QVariant> m_mModbusData[E_SLAVE_CHANNEL_CNT];
    int m_nRecvCnt[E_SLAVE_CHANNEL_CNT];
    // QMap<int, QVariant> m_mOldModbusData[E_SLAVE_CHANNEL_CNT];

    unsigned int m_sPowerMeterValue;
    uint16_t m_sPowerMeterValueGiga;

    // 짧은 전원단절 여부 공유 변수(굴뚝전체공유)
    bool m_bIsPoweredOff;
    // 굴뚝별 시간 변경 여부 공유(Missed 데이터 생성 스레드 중지 플래그)
    QList<bool> m_lstTimeReset;
    // 시간 변경 여부 공유(CollectThread 유예 시간 동기화 플래그)
    bool m_bTimeReset5Sec;
    QDateTime m_timeResetCurDt;
    // USB 인식 상태 공유
    bool m_bUsbStatus;
    QStringList m_sUsbInfo;
    // UI Header Context
    // View의 Stack이 쌓일 수록 공용부분인 Header에서 1초마다 일어나는 일이 모든 Stack에서 중첩되고 있어
    // 가장 상위 View만 동작하고 나머지는 아래 변수로 최신 상태를 공유 받음
    QStringList m_sHeaderInfo;
    // 놓친 데이터 생성 플래그, 시간 바뀌었을 때 Worker Thread에서 생성하기 위함
    // PSET 같은 일시적인 인스턴스안에서 호출할 경우 Detached 모드를 사용해도 프로그램이 무작위로 충돌
    bool m_bMissedDataFlag;
    // 복수 굴뚝 GW 사업장에서 그린링크 배출구 복수 선택 후 명령 내리면
    // 연속으로 같은 명령을 처리하면서 문제 일으킬 수 있는 일부 명령어 보완 플래그 (ex: PUPG 명령 시 설정 날아감)
    // 모종의 이유로 중간에 플래그가 true된 채로 함수를 빠져나와
    // 영원히 명령을 무시하는 상황을 방지하기 위해 재부팅(PRBT) 명령 연속 5회 이상 시 false로 전환
    // stack 개수가 최대 4개이므로 한번에 명령 내려와도 트리거되지 않음
    bool m_bRemoteStatus;
    int m_bRemoteIgnoreCount;
};
