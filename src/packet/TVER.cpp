#include "TVER.h"
#include "ConfigMngr.h"
#include "GlobalVariable.h"

TVER::TVER(QString stackCode)
{
    if (!stackCode.isEmpty())
    {
        st_system_info sysInfo = CONFIG->getSystemInfo();
        QList<st_net_info> networks = CONFIG->getNetworkInfo();
        m_qMap.insert(-1, createTVERData(sysInfo, stackCode, networks));
    }
    GVAR->clearRemoteStack();
}

QMap<int, QByteArray> TVER::getSendMapData()
{
    return m_qMap;
}

QByteArray TVER::createTVERData(st_system_info sysInfo, QString stackCode, QList<st_net_info> networks)
{
    QByteArray headerData = getHeaderData(sysInfo.companyCode, stackCode);
    QByteArray bodyData = getBodyData(sysInfo, networks);

    int totalLen = bodyData.length() + headerData.length()
                    + dwtype::E_TOTAL_LEN + dwtype::E_TAIL_LEN;

    headerData.append(QString::number(totalLen).rightJustified(4, ' '));

    QByteArray ret;
    ret.append(headerData);
    ret.append(bodyData);

    unsigned short chkSum = dutil::getCRC16(ret.data(), ret.length());
    ret.append((chkSum & 0xFFFF) >> 8);
    ret.append(chkSum & 0x00FF);

    return ret;
}

QByteArray TVER::getHeaderData(QString company, QString stack)
{
    QByteArray retData;
    retData.append("TVER");
    retData.append(company);
    retData.append(stack);
    return retData;
}

QByteArray TVER::getBodyData(st_system_info sysInfo, QList<st_net_info> networks)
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


QByteArray TVER::seed128Encrypt(QByteArray val, int len)
{
    unsigned char output[E_SEED_128_OUTPUT_LEN] = { 0x00, };
    dutil::SEED_CBC_Encrypt((BYTE*)val.data(), len, output);
    QByteArray retData = QByteArray((char*)output, E_SEED_128_OUTPUT_LEN);

    return retData;
}
