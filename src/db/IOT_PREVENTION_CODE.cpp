#include "IOT_PREVENTION_CODE.h"

IOT_PREVENTION_CODE::IOT_PREVENTION_CODE(QObject *parent) : QObject(parent)
{
    createDefaultPreventionCode();
}

void IOT_PREVENTION_CODE::createDefaultPreventionCode()
{
    m_qMap.clear();
    // m_qMap.insert("P01","중력집진시설");
    // m_qMap.insert("P02","관성력집진시설");
    // m_qMap.insert("P03","원심력 집진시설");
    // m_qMap.insert("P04","세정 집진시설");
    // m_qMap.insert("P05","여과 집진시설");
    // m_qMap.insert("P06","전기 집진시설");
    // m_qMap.insert("P07","음파집진시설");
    // m_qMap.insert("P08","흡수에 의한 시설");
    // m_qMap.insert("P09","흡착에 의한 시설");
    // m_qMap.insert("P10","직접연소에 의한 시설");
    // m_qMap.insert("P11","촉매반응을 이용하는 시설");
    // m_qMap.insert("P12","응축에 의한 시설");
    // m_qMap.insert("P13","산화․환원에 의한 시설");
    // m_qMap.insert("P14","미생물을 이용한 처리시설 ");
    // m_qMap.insert("P15","연소조절에 의한 시설");
    // m_qMap.insert("P16","여과/흡착 시설");
    // m_qMap.insert("P17","흡수/흡착");
    // m_qMap.insert("P18","여과/원심력");
    // m_qMap.insert("P19","세정/전기");
    // m_qMap.insert("P20","세정/여과/흡착");
    // m_qMap.insert("P99","기타");
    m_qMap.insert("P01","중력집진시설");
    m_qMap.insert("P02","관성력집진시설");
    m_qMap.insert("P03","원심력 집진시설");
    m_qMap.insert("P04","세정 집진시설");
    m_qMap.insert("P05","여과 집진시설");
    m_qMap.insert("P06","전기 집진시설");
    m_qMap.insert("P07","음파집진시설");
    m_qMap.insert("P08","흡수에 의한 시설");
    m_qMap.insert("P09","흡착에 의한 시설");
    m_qMap.insert("P10","직접연소에 의한 시설");
    m_qMap.insert("P11","촉매반응 이용 시설");
    m_qMap.insert("P12","응축에 의한 시설");
    m_qMap.insert("P13","산화·환원에 의한 시설");
    m_qMap.insert("P14","미생물 이용 처리시설");
    m_qMap.insert("P15","연소조절에 의한 시설");
    m_qMap.insert("P16","여과/흡착 시설");
    m_qMap.insert("P17","흡수/흡착");
    m_qMap.insert("P18","여과/원심력");
    m_qMap.insert("P19","세정/전기");
    m_qMap.insert("P20","세정/여과/흡착");
    m_qMap.insert("P99","기타");
}

QMap<QString, QString> IOT_PREVENTION_CODE::getDefaultPreventionCode()
{
    return m_qMap;
}
