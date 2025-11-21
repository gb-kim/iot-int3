#include "ServerObject.h"

ServerObject* ServerObject::m_pInstance = nullptr;

ServerObject::ServerObject()
{

}

ServerObject::~ServerObject()
{
    if (m_pInstance != nullptr)
    {
        delete m_pInstance;
    }
}

void ServerObject::init()
{
    QList<st_net_info> networks = CONFIG->getNetworkInfo();

    foreach(auto net, networks)
    {
        if(net.use && net.dest == ConfigMngr::E_LOCAL_IP_1)
        {
            qDebug() << Q_FUNC_INFO << __LINE__ << "LOCAL 1 : " << net.ip  << ", PORT : " << net.port
                     << ", NETMASK : "<< net.netmask << ", GATEWAY : " << net.gateway;
            vpn.setServerInfo(net.ip.toStdString(), net.port.toInt(), PacketBase::E_MODE_VPN);
            vpn.startThread();
        }
         else if(net.use && net.dest == ConfigMngr::E_LOCAL_IP_2)
         {
            if(CONFIG->getMonitoringMode() == 2)
            {
                qDebug() << Q_FUNC_INFO << __LINE__ << "LOCAL 2 : " << net.ip  << ", PORT : " << net.port
                      << ", NETMASK : "<< net.netmask << ", GATEWAY : " << net.gateway;
                dcs.setServerInfo(net.ip.toStdString(), net.port.toInt(), PacketBase::E_MODE_DCS);
                dcs.startThread();
            }
         }
    }
}

ServerObject* ServerObject::GetInstance()
{
    if (m_pInstance == nullptr)
    {
        m_pInstance = new ServerObject();
    }
    return m_pInstance;
}
