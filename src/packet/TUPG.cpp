#include "TUPG.h"
#include "ConfigMngr.h"
TUPG::TUPG()
{
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
    st_system_info sysInfo = CONFIG->getSystemInfo();
    QList<st_net_info> networks = CONFIG->getNetworkInfo();
    int idx = -1;

    foreach(auto stack, stackInfo)
    {
        if(stack.stackCode != "")
        {
            QByteArray headerData = getHeaderData(sysInfo, stack);
            QByteArray bodyData = getBodyData(sysInfo, networks);

            int totalLen = bodyData.length() + headerData.length()
                            + dwtype::E_TOTAL_LEN + dwtype::E_TAIL_LEN;

            headerData.append(QString::number(totalLen).rightJustified(4, ' '));

            QByteArray data;
            data.append(headerData);
            data.append(bodyData);

            unsigned short chkSum = dutil::getCRC16(data.data(), data.length());
            data.append((chkSum & 0xFFFF) >> 8);
            data.append(chkSum & 0x00FF);

            m_qMap.insert(idx--, data);
        }
    }
}

QMap<int, QByteArray> TUPG::getSendMapData()
{
    return m_qMap;
}

void TUPG::resultUpdate()
{
    CONFIG->setEtcInfoToJson("TUPG", "0");
}

void TUPG::rollbackProgram()
{
    st_system_info sysInfo = CONFIG->getSystemInfo();
    sysInfo.tupgIp = sysInfo.tupgOldIp;
    sysInfo.tupgPort = sysInfo.tupgOldPort;
    CONFIG->setSystemInfoToJson(sysInfo);
}

QByteArray TUPG::getHeaderData(st_system_info sysInfo, st_stack_info stackInfo)
{
    QByteArray retData;
    QStringList qryList;

    retData.append("TUPG");
    retData.append(sysInfo.companyCode);
    retData.append(stackInfo.stackCode);

    return retData;
}

QByteArray TUPG::getBodyData(st_system_info sysInfo, QList<st_net_info> networks)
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

    return retData;
}

QByteArray TUPG::seed128Encrypt(QByteArray val, int len)
{
    unsigned char output[E_SEED_128_OUTPUT_LEN] = { 0x00, };

    for(int i=val.length();i<len;i++)
        val.push_front(" ");

    dutil::SEED_CBC_Encrypt((BYTE*)val.data(), len, output);
    QByteArray retData = QByteArray((char*)output, E_SEED_128_OUTPUT_LEN);
    return retData;
}
