#ifndef COLLECTTHREAD_H
#define COLLECTTHREAD_H

#include "dw_types.h"
#include "BaseThread.h"
#include "TimeUtil.h"
#include "PacketBase.h"

#include "IOT_feature.h"
#include "ConfigMngr.h"
#include "DBMngr.h"

using namespace std;

typedef struct{
    QString sDischargeUniqueCode;
    int cDischargeStatus;
    QDateTime qFinishDateTime;
} stDischargePending;

typedef struct{
    QString sPreventionUniqueCode;
    int cPreventionStatus;
    int nDataStatus;
    int nOperationStatus;
    QDateTime qFinishDateTime;
} stPreventionPending;

class CollectThread : public BaseThread
{
    enum { E_RUN_CYCLE = 1 };
    enum { E_DB_INSERT_CYCLE = 5 };


    enum {
        E_MAIN_BOARD_ANALOG_MAX_VALUE = 20,
        E_SLAVE_BOARD_MODBUS_MAX_VALUE = 100
         };

    enum {
        E_STATUS_TURN_OFF = 0x00,
        E_STATUS_TURN_ON = 0x01,
        E_STATUS_AFTER_TURN_OFF = 0x02,
        E_STATUS_AFTER_TURN_ON = 0x03
    };

    enum { E_DRIVE_MODE_ALTER = 1 };

#ifndef FEATURE_KECO_AUTHENTICATION_MODE
    enum { E_INPUT_DELAY_CNT = 3 };
#endif
    
private:
    CollectThread();
    ~CollectThread();

public:
    int startThread();

    static CollectThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void collect_thread();

    void getSettingInfo();
    void getAnalogData(double *aiData);

    void create5secData();
    void insert5secData();
    void setUiDataToModel();

    void checkDischargeFacilityList(QList<stDischargePending> data);
    void checkPreventionFacilityList(QList<stPreventionPending> data);

    void checkAbnormalStatus();
    void checkDischargePendingStatus();
    void checkPreventionPendingStatus();

    void checkPowerFlicker();
    void resetPendingTime(QDateTime prevDt);

//    void cofficientAnalogInValue(double *data);
//    void cofficientAnalogInValue(QMap<int, QVariant> &data);

    QList<QVariant> agingTest(int slaveAddr);

private:
    DBMngr *m_dbMngr;
    QList<st_item_info> m_listItem;
    QList<st_5sec> m_list5SecData;
    QMap<QString, int> q_mModbusInfo;

    QList<stDischargePending> m_lstDischargePending;
    QList<stPreventionPending> m_lstPreventionPending;
#ifndef FEATURE_KECO_AUTHENTICATION_MODE
    QMap<QString, int> m_mapDischargeTurnOnCnt;
    QMap<QString, int> m_mapPreventTurnOffCnt;
    QMap<QString, int> m_mapDischargeTurnOffCnt;
#endif

    int m_nTestCnt = 0;

    bool m_bPowerMeterMode;
    bool m_bExhibitionMode;
    bool m_bModbusTcpMode;
#ifndef FEATURE_KECO_AUTHENTICATION_MODE
    bool m_bIsPoweredOff;
#endif
};

#endif // COLLECTTHREAD_H
