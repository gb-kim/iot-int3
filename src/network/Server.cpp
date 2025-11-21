#include "Server.h"
#include "CRC16.h"
#include "LogUtil.h"
#include "MonitorCommModel.h"

Server::Server():
    m_sIp("")
  , m_nPort(6101)
  , m_bIsRunning(false)
  , m_nRunMode(0)
  , m_nServSock(-1)
{

}

void Server::setServerInfo(string ip, int port, int mode)
{
    m_sIp = ip;
    m_nPort = port;
    m_nRunMode = mode;
}

bool Server::isRunning()
{
    return m_bIsRunning;
}

void Server::startServer()
{
    stopServer();

    if((m_sIp == "") || (m_nPort == 0))
        return;

    struct sockaddr_in st_serv_addr;
    struct sockaddr_in st_clint_addr;

    m_bIsRunning = true;
    m_nServSock = socket(PF_INET, SOCK_STREAM, 0);
    int sockFd = m_nServSock;

    if(sockFd != -1)
    {
        // serv_sock에 bind로 주소 넣기 위한 밑작업
        memset(&st_serv_addr,0,sizeof(st_serv_addr));
        st_serv_addr.sin_family = AF_INET;
        st_serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
        st_serv_addr.sin_port = htons(m_nPort);
        st_serv_addr.sin_addr.s_addr = inet_addr(m_sIp.c_str());

        int optVal = 1;
        if(setsockopt(sockFd, SOL_SOCKET, SO_REUSEADDR, &optVal, sizeof(optVal)) < 0)
        {
            qDebug() << "setsockopt error!";
            return;
        }

        // bind()로 서버 소켓에 주소정보 할당
        int bindret = bind(sockFd, reinterpret_cast<struct sockaddr*>(&st_serv_addr), sizeof(st_serv_addr));
        if(bindret < E_SOCKET_ERROR)
        {
            qDebug() << "server bind error!" << bindret;
            stopServer();
            return;
        }

        int listenret = listen(sockFd, E_CONNECTION_LIMIT);
        if(listenret < E_SOCKET_ERROR)
        {
            qDebug() << "listen error!";
            stopServer();
            return;
        }

        struct timeval  time_out;
        fd_set  readfds;

        while(m_bIsRunning)
        {
            int clnt_addr_size = sizeof(st_clint_addr);
            int clientSock= accept(sockFd,
                                  reinterpret_cast<struct sockaddr*>(&st_clint_addr),
                                  reinterpret_cast<socklen_t*>(&clnt_addr_size));
            if(clientSock > E_SOCKET_ERROR)
            {
                FD_ZERO(&readfds);
                FD_SET(clientSock, &readfds);

                time_out.tv_sec = 0;
                time_out.tv_usec = 1000 * 1000 * E_TIMEOUT;

                int rc = select(clientSock+1, &readfds, nullptr, nullptr, &time_out);
                if((rc == 1) && (FD_ISSET(clientSock, &readfds)))
                {
                    char recvData[PacketBase::E_READ_BUFF_SIZE] = {0x00, };

                    int len = recv(clientSock, recvData, sizeof(recvData), 0);
                    LOG_NETW("RX%s",recvData);
                    MonitorCommModel::getInstance()->setCommunicationData("RX", recvData, len);
                    if(len > 0)
                    {
                        PacketReceiver receiver(clientSock, recvData, len, m_nRunMode);
                    }
                }

                close(clientSock);
            }
        }
    }
    stopServer();
}

void Server::stopServer()
{
    m_bIsRunning = false;
    close(m_nServSock);
}
