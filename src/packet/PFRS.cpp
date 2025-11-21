#include "PFRS.h"
#include "ConfigMngr.h"
#include "GlobalVariable.h"

PFRS::PFRS(PacketParser recvData)
{
    list<st_PFRS> pfrs = recvData.getPFRS();
    QString stackCode = QString::fromStdString(recvData.getStack());
    QList<st_item_info> itemInfo = CONFIG->getItemInfo();

    exportRecvData(pfrs);
    m_bIsSucc = checkExistDischargeCode(itemInfo, stackCode);
    if(!m_bIsSucc)
        return;

    m_bIsSucc = checkExistPreventCode(itemInfo, stackCode);
    if(!m_bIsSucc)
        return;

    changePFRSCode(itemInfo, stackCode);
}

bool PFRS::isSucc()
{
    return m_bIsSucc;
}

void PFRS::exportRecvData(list<st_PFRS> pfrs)
{
    list<st_PFRS>::iterator it = pfrs.begin();
    while(it != pfrs.end())
    {
        QString disCode;
        QString prevCode;
        for (int i = 0;i<(int)sizeof(it->dischargeCode); i++)
        {
            disCode = disCode + it->dischargeCode[i];
            prevCode = prevCode + it->preventionCode[i];
        }

        m_dischargeCode.append(disCode);
        m_preventionCode.append(prevCode);

        it++;
    }
}

bool PFRS::checkExistDischargeCode(QList<st_item_info> items, QString stackCode)
{
    bool ret = false;
    QStringList facilityList = m_dischargeCode;

    facilityList.removeDuplicates();

    if(m_dischargeCode.length() != facilityList.length())
        return ret;

    if(facilityList.length() != 0)
    {
        foreach(auto code, items)
        {
            if(stackCode == code.stack)
            {
                QString itemCode;
                itemCode.append(code.facCode);
                itemCode.append(code.facNumber);
                facilityList.removeAll(itemCode);
            }
        }

        if(facilityList.length() == 0)
            ret = true;
    }
    return ret;
}

bool PFRS::checkExistPreventCode(QList<st_item_info> items, QString stackCode)
{
    bool ret = false;
    QStringList facilityList = m_preventionCode;

    if(facilityList.length() != 0)
    {
        foreach(auto code, items)
        {
            if(stackCode == code.stack)
            {
                QString itemCode;
                itemCode.append(code.facCode);
                itemCode.append(code.facNumber);
                facilityList.removeAll(itemCode);
            }
        }

        if(facilityList.length() == 0)
            ret = true;
    }
    return ret;
}

void PFRS::changePFRSCode(QList<st_item_info>& items, QString stackCode)
{
    QStringList tmpList = m_dischargeCode;
    int len = m_dischargeCode.length();

    QString prevFacCode = "";

    for(int i=0;i<len;i++)
    {
        QString dischargeCode = m_dischargeCode.at(i);
        QString preventCode = m_preventionCode.at(i);

        for(int j=0;j<items.length();j++)
        {
            if(items[j].stack == stackCode)
            {
                QString facCode;
                facCode.append(items[j].facCode);
                facCode.append(items[j].facNumber);

                if((facCode == dischargeCode) && ((items[j].itemCode == "A")  || (items[j].drvMode == 1)))
                {
                    if(prevFacCode != dischargeCode)
                    {
                        items[j].repFacCode.clear();
                        prevFacCode = dischargeCode;
                    }
                    items[j].repFacCode.append(preventCode);
                }
            }
        }
    }

// 아래 코드가 더 실효성이 좋으나, 환경공단 검증자(유재진차장) 위의 코드와 같은 동작을 원함.
// 실제 운행중엔 아래 코드가 사용되도록 변경하는 것이 좋을 것 같음.
//    for(int i=0;i<items.length();i++)
//    {
//        if(!items[i].rep)
//        {
//            QString facCode;
//            facCode.append(items[i].facCode);
//            facCode.append(items[i].facNumber);

//            items[i].repFacCode.clear();

//            for(int j=0;j<m_dischargeCode.length();j++)
//            {
//                QString preventCode = m_preventionCode.at(j);
//                QString dischargeCode = m_dischargeCode.at(i);

//                if(preventCode == facCode)
//                    items[i].repFacCode.append(dischargeCode);
//            }
//        }
//    }

    CONFIG->setItemInfoToJson(items, true);
}
