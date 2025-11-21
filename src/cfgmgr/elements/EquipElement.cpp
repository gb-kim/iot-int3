#include <iostream>
#include "EquipElement.h"
#include "CfgMgr.h"

const char* EquipElement::NAME                     = "equip";

const char* EquipElement::KEY_CONFIG_VERSION       = "config_version";
const char* EquipElement::KEY_MODEL_NAME           = "model_name";
const char* EquipElement::KEY_MAJOR_VER            = "major_ver";
const char* EquipElement::KEY_MINOR_VER            = "minor_ver";
const char* EquipElement::KEY_SERIAL_NUM           = "serial_num";

const char* EquipElement::KEY_GAS_UNIT             = "gas_unit";
const char* EquipElement::KEY_RESPONSE_TIME        = "response_time";
const char* EquipElement::KEY_MEASURING_LENGTH     = "measuring_length";
const char* EquipElement::KEY_USE_REF_SIG_CORRECTION     = "use_ref_sig_correction";
const char* EquipElement::KEY_BASE_REF_SIG               = "base_ref_sig";
const char* EquipElement::KEY_DATA_LOGGING_INTERVAL      = "data_logging_interval";
const char* EquipElement::KEY_DATA_RETENTION_PERIOD      = "data_retention_period";
const char* EquipElement::KEY_USE_EXT_MEDIA_LOG          = "use_ext_media_log";

const char* EquipElement::KEY_USE_PROBE_PURGE_SIG        = "use_probe_purge_sig";

const char* EquipElement::KEY_USE_NOX                    = "use_nox";
const char* EquipElement::KEY_USE_CALIBRATION_WATER      = "use_calibration_water";
const char* EquipElement::KEY_CALBRATION_WATER_PERCENT   = "calibration_water_percent";
const char* EquipElement::KEY_USE_SMOOTHING_FILTER       = "use_smoothing_filter";
const char* EquipElement::KEY_USE_CALIBRATION_O2         = "use_calibration_o2";
const char* EquipElement::KEY_CALIBRATION_O2_STANDARD    = "calibration_o2_standard";
const char* EquipElement::KEY_CALIBRATION_O2_MEASUREMENT = "calibration_o2_measurement";
const char* EquipElement::KEY_H2O_CORRECTION_XW          = "h2o_correction_xw";
const char* EquipElement::KEY_O2_CORRECTION_OS     = "o2_correction_os";
const char* EquipElement::KEY_O2_CORRECTION_OA     = "o2_correction_oa";
const char* EquipElement::KEY_LCD_INACTIVE_TIME    = "lcd_inactive_time";
const char* EquipElement::KEY_LCD_INACTIVE_BRIGHT  = "lcd_inactive_bright";
const char* EquipElement::KEY_LAMP_RUNNING_TIME    = "lamp_running_time";
const char* EquipElement::KEY_LAMP_WARNING_TIME    = "lamp_warning_time";
const char* EquipElement::KEY_AI_CORRECTION_4MA    = "ai_correction_4ma";
const char* EquipElement::KEY_AI_CORRECTION_20MA   = "ai_correction_20ma";
const char* EquipElement::KEY_AO_CORRECTION_4MA    = "ao_correction_4ma";
const char* EquipElement::KEY_AO_CORRECTION_20MA   = "ao_correction_20ma";
const char* EquipElement::KEY_ANALOG_OUT_DURATION  = "analog_out_druation";
const char* EquipElement::KEY_DROP_RANGE           = "drop_range";

