#include "PFCC.h"
#include "ConfigMngr.h"
#include "GlobalVariable.h"

PFCC::PFCC(PacketParser recvData)
{
    st_PFCC pfcc = recvData.getPFCC();
    QString stackCode = QString::fromStdString(recvData.getStack());
    QString strPrevFacCode = QString(pfcc.prevFacCode).left(5);
    QString strSetFacCode = QString(pfcc.setFacCode).left(5);

    //    for (int i = 0;i<(int)sizeof(pfcc.prevFacCode); i++)
    //    {
    //        strPrevFacCode = strPrevFacCode + pfcc.prevFacCode[i];
    //        strSetFacCode = strSetFacCode + pfcc.setFacCode[i];
    //    }

    m_bIsSucc = false;

    // 대리점 실수 방어코드 추가.
    if((strPrevFacCode.at(0) == "E" || strPrevFacCode.at(0) == "P" || strPrevFacCode.at(0) == "F")
            && (strSetFacCode.at(0) == "E" || strSetFacCode.at(0) == "P" || strSetFacCode.at(0) == "F"))
    {

        QList<st_item_info> itemInfo = CONFIG->getItemInfo();
        for(int i=0;i<itemInfo.length();i++)
        {
            if(stackCode == itemInfo.at(i).stack)
            {
                if((itemInfo[i].facCode == strPrevFacCode.left(3))
                        && (itemInfo[i].facNumber == strPrevFacCode.right(2)))
                {
                    itemInfo[i].facCode = strSetFacCode.left(3);
                    itemInfo[i].facNumber = strSetFacCode.right(2);
                    m_bIsSucc = true;
                }

                if(itemInfo[i].repFacCode == strPrevFacCode)
                    itemInfo[i].repFacCode = strSetFacCode;
            }
        }

        if(m_bIsSucc)
        {
            CONFIG->setItemInfoToJson(itemInfo, true);
        }
    }
}

bool PFCC::isSucc()
{
    return m_bIsSucc;
}
