#include "NetworkSettingModel.h"

NetworkSettingModel::NetworkSettingModel(QObject *parent) : QObject(parent)
{
    m_nDcsPrevIndex = 0;
    m_nDcsCurIndex = 0;
    m_dcsServerInfo.clear();
    m_dcsIp = "";
    m_dcsPort = "";
    m_dcsNetmask = "";
    m_dcsGateway = "";

    m_bIsFirst = true;
    m_bVpnStatus = CONFIG->getEtcValue("VPN POPUP").toInt();
    m_bVpnPopupStatus = false;

    loadNetData();
}

NetworkSettingModel* NetworkSettingModel::getInstance()
{
    static NetworkSettingModel  obj;
    return &obj;
}

void NetworkSettingModel::loadNetData()
{
    m_netInfo = CONFIG->getNetworkInfo();
    m_dcsServerInfo.clear();

    m_local2Info.ip = "";
    m_local2Info.port = "";
    m_local2Info.netmask = "";
    m_local2Info.gateway = "";
    m_local2Info.use = 0;

    // export local 1, vpn server data;
    int idx = 0;
    foreach(auto s, m_netInfo)
    {
        if((s.use ) && (s.dest == ConfigMngr::E_LOCAL_IP_1))
           m_localInfo = m_netInfo.at(idx);
        else if((s.use ) && (s.dest == ConfigMngr::E_LOCAL_VPN_SERVER))
            m_vpnServerInfo = m_netInfo.at(idx);
        else if((s.use ) && (s.dest == ConfigMngr::E_LOCAL_IP_2))
            m_local2Info = m_netInfo.at(idx);
        else if((s.use ) && (s.dest == ConfigMngr::E_LOCAL_DCS_SERVER))
            m_dcsServerInfo.append(m_netInfo.at(idx));
        idx++;
    }

    m_localInfo.dest = ConfigMngr::E_LOCAL_IP_1;
    m_localInfo.desc = QString("LOCAL IP 1");

    m_vpnServerInfo.dest = ConfigMngr::E_LOCAL_VPN_SERVER;
    m_vpnServerInfo.desc = QString("VPN SERVER IP");

    m_local2Info.dest = ConfigMngr::E_LOCAL_IP_2;
    m_local2Info.desc = QString("LOCAL IP 2");

    if(m_dcsServerInfo.length() > 0)
    {
        m_dcsIp = m_dcsServerInfo.at(0).ip;
        m_dcsPort = m_dcsServerInfo.at(0).port;
        m_dcsNetmask = m_dcsServerInfo.at(0).netmask;
        m_dcsGateway = m_dcsServerInfo.at(0).gateway;
    }
    else
    {
        st_net_info tmp;
        tmp.ip = "";
        tmp.port = "";
        tmp.dest = 3;
        m_dcsServerInfo.append(tmp);
    }
}

void NetworkSettingModel::saveData(bool isReset)
{
    if(m_localInfo.ip != "")
        m_localInfo.use = true;
    else
        m_localInfo.use = false;

    if(m_vpnServerInfo.ip != "")
        m_vpnServerInfo.use = true;
    else
        m_vpnServerInfo.use = false;


    // append local 1, vpn server data
    m_netInfo.clear();
    m_netInfo.append(m_localInfo);
    m_netInfo.append(m_vpnServerInfo);

    if (verifyModbusTcpAddr(m_local2Info.ip, m_local2Info.port, m_local2Info.netmask, m_local2Info.gateway))
    {
        m_local2Info.use = true;
        m_netInfo.append(m_local2Info);
    }
    else
    {
        m_local2Info.use = false;
    }

    setDcsIndex(m_nDcsCurIndex);
    foreach(auto net, m_dcsServerInfo)
    {
        if(net.ip != "")
            m_netInfo.append(net);
    }

    LOG_DATA("start NetworkSetting");
    CONFIG->setNetworkInfoToJson(m_netInfo, false);
    createInterfaceFile();
    createRouteTable();
#ifdef FEATURE_BOARD_ONLY
    createInterfaceFile();
    createRouteTable();

    ConfigMngr::getInstance()->setDbBlock();

    if(isReset)
        system("reboot");
    else
        system("./ethernet.sh &");

    sleep(2);
#else/*
    if(isReset)
        exit(0);*/
#endif
}

