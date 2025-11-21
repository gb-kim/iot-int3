#ifndef EQUIP_ELEMENT_H
#define EQUIP_ELEMENT_H

#include <stdint.h>
#include <string>
#include <mutex>
#include "Element.h"
#include "dw_types.h"

using namespace rapidjson;
using namespace std;

class EquipElement : public Element
{
public:
    const static char*   NAME;

private:
    const static char*   KEY_CONFIG_VERSION;
    const static char*   KEY_MODEL_NAME;
    const static char*   KEY_MAJOR_VER;
    const static char*   KEY_MINOR_VER;
    const static char*   KEY_SERIAL_NUM;
    const static char*   KEY_GAS_UNIT;
    const static char*   KEY_RESPONSE_TIME;
    const static char*   KEY_MEASURING_LENGTH;  // ndir cell measuring length
    const static char*   KEY_USE_REF_SIG_CORRECTION;
    const static char*   KEY_BASE_REF_SIG;
    const static char*   KEY_DATA_LOGGING_INTERVAL;
    const static char*   KEY_DATA_RETENTION_PERIOD;
    const static char*   KEY_USE_EXT_MEDIA_LOG;

    const static char*   KEY_USE_PROBE_PURGE_SIG;

    const static char*   KEY_USE_NOX;
    const static char*   KEY_USE_CALIBRATION_WATER;
    const static char*   KEY_CALBRATION_WATER_PERCENT;
    const static char*   KEY_USE_SMOOTHING_FILTER;
    const static char*   KEY_USE_CALIBRATION_O2;
    const static char*   KEY_CALIBRATION_O2_STANDARD;
    const static char*   KEY_CALIBRATION_O2_MEASUREMENT;
    const static char*   KEY_H2O_CORRECTION_XW;
    const static char*   KEY_O2_CORRECTION_OS;
    const static char*   KEY_O2_CORRECTION_OA;
    const static char*   KEY_LCD_INACTIVE_TIME;
    const static char*   KEY_LCD_INACTIVE_BRIGHT;
    const static char*   KEY_LAMP_RUNNING_TIME;
    const static char*   KEY_LAMP_WARNING_TIME;
    const static char*   KEY_AI_CORRECTION_4MA;
    const static char*   KEY_AI_CORRECTION_20MA;
    const static char*   KEY_AO_CORRECTION_4MA;
    const static char*   KEY_AO_CORRECTION_20MA;
    const static char*   KEY_ANALOG_OUT_DURATION;
    const static char*   KEY_DROP_RANGE;

public:
    EquipElement(Document& doc);
    ~EquipElement();

    void        FromJSON();
    Value&      ToJSON();

public:
    string      GetConfigVersion();  // not used config
    void        SetConfigVersion(string val, bool bAutoSync=true);  // not used config

    string      GetModel();  // not used config
    void        SetModel(string model, bool bAutoSync=true);  // not used config

    int32_t     GetMajorVer();  // not used config
    void        SetMajorVer(int32_t ver, bool bAutoSync=true);  // not used config

    int32_t     GetMinorVer();  // not used config
    void        SetMinorVer(int32_t ver, bool bAutoSync=true);  // not used config

    string      GetSerialNum();
    void        SetSerialNum(string val, bool bAutoSync=true);

    int32_t     GetGasUnit();
    void        SetGasUnit(int32_t val, bool bAutoSync=true);

    int32_t     GetResponseTime();
    void        SetResponseTime(int32_t val, bool bAutoSync=true);

    double      GetMeasuringLength();
    void        SetMeasuringLength(double val, bool bAutoSync=true);

    bool        GetUseRefSigCorrection();
    void        SetUseRefSigCorrection(bool val, bool bAutoSync=true);

    double      GetBaseRefSig();
    void        SetBaseRefSig(double val, bool bAutoSync=true);

    uint32_t    GetDataLoggingInterval();
    void        SetDataLoggingInterval(uint32_t val, bool bAutoSync=true);

    uint32_t    GetDataRetentionPeriod();
    void        SetDataRetentionPeriod(uint32_t val, bool bAutoSync=true);

    bool        GetUseExtMediaLog();
    void        SetUseExtMediaLog(bool val, bool bAutoSync=true);

    bool        GetUseProbePurgeSig();
    void        SetUseProbePurgeSig(bool val, bool bAutoSync=true);

    int32_t     GetUseNox();
    void        SetUseNox(int32_t val, bool bAutoSync=true);

