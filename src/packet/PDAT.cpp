#include "PDAT.h"
#include<iostream>
#include "GlobalVariable.h"

PDAT::PDAT(PacketParser recvData)
{
    st_PDAT sendType = recvData.getPDAT();
    QString stackCode = QString::fromStdString(recvData.getStack());
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
    for(int i=0;i<stackInfo.length();i++)
    {
        if(stackInfo.at(i).stackCode == stackCode)
        {
            stackInfo[i].sendType = static_cast<int>(sendType.sendType);
            stackInfo[i].sendType -= '0';
            break;
            qDebug() << Q_FUNC_INFO << __LINE__ << stackInfo[i].sendType << sendType.sendType;
        }
    }

    CONFIG->setStackInfoToJson(stackInfo);
}
