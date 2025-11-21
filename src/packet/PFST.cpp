#include "PFST.h"

PFST::PFST(PacketParser recvData)
{
    m_bIsSucc = false;
    char* data = recvData.getBodyData();
    string stack = recvData.getStack();
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();

    QString tmpFtdtTime;
    for(int i=0;i<4;i++)
        tmpFtdtTime = tmpFtdtTime + data[i];

    tmpFtdtTime = tmpFtdtTime.rightJustified(4, '0');

    for(int i=0;i<stackInfo.length();i++)
    {
        if(stackInfo.at(i).stackCode.toStdString() == stack)
            stackInfo[i].tfdtTime = tmpFtdtTime.trimmed();
    }

    CONFIG->setStackInfoToJson(stackInfo);
}