void NetworkSettingModel::deleteData()
{
    if(m_dcsServerInfo.length() > 1)
    {
        m_dcsServerInfo.removeAt(m_nDcsCurIndex);
    }
    else
    {
        m_dcsServerInfo[0].ip = "";
        m_dcsServerInfo[0].port = "";
        m_dcsServerInfo[0].netmask = "";
        m_dcsServerInfo[0].gateway = "";
        m_dcsServerInfo[0].desc = QString("DCS SERVER %1").arg(m_nDcsCurIndex);
        m_dcsServerInfo[0].use = 0;
    }

    if(m_nDcsCurIndex > 0)
        m_nDcsPrevIndex = m_nDcsCurIndex--;

    m_dcsIp = m_dcsServerInfo[m_nDcsCurIndex].ip;
    m_dcsPort = m_dcsServerInfo[m_nDcsCurIndex].port;
    m_dcsNetmask = m_dcsServerInfo[m_nDcsCurIndex].netmask;
    m_dcsGateway = m_dcsServerInfo[m_nDcsCurIndex].gateway;

    emit dcsIndexChanged();
}

void NetworkSettingModel::goToPrevItem()
{
    st_net_info tmp;
    if(m_dcsIp == "")
    {
        m_dcsServerInfo.removeAt(m_nDcsCurIndex);
    }

    m_nDcsPrevIndex = m_nDcsCurIndex;
    m_nDcsCurIndex--;

    tmp = m_dcsServerInfo.at(m_nDcsCurIndex);
    m_dcsIp = tmp.ip;
    m_dcsPort = tmp.port;

    emit dcsIndexChanged();
}

void NetworkSettingModel::goToNextItem()
{
    st_net_info tmp;

    m_nDcsPrevIndex = m_nDcsCurIndex;
    m_nDcsCurIndex++;

    if(m_dcsServerInfo.length() == m_nDcsCurIndex)
    {
        tmp.ip = "";
        tmp.port = "";
        tmp.dest = 3;
        m_dcsServerInfo.append(tmp);
    }

    tmp = m_dcsServerInfo.at(m_nDcsCurIndex);
    m_dcsIp = tmp.ip;
    m_dcsPort = tmp.port;

    emit dcsIndexChanged();
}

void NetworkSettingModel::initModbusServerIp()
{
    // append local 1, vpn server data
    m_local2Info.dest = ConfigMngr::E_LOCAL_IP_2;
    m_local2Info.desc = QString("LOCAL IP 2");
    m_local2Info.ip = "";
    m_local2Info.port = "";
    m_local2Info.netmask = "";
    m_local2Info.gateway = "";
    m_local2Info.use = 0;
    saveData();
}

void NetworkSettingModel::initModbusData(bool isReset)
{
    m_netInfo.clear();
    m_netInfo.append(m_localInfo);
    m_netInfo.append(m_vpnServerInfo);

    setDcsIndex(m_nDcsCurIndex);
    foreach(auto net, m_dcsServerInfo)
    {
        if(net.ip != "")
            m_netInfo.append(net);
    }

    CONFIG->setNetworkInfoToJson(m_netInfo, false);

#ifdef FEATURE_BOARD_ONLY
    createInterfaceFile();
    createRouteTable();

    ConfigMngr::getInstance()->setDbBlock();
    system("./ethernet.sh &");
    sleep(2);
    if(isReset)
        system("reboot");
#else
    if(isReset)
        exit(0);
#endif
}

bool NetworkSettingModel::getVpnPopupStatus()
{
    return m_bVpnStatus;
}

void NetworkSettingModel::setVpnPopupStatus(bool val)
{
    CONFIG->setEtcInfoToJson("VPN POPUP", (val)?"1":"0");

#if FEATURE_BOARD_ONLY
    system("reboot");
#else
    exit(0);
#endif
}

bool NetworkSettingModel::getShowVpnPopup()
{
    bool ret = m_bVpnPopupStatus;
    m_bVpnPopupStatus = false;
    return ret;
}

bool NetworkSettingModel::verifyModbusTcpAddr(QString ip, QString port, QString netmask, QString gateway)
{
    if (!checkIPv4Format(ip))
        return false;

    if (!port.isEmpty())
    {
        bool isValid;
        int num = port.toInt(&isValid);
        if (isValid)
        {
            if ((num < 0) || (num > 65535))
                return false;
        }
        else
        {
            return false;
        }
    }

    if (!checkIPv4Format(netmask))
        return false;

    // if (!gateway.isEmpty() && !checkIPv4Format(gateway))  // 공백 허용 createInterfaceFile, createRouteTable 먼저 수정 필요
    if (!checkIPv4Format(gateway))
        return false;

    return true;
}

int NetworkSettingModel::getDcsCount()
{
    return m_dcsServerInfo.length();
}

QString NetworkSettingModel::getLocalIp()
{
    return m_localInfo.ip;
}

QString NetworkSettingModel::getLocalPort()
{
    return m_localInfo.port;
}

QString NetworkSettingModel::getLocalMask()
{
    return m_localInfo.netmask;
}

QString NetworkSettingModel::getLocalGateway()
{
    return m_localInfo.gateway;
}

QString NetworkSettingModel::getVpnServerIp()
{
    return m_vpnServerInfo.ip;
}