EquipElement::EquipElement(Document& doc) : Element(doc) //: m_docRef(doc)
{
    // initialize config variables (default values)
    m_strConfigVersion = "1.0.0";
    m_strModel         = "DSM-XG";
    m_nMajorVer        = 1;
    m_nMinorVer        = 1;
    m_strSerialNum     = "0000";
    m_nGasUnit         = dwtype::PPM;  // PPM(default) or MG
    m_nResponseTime    = 30;   // default value: 30
    m_fMeasuringLength = 500;  // unit of measuring length: millimeters (mm)

    m_bUseRefSigCorrection = false;
    m_fBaseRefSig          = 20000.0;

    m_nDataLoggingInterval = 10;  // default interval: 10 sec
    m_nDataRetentionPeriod = 30;  // default period: 30 days
    m_bUseExtMediaLog      = false;

    m_bUseProbePurgeSig = false;

    m_nUseNox		   = 0;   // not use(0), use(1)
    m_nUseCalWater     = 0;   // not use(0), use(1)
    m_fCalWaterPercent = 0.0;

    for (int i = 0; i < dwtype::GAS_TYPE_MAX; i++)
        m_nUseSmoothingFilter[i] = 0;   // not use(0), use(1)

    m_nUserCalO2 =  0;   // not use(0), use(1)
    m_fCalO2Standard = 0.0;
    m_fCalO2Measurement = 0.0;

    m_fH2OCorrectionXw = 0.0;
    m_fO2CorrectionOs = 0.0;
    m_fO2CorrectionOa = 0.0;

    m_nLcdInactiveTime = 10; // Minute
    m_nLcdInactiveBright = 20; // Percentage

    m_nLampRunningTime = 365;
    m_nLampWarningTime = 500;

    for (int i=0; i < dwtype::AI_CH_MAX; i++)
    {
        m_fAiCorrection4ma[i]  = 4.0;
        m_fAiCorrection20ma[i] = 20.0;
    }

    for (int i=0; i < dwtype::AO_CH_MAX; i++)
    {
        m_fAoCorrection4ma[i]  = 4.0;
        m_fAoCorrection20ma[i] = 20.0;
    }

    m_AnalogOutDuration = 4;
    for (int i = 0; i < dwtype::GAS_TYPE_MAX; i++)
    {
        m_fDropRange[i] = 0.0;
    }

    FromJSON();
}

EquipElement::~EquipElement()
{
}

void EquipElement::FromJSON()
{
    if (m_docRef.HasMember(NAME) == false)
    {
        // add empty element
        Value v;
        v.SetObject();
        m_docRef.AddMember(StringRef(NAME, strlen(NAME)), v, m_docRef.GetAllocator());
        return;
    }

    Value& element = m_docRef[NAME];
    FromJsonString(m_strConfigVersion,    element, KEY_CONFIG_VERSION);
    FromJsonString(m_strModel,            element, KEY_MODEL_NAME);
    FromJsonValue(m_nMajorVer,            element, KEY_MAJOR_VER);
    FromJsonValue(m_nMinorVer,            element, KEY_MINOR_VER);
    FromJsonString(m_strSerialNum,        element, KEY_SERIAL_NUM);
    FromJsonValue(m_nGasUnit,             element, KEY_GAS_UNIT);
    FromJsonValue(m_nResponseTime,        element, KEY_RESPONSE_TIME);
    FromJsonValue(m_fMeasuringLength,     element, KEY_MEASURING_LENGTH);
    FromJsonValue(m_bUseRefSigCorrection, element, KEY_USE_REF_SIG_CORRECTION);
    FromJsonValue(m_fBaseRefSig,          element, KEY_BASE_REF_SIG);
    FromJsonValue(m_nDataLoggingInterval, element, KEY_DATA_LOGGING_INTERVAL);
    FromJsonValue(m_nDataRetentionPeriod, element, KEY_DATA_RETENTION_PERIOD);
    FromJsonValue(m_bUseExtMediaLog,      element, KEY_USE_EXT_MEDIA_LOG);

    FromJsonValue(m_bUseProbePurgeSig,    element, KEY_USE_PROBE_PURGE_SIG);

    FromJsonValue(m_nUseNox,              element, KEY_USE_NOX);
    FromJsonValue(m_nUseCalWater,         element, KEY_USE_CALIBRATION_WATER);
    FromJsonValue(m_fCalWaterPercent,     element, KEY_CALBRATION_WATER_PERCENT);
    FromJsonValueArray(m_nUseSmoothingFilter, dwtype::GAS_TYPE_MAX,  element, KEY_USE_SMOOTHING_FILTER);
    FromJsonValue(m_nUserCalO2,         element, KEY_USE_CALIBRATION_O2);
    FromJsonValue(m_fCalO2Standard,     element, KEY_CALIBRATION_O2_STANDARD);
    FromJsonValue(m_fCalO2Measurement,  element, KEY_CALIBRATION_O2_MEASUREMENT);
    FromJsonValue(m_fH2OCorrectionXw,   element, KEY_H2O_CORRECTION_XW);
    FromJsonValue(m_fO2CorrectionOs,    element, KEY_O2_CORRECTION_OS);
    FromJsonValue(m_fO2CorrectionOa,    element, KEY_O2_CORRECTION_OA);
    FromJsonValue(m_nLcdInactiveTime,   element, KEY_LCD_INACTIVE_TIME);
    FromJsonValue(m_nLcdInactiveBright, element, KEY_LCD_INACTIVE_BRIGHT);
    FromJsonValue(m_nLampRunningTime,   element, KEY_LAMP_RUNNING_TIME);
    FromJsonValue(m_nLampWarningTime,   element, KEY_LAMP_WARNING_TIME);
    FromJsonValueArray(m_fAiCorrection4ma,  dwtype::AI_CH_MAX, element, KEY_AI_CORRECTION_4MA);
    FromJsonValueArray(m_fAiCorrection20ma, dwtype::AI_CH_MAX, element, KEY_AI_CORRECTION_20MA);
    FromJsonValueArray(m_fAoCorrection4ma,  dwtype::AO_CH_MAX, element, KEY_AO_CORRECTION_4MA);
    FromJsonValueArray(m_fAoCorrection20ma, dwtype::AO_CH_MAX, element, KEY_AO_CORRECTION_20MA);
    FromJsonValue(m_AnalogOutDuration,  element, KEY_ANALOG_OUT_DURATION);
    FromJsonValueArray(m_fDropRange, dwtype::GAS_TYPE_MAX, element, KEY_DROP_RANGE);
}

