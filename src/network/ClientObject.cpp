#include "ClientObject.h"

ClientObject* ClientObject::m_pInstance = nullptr;

ClientObject::ClientObject()
{
    m_vpn_client.clear();
    m_dcs_client.clear();
}

ClientObject::~ClientObject()
{
    if (m_pInstance != nullptr)
    {
        delete m_pInstance;
    }
}

void ClientObject::init()
{
    QList<st_net_info> networks = CONFIG->getNetworkInfo();

    foreach(auto net, networks)
    {
        if(net.use && net.dest == ConfigMngr::E_LOCAL_VPN_SERVER)
        {
            qDebug() << Q_FUNC_INFO << __LINE__ << "KECO : " << net.ip  << ", PORT : " << net.port;
            for(int i=0;i<E_VPN_CLIENT_LIMIT;i++)
            {
                ClientThread *c = new ClientThread();
                c->setId(QString("VPN %1").arg(i));
                c->setDestInfo(net.ip.toStdString(), net.port.toInt(), PacketBase::E_MODE_VPN);
                m_vpn_client.append(c);
            }
        }
        else if(net.use && net.dest == ConfigMngr::E_LOCAL_DCS_SERVER)
        {
            qDebug() << Q_FUNC_INFO << __LINE__ << "DCS : " << net.ip  << ", PORT : " << net.port;
            ClientThread *c = new ClientThread();
            c->setId("DCS");
            c->setDestInfo(net.ip.toStdString(), net.port.toInt(), PacketBase::E_MODE_DCS);
            m_dcs_client.append(c);
        }
    }

    foreach(auto vpn, m_vpn_client)
        vpn->startThread();

    foreach(auto dcs, m_dcs_client)
        dcs->startThread();
}

void ClientObject::updateKecoServerIp(QString ip)
{
    foreach(auto vpn, m_vpn_client)
        vpn->updateDestIp(ip.toStdString());
}

ClientObject* ClientObject::GetInstance()
{
    if (m_pInstance == nullptr)
    {
        m_pInstance = new ClientObject();
    }
    return m_pInstance;
}

bool ClientObject::setSendEvent(int dest, int type, bool isDump, QString stackCode)
{
    bool ret = false;
    st_trigger_queue queue;
    queue.type = type;
    queue.isDump = isDump;
    queue.stackCode = stackCode;

//    qDebug() << Q_FUNC_INFO << __LINE__ << dest << type << isDump;

    m_mutex.lock();
    if((dest == E_DEST_VPN) && (m_vpn_client.length() > 0))
    {
        m_vpn_queue.append(queue);
        ret = true;
    }
    else if(m_dcs_client.length() > 0)
        m_dcs_queue.append(queue);

    m_mutex.unlock();

    return ret;
}

st_trigger_queue ClientObject::getSendEvent(int dest)
{
    st_trigger_queue ret;
    m_mutex.lock();
    if(dest == E_DEST_VPN)
    {
        if(m_vpn_queue.length() > 0)
            ret = m_vpn_queue.takeFirst();
    }
    else
    {
        if(m_dcs_queue.length() > 0)
            ret = m_dcs_queue.takeFirst();
    }
    m_mutex.unlock();
    return ret;
}