QString NetworkSettingModel::getVpnServerPort()
{
    return m_vpnServerInfo.port;
}

QString NetworkSettingModel::getLocal2Ip()
{
    return m_local2Info.ip;
}

QString NetworkSettingModel::getLocal2Port()
{
    return m_local2Info.port;
}

QString NetworkSettingModel::getLocal2Mask()
{
    return m_local2Info.netmask;
}

QString NetworkSettingModel::getLocal2Gateway()
{
    return m_local2Info.gateway;
}

int NetworkSettingModel::getDcsIndex()
{
    return m_nDcsCurIndex;
}

QString NetworkSettingModel::getDcsServerIp()
{
    return m_dcsIp;
}

QString NetworkSettingModel::getDcsServerPort()
{
    return m_dcsPort;
}

void NetworkSettingModel::setShowVpnPopup()
{
    if(!m_bVpnStatus && m_bIsFirst)
    {
        m_bVpnPopupStatus = true;
        m_bIsFirst = false;
    }
}

void NetworkSettingModel::setLocalIp(QString val)
{
    m_localInfo.ip = val;
    emit localIpChanged();
}

void NetworkSettingModel::setLocalPort(QString val)
{
    m_localInfo.port = val;
    emit localPortChanged();
}

void NetworkSettingModel::setLocalMask(QString val)
{
    m_localInfo.netmask = val;
    emit localMaskChanged();
}

void NetworkSettingModel::setLocalGateway(QString val)
{
    m_localInfo.gateway = val;
    emit localGatewayChanged();
}

void NetworkSettingModel::setVpnServerIp(QString val)
{
    m_vpnServerInfo.ip = val;
    emit vpnServerIpChanged();
}

void NetworkSettingModel::setVpnServerPort(QString val)
{
    m_vpnServerInfo.port = val;
    emit vpnServerPortChanged();
}

void NetworkSettingModel::setLocal2Ip(QString val)
{
    m_local2Info.ip = val;
    emit local2IpChanged();
}

void NetworkSettingModel::setLocal2Port(QString val)
{
    m_local2Info.port = val;
    emit local2PortChanged();
}

void NetworkSettingModel::setLocal2Mask(QString val)
{
    m_local2Info.netmask = val;
    emit local2MaskChanged();
}

void NetworkSettingModel::setLocal2Gateway(QString val)
{
    m_local2Info.gateway = val;
    emit local2GatewayChanged();
}

void NetworkSettingModel::setDcsIndex(int val)
{
    m_nDcsPrevIndex = m_nDcsCurIndex;
    m_nDcsCurIndex = val;
    emit dcsIndexChanged();
}

void NetworkSettingModel::setDcsServerIp(QString val)
{
    m_dcsIp = val;
    m_dcsServerInfo[m_nDcsCurIndex].ip = m_dcsIp;
    m_dcsServerInfo[m_nDcsCurIndex].desc = QString("DCS SERVER %1").arg(m_nDcsCurIndex);
    m_dcsServerInfo[m_nDcsCurIndex].use = 1;
    emit dcsServerIpChanged();
}

void NetworkSettingModel::setDcsServerPort(QString val)
{
    m_dcsPort = val;
    m_dcsServerInfo[m_nDcsCurIndex].port = m_dcsPort;
    emit dcsServerPortChanged();
}

void NetworkSettingModel::createInterfaceFile()
{
    system("rm -rf ./interfaces");
    system("sync");

    QList<st_net_info> netInfo = m_netInfo;
    QFile *pFile = new QFile("./interfaces");

    if(pFile->open(QIODevice::ReadWrite))
    {
        QTextStream out(pFile);
        out << "auto lo" << "\n";
        out << "iface lo inet loopback" << "\n";
        out << "\n";

        foreach(auto net, netInfo)
        {
            if(net.use)
            {
                QString def = "";
                switch (net.dest) {
                case ConfigMngr::E_LOCAL_IP_1:
                    out << "auto eth0" << "\n";
                    out << "iface eth0 inet static" << "\n";
                    out << "address " << net.ip << "\n";
                    out << "netmask " << net.netmask << "\n";
                    out << "gateway " << net.gateway << "\n";
                    def = net.ip.left(net.ip.lastIndexOf("."));
                    out << "broadcast " << def << ".255" << "\n";
                    out << "\n";
                    break;

                case ConfigMngr::E_LOCAL_IP_2:
                    out << "auto eth1" << "\n";
                    out << "iface eth1 inet static" << "\n";
                    out << "address " << net.ip << "\n";
                    out << "netmask " << net.netmask << "\n";
                    out << "gateway " << net.gateway << "\n";
                    QString def = net.ip.left(net.ip.lastIndexOf("."));
                    out << "broadcast " << def << ".255" << "\n";
                    out << "\n";
                    break;
                }
            }
            else
            {
                switch (net.dest) {
                case ConfigMngr::E_LOCAL_IP_1:
                    out << "auto eth0" << "\n";
                    out << "iface eth0 inet dhcp" << "\n\n";
                    break;

                case ConfigMngr::E_LOCAL_IP_2:
                    out << "auto eth1" << "\n";
                    out << "iface eth1 inet dhcp" << "\n\n";
                    break;
                }
            }
        }
        pFile->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                                      | QFile::ReadGroup|QFile::ExeGroup
                                      | QFile::ReadOther|QFile::ExeOther);
    }

    pFile->close();
    delete pFile;
}