Value& EquipElement::ToJSON()
{
    Value&  element = m_docRef[NAME];
    ToJsonString(m_strConfigVersion,    element, KEY_CONFIG_VERSION);
    ToJsonString(m_strModel,            element, KEY_MODEL_NAME);
    ToJsonValue(m_nMajorVer,            element, KEY_MAJOR_VER);
    ToJsonValue(m_nMinorVer,            element, KEY_MINOR_VER);
    ToJsonString(m_strSerialNum,        element, KEY_SERIAL_NUM);
    ToJsonValue(m_nGasUnit,             element, KEY_GAS_UNIT);
    ToJsonValue(m_nResponseTime,        element, KEY_RESPONSE_TIME);
    ToJsonValue(m_fMeasuringLength,     element, KEY_MEASURING_LENGTH);
    ToJsonValue(m_bUseRefSigCorrection, element, KEY_USE_REF_SIG_CORRECTION);
    ToJsonValue(m_fBaseRefSig,          element, KEY_BASE_REF_SIG);
    ToJsonValue(m_nDataLoggingInterval, element, KEY_DATA_LOGGING_INTERVAL);
    ToJsonValue(m_nDataRetentionPeriod, element, KEY_DATA_RETENTION_PERIOD);
    ToJsonValue(m_bUseExtMediaLog,      element, KEY_USE_EXT_MEDIA_LOG);

    ToJsonValue(m_bUseProbePurgeSig,    element, KEY_USE_PROBE_PURGE_SIG);

    ToJsonValue(m_nUseNox,              element, KEY_USE_NOX);
    ToJsonValue(m_nUseCalWater,         element, KEY_USE_CALIBRATION_WATER);
    ToJsonValue(m_fCalWaterPercent,     element, KEY_CALBRATION_WATER_PERCENT);
    ToJsonValueArray(m_nUseSmoothingFilter, dwtype::GAS_TYPE_MAX, element, KEY_USE_SMOOTHING_FILTER);
    ToJsonValue(m_nUserCalO2,         element, KEY_USE_CALIBRATION_O2);
    ToJsonValue(m_fCalO2Standard,     element, KEY_CALIBRATION_O2_STANDARD);
    ToJsonValue(m_fCalO2Measurement,  element, KEY_CALIBRATION_O2_MEASUREMENT);
    ToJsonValue(m_fH2OCorrectionXw,   element, KEY_H2O_CORRECTION_XW);
    ToJsonValue(m_fO2CorrectionOs,    element, KEY_O2_CORRECTION_OS);
    ToJsonValue(m_fO2CorrectionOa,    element, KEY_O2_CORRECTION_OA);
    ToJsonValue(m_nLcdInactiveTime,   element, KEY_LCD_INACTIVE_TIME);
    ToJsonValue(m_nLcdInactiveBright, element, KEY_LCD_INACTIVE_BRIGHT);
    ToJsonValue(m_nLampRunningTime,   element, KEY_LAMP_RUNNING_TIME);
    ToJsonValue(m_nLampWarningTime,   element, KEY_LAMP_WARNING_TIME);
    ToJsonValueArray(m_fAiCorrection4ma,  dwtype::AI_CH_MAX, element, KEY_AI_CORRECTION_4MA);
    ToJsonValueArray(m_fAiCorrection20ma, dwtype::AI_CH_MAX, element, KEY_AI_CORRECTION_20MA);
    ToJsonValueArray(m_fAoCorrection4ma,  dwtype::AO_CH_MAX, element, KEY_AO_CORRECTION_4MA);
    ToJsonValueArray(m_fAoCorrection20ma, dwtype::AO_CH_MAX, element, KEY_AO_CORRECTION_20MA);
    ToJsonValue(m_AnalogOutDuration,  element, KEY_ANALOG_OUT_DURATION);
    ToJsonValueArray(m_fDropRange, dwtype::GAS_TYPE_MAX, element, KEY_DROP_RANGE);

    return element;
}

