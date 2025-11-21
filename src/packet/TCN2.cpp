#include "TCN2.h"
#include "GlobalVariable.h"

TCN2::TCN2(QString stackCode)
{
    st_system_info sysInfo = CONFIG->getSystemInfo();
    QList<st_net_info> networks = CONFIG->getNetworkInfo();
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
    int idx = -1;

    if(stackCode != "")
    {
        foreach(auto stack, stackInfo)
        {
            if(stack.stackCode == stackCode)
            {
                m_qMap.insert(idx, createTCN2Data(sysInfo, stack, networks));
                break;
            }
        }
    }
    else
    {
        foreach(auto stack, stackInfo)
        {
            if(stack.stackCode != "")
                m_qMap.insert(idx--, createTCN2Data(sysInfo, stack, networks));
        }
    }

    GVAR->clearRemoteStack();
}

QMap<int, QByteArray> TCN2::getSendMapData()
{
    return m_qMap;
}

QByteArray TCN2::createTCN2Data(st_system_info sysInfo, st_stack_info stackInfo, QList<st_net_info> networks)
{
    QByteArray headerData = getHeaderData(sysInfo.companyCode, stackInfo.stackCode);
    QByteArray bodyData = getBodyData(sysInfo, stackInfo, networks);
    QByteArray itemData = getItemData(stackInfo.stackCode);

    int totalLen = headerData.length() + bodyData.length() + itemData.length()
                    + dwtype::E_TOTAL_LEN + dwtype::E_TAIL_LEN;

    headerData.append(QString::number(totalLen).rightJustified(4, ' '));

    QByteArray ret;
    ret.append(headerData);
    ret.append(bodyData);
    ret.append(itemData);

    unsigned short chkSum = dutil::getCRC16(ret.data(), ret.length());
    ret.append((chkSum & 0xFFFF) >> 8);
    ret.append(chkSum & 0x00FF);

    return ret;
}

QByteArray TCN2::getHeaderData(QString company, QString stack)
{
    QByteArray retData;
    retData.append("TCN2");
    retData.append(company);
    retData.append(stack);
    return retData;
}


QByteArray TCN2::getBodyData(st_system_info sysInfo, st_stack_info stackInfo, QList<st_net_info> networks)
{
    QByteArray retData;
    QString vpnIp, gwIp;
    foreach(auto net, networks)
    {
        if(net.dest == ConfigMngr::E_LOCAL_VPN_SERVER)
            vpnIp = net.ip.rightJustified(15, ' ');
        else if(net.dest == ConfigMngr::E_LOCAL_IP_1)
            gwIp = net.ip.rightJustified(15, ' ');
    }

    retData.append(seed128Encrypt(vpnIp.toUtf8(), 15));
    retData.append(seed128Encrypt(gwIp.toUtf8(), 15));

    retData.append(sysInfo.manCode);
    retData.append(sysInfo.gwModel.rightJustified(20, ' '));
    retData.append(QString("%1-LUX-%2").arg(sysInfo.gwModel).arg(SW_VER).rightJustified(20, ' '));
    retData.append(dutil::getBianaryHashCode());

    QByteArray tmpPw;
    tmpPw.append(sysInfo.pw.rightJustified(10, ' '));

//    qDebug() << Q_FUNC_INFO << __LINE__ << tmpPw;

    retData.append(seed128Encrypt(tmpPw, 10));

    retData.append(stackInfo.tfdtTime);
    retData.append(QString::number(stackInfo.sendType));
    retData.append(QString::number(stackInfo.disWaitTime).rightJustified(3, ' '));
    retData.append(QString::number(stackInfo.prevWaitTime).rightJustified(3, ' '));
    return retData;
}

QByteArray TCN2::getItemData(QString stackCode)
{
    QByteArray retData;
    QList<st_item_info> itemInfo = CONFIG->getItemInfoAlt(stackCode);
    int itemCount = 0;
//    retData.append(QString::number(itemInfo.length()).rightJustified(2, ' '));
    foreach(auto item, itemInfo)
    {
        if(item.send == 1)
        {
            itemCount++;
            retData.append(item.facCode);
            retData.append(item.facNumber);
            retData.append(item.itemCode);
            retData.append(QString::number(item.outMin).rightJustified(6, ' '));
            retData.append(QString::number(item.outMax).rightJustified(6, ' '));
            retData.append(QString::number(item.stdMin).rightJustified(6, ' '));
        }
    }
    QByteArray itemCnt;
    itemCnt.append(QString::number(itemCount).rightJustified(2, ' '));
    retData.push_front(itemCnt);

    return retData;
}

QByteArray TCN2::seed128Encrypt(QByteArray val, int len)
{
    unsigned char output[E_SEED_128_OUTPUT_LEN] = { 0x00, };

    for(int i=val.length();i<len;i++)
        val.push_front(" ");

    dutil::SEED_CBC_Encrypt((BYTE*)val.data(), len, output);
    QByteArray retData = QByteArray((char*)output, E_SEED_128_OUTPUT_LEN);
    return retData;
}

