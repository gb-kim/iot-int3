#include "TFCR.h"
#include "ConfigMngr.h"
#include "GlobalVariable.h"

TFCR::TFCR(QString stackCode)
{
    if(stackCode != "")
    {
        st_system_info sysInfo = CONFIG->getSystemInfo();
        QList<st_item_info> itemInfo = CONFIG->getItemInfoAlt(stackCode);

        QByteArray headerData;
        QByteArray bodyData;

        headerData.append("TFCR");
        headerData.append(sysInfo.companyCode);
        headerData.append(stackCode);

        int itemCount = 0;
        foreach (auto item, itemInfo)
        {
            if((item.rep) && (item.repFacCode != ""))
            {
                itemCount++;
                bodyData.append(item.facCode);
                bodyData.append(item.facNumber);
                bodyData.append(item.repFacCode);
            }
        }

        bodyData.push_front(QString::number(itemCount).rightJustified(2, ' ').toUtf8());

        int totalLen = headerData.length() + bodyData.length()
                        + dwtype::E_TOTAL_LEN + dwtype::E_TAIL_LEN;

        headerData.append(QString::number(totalLen).rightJustified(4, ' '));

        QByteArray data;
        data.append(headerData);
        data.append(bodyData);

        unsigned short chkSum = dutil::getCRC16(data.data(), data.length());
        data.append((chkSum & 0xFFFF) >> 8);
        data.append(chkSum & 0x00FF);
        m_qMap.insert(-1, data);
    }

    GVAR->clearRemoteStack();
}

QMap<int, QByteArray> TFCR::getSendMapData()
{
    return m_qMap;
}
