#include "PODT.h"
#include <iostream>
#include "GlobalVariable.h"

PODT::PODT(PacketParser recvData)
{
    st_PODT podt = recvData.getPODT();
    QString stackCode = QString::fromStdString(recvData.getStack());
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
    char tmpDs[3];
    memset(tmpDs, 0x00, sizeof(tmpDs));
    memcpy(tmpDs, podt.disWaitTime, sizeof (tmpDs));

    char tmpPv[3];
    memset(tmpPv, 0x00, sizeof(tmpPv));
    memcpy(tmpPv, podt.prevWaitTime, sizeof (tmpPv));

    for(int i=0;i<stackInfo.length();i++)
    {
        if(stackInfo.at(i).stackCode == stackCode)
        {
            stackInfo[i].disWaitTime = stoi(tmpDs);
            stackInfo[i].prevWaitTime = stoi(tmpPv);
            qDebug() << Q_FUNC_INFO << __LINE__ << stackInfo[i].disWaitTime << stackInfo[i].prevWaitTime;
            break;
        }
    }

    CONFIG->setStackInfoToJson(stackInfo);
}