void NetworkSettingModel::createRouteTable()
{
    system("rm -rf ./routeTable.sh");
    system("sync");

    QList<st_net_info> netInfo = m_netInfo;
    QFile *pFile = new QFile("./routeTable.sh");
    QStringList tmpStrList;

    QTextStream out(pFile);
    if(pFile->open(QIODevice::ReadWrite))
    {


        QString gw1, gw2;
        QString Loc1, Loc2;
        QString net1, net2;

        foreach(auto net, netInfo)
        {
            QString def = "";
            if(net.use)
            {
                switch (net.dest) {
                case ConfigMngr::E_LOCAL_IP_1:
                    gw1 = net.gateway;
                    Loc1 = net.ip.left(net.ip.lastIndexOf("."));
                    net1 = net.netmask;
                    tmpStrList.append(QString("route add default gw %1 dev eth0\n").arg(gw1));
                    tmpStrList.append(QString("route add -net %1.0 netmask %2 gw %3 eth0\n")
                                      .arg(net.ip.left(net.ip.lastIndexOf("."))).arg(net1).arg(gw1));

//                    out << "route add default gw "<< gw1 <<" dev eth0\n";
//                    out << "route add -net "<< net.ip.left(net.ip.lastIndexOf(".")) <<".0 "
//                        << "netmask " << net1  << " gw " << gw1 << " eth0\n";
                    break;

                case ConfigMngr::E_LOCAL_VPN_SERVER:
                    if(Loc1 != net.ip.left(net.ip.lastIndexOf(".")))
                    {
//                        out << "route add -net "<< net.ip.left(net.ip.lastIndexOf(".")) <<".0 "
//                            << "netmask " << net1  << " gw " << gw1 << " eth0\n";
                        tmpStrList.append(QString("route add -net %1.0 netmask %2 gw %3 eth0\n")
                                          .arg(net.ip.left(net.ip.lastIndexOf("."))).arg(net1).arg(gw1));
                    }
                    break;

                case ConfigMngr::E_LOCAL_IP_2:
                    if (verifyModbusTcpAddr(net.ip, net.port, net.netmask, net.gateway))
                    {
                        gw2 = net.gateway;
                        Loc2 = net.ip.left(net.ip.lastIndexOf("."));
                        net2 = net.netmask;
//                        out << "route add default gw "<< gw2 <<" dev eth1\n";
//                        out << "route add -net "<< net.ip.left(net.ip.lastIndexOf(".")) <<".0 "
//                            << "netmask " << net.netmask  << " gw " << gw2 << " eth1\n";
                        tmpStrList.append(QString("route add default gw %1 dev eth1\n").arg(gw2));
                        tmpStrList.append(QString("route add -net %1.0 netmask %2 gw %3 eth1\n")
                                          .arg(net.ip.left(net.ip.lastIndexOf("."))).arg(net2).arg(gw2));
                    }
                    break;

                case ConfigMngr::E_LOCAL_DCS_SERVER:
                    if(Loc1 != net.ip.left(net.ip.lastIndexOf(".")))
                    {
//                        out << "route add -net "<< net.ip.left(net.ip.lastIndexOf(".")) << ".0 "
//                            << "netmask " << net2  << " gw " << gw2 << " eth1\n";
                        tmpStrList.append(QString("route add -net %1.0 netmask %2 gw %3 eth1\n")
                                          .arg(net.ip.left(net.ip.lastIndexOf("."))).arg(net2).arg(gw2));
                    }
                    break;
                }
            }
        }
        pFile->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                                      | QFile::ReadGroup|QFile::ExeGroup
                                      | QFile::ReadOther|QFile::ExeOther);
    }


    tmpStrList.removeDuplicates();

    foreach(auto str, tmpStrList)
    {
        QByteArray byteArray = str.toUtf8();
        pFile->write(byteArray);
    }

    pFile->close();
    delete pFile;

}

bool NetworkSettingModel::checkIPv4Format(QString addr)
{
    bool isValid = false;

    if (!QString(addr).isEmpty())
    {
        QRegExp ipRegex("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)(\\.|$)){4}$");
        isValid = ipRegex.exactMatch(addr);
    }

    return isValid;
}
