#include "Client.h"
#include "LogUtil.h"
#include "MonitorCommModel.h"
#include <QDebug>

Client::Client():
  m_sIp("")
  , m_nPort(2022)
  , m_nRunMode(0)
{

}

Client::~Client()
{
    qDebug() << Q_FUNC_INFO << __LINE__ << "client destroy";
}


void Client::setDestInfo(string ip, int port, int mode)
{
    m_sIp = ip;
    m_nPort = port;
    m_nRunMode = mode;
}

void Client::updateDestIp(string ip)
{
    m_sIp = ip;
}

string Client::getIp()
{
    return m_sIp;
}

int Client::getPort()
{
    return m_nPort;
}

int Client::getRunMode()
{
    return m_nRunMode;
}

bool Client::startClient(int count, int type, bool isDump, QString stackCode)
{
    bool ret = false;

    if((m_sIp == "") || (m_nPort == 0))
        return ret;

    struct sockaddr_in st_serv_addr;

    int sockFd = socket(PF_INET, SOCK_STREAM, 0);
    int sockErr = 0;

    if(sockFd != -1)
    {
        int optVal = 1;
        if(setsockopt(sockFd, SOL_SOCKET, SO_REUSEADDR, &optVal, sizeof(optVal)) == 0)
        {
            // serv_sock에 bind로 주소 넣기 위한 밑작업
            memset(&st_serv_addr,0,sizeof(st_serv_addr));
            st_serv_addr.sin_family = AF_INET;
            st_serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
            st_serv_addr.sin_port = htons(m_nPort);
            st_serv_addr.sin_addr.s_addr = inet_addr(m_sIp.c_str());

            sockErr = connect(sockFd, (struct sockaddr*)&st_serv_addr, sizeof(st_serv_addr));

            LOG_NETW("--[CONNECTING...]");
            MonitorCommModel::getInstance()->setCommunicationData("", "[CONNECTING...]", 15);
            if(sockErr < E_SOCKET_ERROR)
            {
                if(count == 0)
                    PacketSender packetSender(sockFd, type, m_nRunMode, ret, isDump, stackCode);
            }
            else
            {
                ret = true;
                PacketSender packetSender(sockFd, type, m_nRunMode, ret, isDump, stackCode);
            }
        }
    }
    close(sockFd);

    return ret;
}

