#include "PacketBase.h"
#include "PacketReceiver.h"
#include "LogUtil.h"
#include "MonitorCommModel.h"

int PacketBase::PacketProcBase(int sock, QByteArray sendData, int id)
{
    int ret = E_ERROR;
    char* writeData = sendData.data();

    int retryCnt = E_RETRY_CNT;

    struct timeval  time_out;
    fd_set  readfds;

    if(id < 0)
        retryCnt = 1;

    while(retryCnt > 0)
    {
//        send(sock, writeData, sizeof(char) * sendData.length(), 0);
        ret = send(sock, writeData, sizeof(char) * sendData.length(), 0);
        if (ret == E_SOCKET_CLOSED) {
            /* error */
            close(sock);
            MonitorCommModel::getInstance()->setCommunicationData("ERR", "[SERVER SOCKET CLOSED]", 22);
            break;
        }

        LOG_NETW("TX%s", writeData);
        MonitorCommModel::getInstance()->setCommunicationData("TX", sendData, sendData.length());

        if(sendData.at(0) == dwtype::E_CODE_EOT)
        {
            retryCnt = 0;
            close(sock);
            break;
        }

        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);
        time_out.tv_sec = E_SOCKET_TIMEOUT;
        time_out.tv_usec = 0;

        int rc = select(sock+1, &readfds, nullptr, nullptr, &time_out);
        if((rc == 1) && (FD_ISSET(sock, &readfds)))
        {
            char recvData[E_READ_BUFF_SIZE] = {0x00, };
            int len = recv(sock, recvData, sizeof(recvData), 0);

            if(len > 0)
            {
                LOG_NETW("RX%s",recvData);
                MonitorCommModel::getInstance()->setCommunicationData("RX", recvData, len);

                if(recvData[0] == dwtype::E_CODE_ACK)
                {
                    retryCnt = 0;
                    ret = E_NORMAL;
                }
                else if((recvData[0] == dwtype::E_CODE_NAK)
                        && retryCnt == 1)
                {
                    ret = E_NAK;
                }
                else if((recvData[0] == 'P')
                         && (recvData[1] == 'T')
                         && (recvData[2] == 'I')
                         && (recvData[3] == 'M'))
                {
                    retryCnt = 0;
                    PacketReceiver receiver(sock, recvData, len);
                }
                else if(recvData[0] == dwtype::E_CODE_EOT)
                {
                    close(sock);
                }
            }
        }
        else
        {
            ret = E_NOT_RECV;
        }

        if(ret == E_ERROR)
            MonitorCommModel::getInstance()->setCommunicationData("ERR", "[TIMEOUT]", 9);

        retryCnt--;
    }
    return ret;
}

void PacketBase::SendEOT(int sock)
{
    QByteArray EOT;
    EOT.append(dwtype::E_CODE_EOT);
    PacketProcBase(sock, EOT, -1);
}


int PacketBase::PacketProcBaseDisp(int sock, QByteArray sendData, int id)
{
    int ret = E_ERROR;
    char* writeData = sendData.data();

    int retryCnt = E_RETRY_CNT;

    struct timeval  time_out;
    fd_set  readfds;

    if(id < 0)
        retryCnt = 1;

    while(retryCnt > 0)
    {
        ret = send(sock, writeData, sizeof(char) * sendData.length(), 0);
        if (ret == E_SOCKET_CLOSED) {
            /* error */
            close(sock);
            break;
        }

        if(sendData.at(0) == dwtype::E_CODE_EOT)
        {
            retryCnt = 0;
            close(sock);
            break;
        }

        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);
        time_out.tv_sec = E_SOCKET_TIMEOUT;
        time_out.tv_usec = 0;

        int rc = select(sock+1, &readfds, nullptr, nullptr, &time_out);
        if((rc == 1) && (FD_ISSET(sock, &readfds)))
        {
            char recvData[E_READ_BUFF_SIZE] = {0x00, };
            int len = recv(sock, recvData, sizeof(recvData), 0);

            if(len > 0)
            {
                if(recvData[0] == dwtype::E_CODE_ACK)
                {
                    retryCnt = 0;
                    ret = E_NORMAL;
                }
                else if((recvData[0] == dwtype::E_CODE_NAK)
                        && retryCnt == 1)
                {
                    ret = E_NAK;
                }
                else if(recvData[0] == dwtype::E_CODE_EOT)
                {
                    close(sock);
                }
            }
        }
        else
        {
            ret = E_NOT_RECV;
        }

        retryCnt--;
    }
    return ret;
}

void PacketBase::SendEOTDisp(int sock)
{
    QByteArray EOT;
    EOT.append(dwtype::E_CODE_EOT);
    PacketProcBaseDisp(sock, EOT, -1);
}