string EquipElement::GetConfigVersion()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_strConfigVersion;
}
void EquipElement::SetConfigVersion(string val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_strConfigVersion = val;
    if (bAutoSync) CFG_SAVE();
}

string EquipElement::GetModel()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_strModel;
}
void EquipElement::SetModel(string model, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_strModel = model;
    if (bAutoSync) CFG_SAVE();
}
	
int32_t EquipElement::GetMajorVer()              
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nMajorVer;
}
void EquipElement::SetMajorVer(int32_t ver, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nMajorVer = ver;
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetMinorVer()              
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nMinorVer;
}
void EquipElement::SetMinorVer(int32_t ver, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nMinorVer = ver;
    if (bAutoSync) CFG_SAVE();
}

string EquipElement::GetSerialNum()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_strSerialNum;
}
void EquipElement::SetSerialNum(string val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_strSerialNum = val;
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetGasUnit()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nGasUnit;
}
void EquipElement::SetGasUnit(int32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nGasUnit = val;
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetResponseTime()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nResponseTime;
}
void EquipElement::SetResponseTime(int32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nResponseTime = val;
    if (bAutoSync) CFG_SAVE();
}

double EquipElement::GetMeasuringLength()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fMeasuringLength;
}
void EquipElement::SetMeasuringLength(double val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_fMeasuringLength = val;
    if (bAutoSync) CFG_SAVE();
}

bool EquipElement::GetUseRefSigCorrection()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_bUseRefSigCorrection;
}
void EquipElement::SetUseRefSigCorrection(bool val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_bUseRefSigCorrection = val;
    if (bAutoSync) CFG_SAVE();
}

double EquipElement::GetBaseRefSig()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fBaseRefSig;
}
void EquipElement::SetBaseRefSig(double val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_fBaseRefSig = val;
    if (bAutoSync) CFG_SAVE();
}

uint32_t EquipElement::GetDataLoggingInterval()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nDataLoggingInterval;
}
void EquipElement::SetDataLoggingInterval(uint32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nDataLoggingInterval = val;
    if (bAutoSync) CFG_SAVE();
}

uint32_t EquipElement::GetDataRetentionPeriod()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nDataRetentionPeriod;
}
void EquipElement::SetDataRetentionPeriod(uint32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nDataRetentionPeriod = val;
    if (bAutoSync) CFG_SAVE();
}

bool EquipElement::GetUseExtMediaLog()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_bUseExtMediaLog;
}
void EquipElement::SetUseExtMediaLog(bool val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_bUseExtMediaLog = val;
    if (bAutoSync) CFG_SAVE();
}

bool EquipElement::GetUseProbePurgeSig()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_bUseProbePurgeSig;
}
void EquipElement::SetUseProbePurgeSig(bool val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_bUseProbePurgeSig = val;
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetUseNox()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nUseNox;
}
void EquipElement::SetUseNox(int32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nUseNox = val;
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetUseCalWater()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nUseCalWater;
}
void EquipElement::SetUseCalWater(int32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nUseCalWater = val;
    if (bAutoSync) CFG_SAVE();
}

double EquipElement::GetCalWaterPercent()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fCalWaterPercent;
}
void EquipElement::SetCalWaterPercent(double val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_fCalWaterPercent = val;
    if (bAutoSync) CFG_SAVE();
}

