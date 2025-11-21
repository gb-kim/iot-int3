#include "PAST.h"
#include "ConfigMngr.h"
#include "GlobalVariable.h"

PAST::PAST(PacketParser recvData)
{
    m_bIsSucc = false;

    list<st_PAST> past = recvData.getPAST();
    QString stackCode = QString::fromStdString(recvData.getStack());
    QList<st_item_info> itemInfo = CONFIG->getItemInfo();

    list<st_PAST>::iterator it = past.begin();
    while(it != past.end())
    {
        for(int i=0;i<itemInfo.length();i++)
        {
            QString changeItemCode = QString("%1%2").arg(QString(it->facCode).left(5)).arg(QString(it->itemCode));

            if(itemInfo.at(i).stack == stackCode)
            {
                QString curItemCode = QString("%1%2%3").arg(itemInfo[i].facCode).arg(itemInfo[i].facNumber).arg(itemInfo[i].itemCode);

                qDebug() << Q_FUNC_INFO << __LINE__ << changeItemCode << curItemCode;

                if(changeItemCode == curItemCode)
                {
                    itemInfo[i].outMin = it->min;
                    itemInfo[i].outMax = it->max;
                    itemInfo[i].stdMin = it->stdMin;
                    m_bIsSucc = true;
                }
            }
        }
        it++;
    }

    CONFIG->setItemInfoToJson(itemInfo, true);
}

bool PAST::isSucc()
{
    return m_bIsSucc;
}

