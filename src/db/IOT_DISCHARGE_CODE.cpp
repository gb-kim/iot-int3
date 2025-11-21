#include "IOT_DISCHARGE_CODE.h"

IOT_DISCHARGE_CODE::IOT_DISCHARGE_CODE(QObject *parent) : QObject(parent)
{
    createDefaultDischargeCode();
}

void IOT_DISCHARGE_CODE::createDefaultDischargeCode()
{
    m_qMap.clear();
    // m_qMap.insert("E01","섬유제품 제조시설");
    // m_qMap.insert("E02","가죽·모피가공시설 및 모피제품·신발 제조시설");
    // m_qMap.insert("E03","펄프, 종이 및 판지 제조시설");
    // m_qMap.insert("E04","기타 종이 및 판지 제품 제조시설");
    // m_qMap.insert("E05","인쇄 및 각종 기록 매체 제조(복제)시설");
    // m_qMap.insert("E06","코크스 제조시설 및 관련제품 저장시설");
    // m_qMap.insert("E07","석유 정제품 제조시설 및 관련 제품 저장시설");
    // m_qMap.insert("E08","기초유기화합물 제조시설 ");
    // m_qMap.insert("E09","가스 제조시설");
    // m_qMap.insert("E10","기초무기화합물 제조시설 ");
    // m_qMap.insert("E11","무기안료 기타 금속산화물 제조시설");
    // m_qMap.insert("E12","합성염료, 유연제 및 기타 착색제 제조시설");
    // m_qMap.insert("E13","비료 및 질소화합물 제조시설");
    // m_qMap.insert("E14","의료용 물질 및 의약품 제조시설");
    // m_qMap.insert("E15","그 밖의 화학제품 제조시설");
    // m_qMap.insert("E16","탄화시설");
    // m_qMap.insert("E17","화학섬유 제조시설");
    // m_qMap.insert("E18","고무 및 고무제품 제조시설");
    // m_qMap.insert("E19","합성고무 및 플라스틱물질 제조시설");
    // m_qMap.insert("E20","플라스틱제품 제조시설");
    // m_qMap.insert("E21","비금속광물제품 제조시설");
    // m_qMap.insert("E22","1차 철강 제조시설");
    // m_qMap.insert("E23","1차 비철금속 제조시설");
    // m_qMap.insert("E24","금속가공제품·기계·기기·장비·운송장비·가구 제조시설 ");
    // m_qMap.insert("E25","자동차 부품 제조시설");
    // m_qMap.insert("E26","컴퓨터·영상·음향·통신장비 및 전기장비 제조시설");
    // m_qMap.insert("E27","전자부품 제조시설(반도체 제조시설 제외)");
    // m_qMap.insert("E28","반도체 제조시설");
    // m_qMap.insert("E29","발전시설(수력, 원자력 발전시설 제외)");
    // m_qMap.insert("E30","폐수·폐기물·폐가스소각시설·동물장묘시설(소각보일러 포함)");
    // m_qMap.insert("E31","폐수·폐기물 처리시설");
    // m_qMap.insert("E32","보일러·흡수식 냉·온수기");
    // m_qMap.insert("E33","고형연료·기타 연료 제품 제조·사용시설 및 관련 시설");
    // m_qMap.insert("E34","화장로 시설");
    // m_qMap.insert("E35","도장시설");
    // m_qMap.insert("E36","입자상물질 및 가스상물질 발생시설");
    // m_qMap.insert("E80","골재선별파쇄업 (습식파쇄시설)");
    // m_qMap.insert("E81","산림골재채취업 (습식파쇄시설)");
    // m_qMap.insert("E82","폐기물처리업 (습식파쇄시설)");
    // m_qMap.insert("E99","그 밖의 시설");
    m_qMap.insert("E01","섬유제품 제조");
    m_qMap.insert("E02","가죽·모피 가공/제조");
    m_qMap.insert("E03","펄프·종이·판지 제조");
    m_qMap.insert("E04","기타 종이·판지 제조");
    m_qMap.insert("E05","인쇄·기록 매체 제조");
    m_qMap.insert("E06","코크스 관련 제조/저장");
    m_qMap.insert("E07","석유 정제품 관련 제조/저장");
    m_qMap.insert("E08","기초유기화합물 제조");
    m_qMap.insert("E09","가스 제조");
    m_qMap.insert("E10","기초무기화합물 제조 ");
    m_qMap.insert("E11","무기안료·금속산화물 제조");
    m_qMap.insert("E12","합성염료 제조");
    m_qMap.insert("E13","비료·질소화합물 제조");
    m_qMap.insert("E14","의료물질·의약품 제조");
    m_qMap.insert("E15","그 외 화학제품 제조");
    m_qMap.insert("E16","탄화시설");
    m_qMap.insert("E17","화학섬유 제조");
    m_qMap.insert("E18","고무·고무제품 제조");
    m_qMap.insert("E19","합성고무·플라스틱물질 제조");
    m_qMap.insert("E20","플라스틱제품 제조");
    m_qMap.insert("E21","비금속광물제품 제조");
    m_qMap.insert("E22","1차 철강 제조");
    m_qMap.insert("E23","1차 비철금속 제조");
    m_qMap.insert("E24","금속가공제품·기계 제조");
    m_qMap.insert("E25","자동차 부품 제조");
    m_qMap.insert("E26","컴퓨터 등 전기장비 제조");
    m_qMap.insert("E27","전자부품 제조");
    m_qMap.insert("E28","반도체 제조");
    m_qMap.insert("E29","발전 시설(수력·원자력 제외)");
    m_qMap.insert("E30","폐수·폐기물·폐가스 소각");
    m_qMap.insert("E31","폐수·폐기물 처리");
    m_qMap.insert("E32","보일러·흡수식 냉온수기");
    m_qMap.insert("E33","연료제품 제조·사용");
    m_qMap.insert("E34","화장로 시설");
    m_qMap.insert("E35","도장 시설");
    m_qMap.insert("E36","입자상·가스상 물질 발생");
    m_qMap.insert("E80","골재선별파쇄업(습식파쇄)");
    m_qMap.insert("E81","산림골재채취업(습식파쇄)");
    m_qMap.insert("E82","폐기물 처리(습식파쇄)");
    m_qMap.insert("E99","그 밖의 시설");
}

QMap<QString, QString> IOT_DISCHARGE_CODE::getDefaultDischargeCode()
{
    return m_qMap;
}
