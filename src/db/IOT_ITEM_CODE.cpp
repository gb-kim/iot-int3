#include "IOT_ITEM_CODE.h"

IOT_ITEM_CODE::IOT_ITEM_CODE(QObject *parent) : QObject(parent)
{
    createDefaultItemCode();
}

void IOT_ITEM_CODE::createDefaultItemCode()
{
    m_qMap.clear();
    m_qMap.insert("A","전류(대표)");
    m_qMap.insert("D","차압");
    m_qMap.insert("T","온도");
    m_qMap.insert("H","pH");
    m_qMap.insert("a","전류2번");
    m_qMap.insert("b","전류(교대1)");
    m_qMap.insert("c","전류(교대2)");
    m_qMap.insert("e","전류(교대3)");
    m_qMap.insert("f","전류(교대4)");
    m_qMap.insert("d","차압2번");
    m_qMap.insert("t","온도2번");
    m_qMap.insert("h","pH2번");
}

QMap<QString, QString> IOT_ITEM_CODE::getDefaultItemCode()
{
    return m_qMap;
}
