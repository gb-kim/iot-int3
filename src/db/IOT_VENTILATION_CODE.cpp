#include "IOT_VENTILATION_CODE.h"

IOT_VENTILATION_CODE::IOT_VENTILATION_CODE(QObject *parent) : QObject(parent)
{
    createDefaultVentilationCode();
}

void IOT_VENTILATION_CODE::createDefaultVentilationCode()
{
    m_qMap.clear();
    // m_qMap.insert("F00","오염물질 방지시설 이송을 위한 송풍기(ID Fan)");
    // m_qMap.insert("F01","오염물질 방지시설 이송을 위한 송풍기(FD Fan)");
    // m_qMap.insert("F80","습식설비 (물분사)");
    m_qMap.insert("F00","ID Fan");
    m_qMap.insert("F01","FD Fan");
    m_qMap.insert("F80","습식설비");
}

QMap<QString, QString> IOT_VENTILATION_CODE::getDefaultVentilationCode()
{
    return m_qMap;
}