    int32_t     GetUseCalWater();
    void        SetUseCalWater(int32_t val, bool bAutoSync=true);

    double      GetCalWaterPercent();
    void        SetCalWaterPercent(double val, bool bAutoSync=true);

    int32_t*    GetUseSmoothingFilter();
    void        SetUseSmoothingFilter(int32_t array[dwtype::GAS_TYPE_MAX], bool bAutoSync=true);

    int32_t     GetUseCalO2();
    void        SetUseCalO2(int32_t val, bool bAutoSync=true);

    double      GetCalO2Standard();
    void        SetCalO2Standard(double val, bool bAutoSync=true);

    double      GetCalO2Measurement();
    void        SetCalO2Measurement(double val, bool bAutoSync=true);

    double      GetH2OCorrectionXw();
    void        SetH2OCorrectionXw(double val, bool bAutoSync=true);

    double      GetO2CorrectionOs();
    void        SetO2CorrectionOs(double val, bool bAutoSync=true);

    double      GetO2CorrectionOa();
    void        SetO2CorrectionOa(double val, bool bAutoSync=true);

    int32_t     GetLcdInactiveTime();
    void        SetLcdInactiveTime(int32_t val, bool bAutoSync=true);

    int32_t     GetLcdInactiveBright();
    void        SetLcdInactiveBright(int32_t val, bool bAutoSync=true);

    int32_t     GetLampRunningTime();  // not used function
    void        SetLampRunningTime(int32_t val, bool bAutoSync=true);  // not used function

    int32_t     GetLampWarningTime();
    void        SetLampWarningTime(int32_t val, bool bAutoSync=true);

    double*     GetAiCorrection4ma();
    void        SetAiCorrection4ma(double array[dwtype::AI_CH_MAX], bool bAutoSync=true);

    double*     GetAiCorrection20ma();
    void        SetAiCorrection20ma(double array[dwtype::AI_CH_MAX], bool bAutoSync=true);

    double*     GetAoCorrection4ma();
    void        SetAoCorrection4ma(double array[dwtype::AO_CH_MAX], bool bAutoSync=true);

    double*     GetAoCorrection20ma();
    void        SetAoCorrection20ma(double array[dwtype::AO_CH_MAX], bool bAutoSync=true);

    int32_t     GetAnalogOutDuration();
    void        SetAnalogOutDuration(int32_t val, bool bAutoSync=true);

    double*     GetDropRange();
    void        SetDropRange(double array[dwtype::GAS_TYPE_MAX], bool bAutoSync=true);

private:
    string           m_strConfigVersion;
    string           m_strModel;
    int32_t          m_nMajorVer;
    int32_t          m_nMinorVer;
    string           m_strSerialNum;
    int32_t          m_nGasUnit;         // PPM(0), MG(1)
    int32_t          m_nResponseTime;    // default value: 30
    double           m_fMeasuringLength; // unit of measuring length: millimeters (mm)
    bool             m_bUseRefSigCorrection;
    double           m_fBaseRefSig;
    uint32_t         m_nDataLoggingInterval;
    uint32_t         m_nDataRetentionPeriod;
    bool             m_bUseExtMediaLog;

    bool             m_bUseProbePurgeSig;

    int32_t			 m_nUseNox;          // not use(0), use(1)
    int32_t          m_nUseCalWater;     // not use(0), use(1)
    double           m_fCalWaterPercent;
    int32_t          m_nUseSmoothingFilter[dwtype::GAS_TYPE_MAX];   // not use(0), use(1)
    int32_t          m_nUserCalO2;    // not use(0), use(1)
    double           m_fCalO2Standard;
    double           m_fCalO2Measurement;
    double           m_fH2OCorrectionXw;
    double           m_fO2CorrectionOs;
    double           m_fO2CorrectionOa;
    int32_t          m_nLcdInactiveTime; // Minute
    int32_t          m_nLcdInactiveBright; // Percentage
    int32_t          m_nLampRunningTime;
    int32_t          m_nLampWarningTime;
    double           m_fAiCorrection4ma[dwtype::AO_CH_MAX];
    double           m_fAiCorrection20ma[dwtype::AO_CH_MAX];
    double           m_fAoCorrection4ma[dwtype::AO_CH_MAX];
    double           m_fAoCorrection20ma[dwtype::AO_CH_MAX];
    int32_t          m_AnalogOutDuration;
    double           m_fDropRange[dwtype::GAS_TYPE_MAX];

private:
    std::mutex       m_mLock;
};

#endif // EQUIP_ELEMENT_H