int32_t* EquipElement::GetUseSmoothingFilter()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nUseSmoothingFilter;
}
void EquipElement::SetUseSmoothingFilter(int32_t array[dwtype::GAS_TYPE_MAX], bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    memcpy(&m_nUseSmoothingFilter, array, sizeof(m_nUseSmoothingFilter));
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetUseCalO2()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nUserCalO2;
}
void EquipElement::SetUseCalO2(int32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nUserCalO2 = val;
    if (bAutoSync) CFG_SAVE();
}

double EquipElement::GetCalO2Standard()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fCalO2Standard;
}
void EquipElement::SetCalO2Standard(double val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_fCalO2Standard = val;
    if (bAutoSync) CFG_SAVE();
}

double EquipElement::GetCalO2Measurement()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fCalO2Measurement;
}
void EquipElement::SetCalO2Measurement(double val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_fCalO2Measurement = val;
    if (bAutoSync) CFG_SAVE();
}

double EquipElement::GetH2OCorrectionXw()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fH2OCorrectionXw;
}
void EquipElement::SetH2OCorrectionXw(double val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_fH2OCorrectionXw = val;
    if (bAutoSync) CFG_SAVE();
}

double EquipElement::GetO2CorrectionOs()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fO2CorrectionOs;
}
void EquipElement::SetO2CorrectionOs(double val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_fO2CorrectionOs = val;
    if (bAutoSync) CFG_SAVE();
}

double EquipElement::GetO2CorrectionOa()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fO2CorrectionOa;
}
void EquipElement::SetO2CorrectionOa(double val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_fO2CorrectionOa = val;
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetLcdInactiveTime()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nLcdInactiveTime;
}
void EquipElement::SetLcdInactiveTime(int32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nLcdInactiveTime = val;
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetLcdInactiveBright()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nLcdInactiveBright;
}
void EquipElement::SetLcdInactiveBright(int32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nLcdInactiveBright = val;
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetLampRunningTime()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nLampRunningTime;
}
void EquipElement::SetLampRunningTime(int32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nLampRunningTime = val;
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetLampWarningTime()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_nLampWarningTime;
}
void EquipElement::SetLampWarningTime(int32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_nLampWarningTime = val;
    if (bAutoSync) CFG_SAVE();
}

double* EquipElement::GetAiCorrection4ma()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fAiCorrection4ma;
}
void EquipElement::SetAiCorrection4ma(double array[dwtype::AI_CH_MAX], bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    memcpy(&m_fAiCorrection4ma, array, sizeof(m_fAiCorrection4ma));
    if (bAutoSync) CFG_SAVE();
}

double* EquipElement::GetAiCorrection20ma()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fAiCorrection20ma;
}
void EquipElement::SetAiCorrection20ma(double array[dwtype::AI_CH_MAX], bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    memcpy(&m_fAiCorrection20ma, array, sizeof(m_fAiCorrection20ma));
    if (bAutoSync) CFG_SAVE();
}

double* EquipElement::GetAoCorrection4ma()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fAoCorrection4ma;
}
void EquipElement::SetAoCorrection4ma(double array[dwtype::AO_CH_MAX], bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    memcpy(&m_fAoCorrection4ma, array, sizeof(m_fAoCorrection4ma));
    if (bAutoSync) CFG_SAVE();
}

double* EquipElement::GetAoCorrection20ma()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fAoCorrection20ma;
}
void EquipElement::SetAoCorrection20ma(double array[dwtype::AO_CH_MAX], bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    memcpy(&m_fAoCorrection20ma, array, sizeof(m_fAoCorrection20ma));
    if (bAutoSync) CFG_SAVE();
}

int32_t EquipElement::GetAnalogOutDuration()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_AnalogOutDuration;
}
void EquipElement::SetAnalogOutDuration(int32_t val, bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    m_AnalogOutDuration = val;
    if (bAutoSync) CFG_SAVE();
}

double* EquipElement::GetDropRange()
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    return m_fDropRange;
}
void EquipElement::SetDropRange(double array[dwtype::GAS_TYPE_MAX], bool bAutoSync)
{
    std::lock_guard<std::mutex>  lg(m_mLock);
    memcpy(&m_fDropRange, array, sizeof(m_fDropRange));
    if (bAutoSync) CFG_SAVE();
}
