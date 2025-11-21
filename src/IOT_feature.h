#ifndef IOT_FEATURE_H
#define IOT_FEATURE_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QStringList>

using namespace std;

enum
{
    E_CATEGORY_DISCHARGE = 0,   //  배출시설
    E_CATEGORY_VENTILATION,     //  송풍시설
    E_CATEGORY_PREVENTION,      //  방지시설

    E_CATEGORY_ITEM = 10,
    E_CATEGORY_ITEM_USER_ADD,
};

typedef struct{
    int id;
    QString companyCode;
    QString pw;
    QString fwVer;
    QString verDate;
    QString hashCode;
    int verUpdated;
    QString manCode;
    QString gwModel;
    QString ntpIp;
    QString ntpPort;
    QString ntpTime;
    int ntpLastUpdatedDate;
    QString tupgIp;
    QString tupgPort;
    QString tupgOldIp;
    QString tupgOldPort;
} st_system_info;

typedef struct{
    int id;
    QString stackCode;
    QString tfdtTime;
    int sendType;
    int disWaitTime;
    int prevWaitTime;
} st_stack_info;

typedef struct{
    QString stack;
    int facType;
    QString facCode;
    QString facNumber;
    QString itemCode;
    QString itemDesc;
    bool rep;
    QString repFacCode;
    double min;     //  input min
    double max;     //  input max
    double stdMin;  //  default 3.9 mA
    double outMin;  //  default 0
    double outMax;  //  default 100
    int outUse;  //  default use
    int commType;
    QString modbusAddr;
    QString channel;    //  COM1, COM2, COM3, A1, A2, A3
    int maintenance;
    int use;
    int send;
    int modbusSendAddr;
    QString facNumber2;
    int drvMode;  //  Driving Mode - 0(Normal), 1(Alternation)
    QString facDesc;
} st_item_info;
Q_DECLARE_METATYPE(st_item_info);

typedef struct{
    QString fanCode;
    int dataStatus;
    int operStatus;
} st_pending_period;

typedef struct{
    QString datetime;
    QString stackCode;
    QString facCode;
    QString itemCode;
    int inputType;
    double normalAiValue;
    double abnormalAiValue;
    double analogValue;
    double normalValue;
    double abnormalValue;
    int dataStatus;
    int operationStatus;
    int preventionStatus;
    bool isRepresentant;
    QString facNumber;
    QString facDesc;
    QString repFacCode;
} st_5sec;
Q_DECLARE_METATYPE(st_5sec);

typedef struct{
    QString datetime;
    QString stackCode;
    QString facCode;
    QString itemCode;
    double analogValue;
    double value;
    int dataStatus;
    int operationStatus;
    int preventionStatus;
    QString repCode;
} st_5min;

typedef struct{
    QString datetime;
    QString stackCode;
    QString facCode;
    QString itemCode;
    double value;
    int dataStatus;
    int operationStatus;
    int preventionStatus;
} st_30min;

typedef struct{
    int dest;
    QString desc;
    QString ip;
    QString port;
    QString netmask;
    QString gateway;
    int use;
} st_net_info;

typedef struct{
//    int id;
    int addr;
//    int inputType;
    int channel;
//    double min;
//    double max;
//    double A;
//    double B;
    double offset;
} st_analog_info;

typedef struct{
    int slaveId;
    int channel;
    double A;
    double B;
    double offset;
} st_coeff;
#endif // IOT_FEATURE_H
