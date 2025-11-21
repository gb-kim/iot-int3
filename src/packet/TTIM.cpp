#include "TTIM.h"

TTIM::TTIM()
{
    m_qMap.clear();
    st_system_info sysInfo = CONFIG->getSystemInfo();
    st_stack_info stackInfo = CONFIG->getStackInfo(0);

    QByteArray data;

    if(stackInfo.stackCode != "")
    {
        data.append("TTIM");
        data.append(sysInfo.companyCode);
        data.append(stackInfo.stackCode);
        data.append("  20");

        unsigned short chkSum = dutil::getCRC16(data.data(), data.length());
        data.append((chkSum & 0xFFFF) >> 8);
        data.append(chkSum & 0x00FF);

        m_qMap.insert(-1, data);
    }
}

QMap<int, QByteArray> TTIM::getSendMapData()
{
    return m_qMap;
}
