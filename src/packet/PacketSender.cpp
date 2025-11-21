#include "PacketSender.h"
#include "GlobalVariable.h"
#include "ClientObject.h"
#include "ConfigMngr.h"
#include "NetworkSettingModel.h"

PacketSender::PacketSender(int socket, int type, int mode, bool isConnected, bool isDump, QString stackCode)
{
    m_nSocketFD = socket;
    m_nType = type;
    m_nMode = mode;

    if(isConnected)
        PacketProcSendData(socket, type, isDump, stackCode);
    else if(type == dwtype::E_DATA_TDAH)
        PacketProcTDAHtoTFDH();
}

void PacketSender::PacketProcSendData(int sock, int type, bool isDump, QString stackCode)
{
    switch (type)
    {
    case dwtype::E_DATA_TTIM:   PacketProcTTIM(sock);                     break;
    case dwtype::E_DATA_TUPG:   PacketProcTUPG(sock);                     break;
    case dwtype::E_DATA_TVER:   PacketProcTVER(sock, stackCode);          break;
    case dwtype::E_DATA_TFCR:   PacketProcTFCR(sock, stackCode);          break;

    case dwtype::E_DATA_TDAH:   PacketProcTDAH(sock);                     break;
    case dwtype::E_DATA_TNOH:   PacketProcTNOH(sock, stackCode);          break;
    case dwtype::E_DATA_TOFH:   PacketProcTOFH(sock, isDump, stackCode);  break;
    case dwtype::E_DATA_TDDH:   PacketProcTDDH(sock, isDump, stackCode);  break;
    case dwtype::E_DATA_TFDH:   PacketProcTFDH(sock);                     break;
    case dwtype::E_DATA_TCN2:   PacketProcTCN2(sock, stackCode);          break;

    case dwtype::E_DATA_TDAH_FOR_DISP:   PacketProcTDAHForDisp(sock);     break;
    default:
        break;
    }
}

void PacketSender::PacketProcTTIM(int sock)
{
    TTIM *ttim = new TTIM();
    QMap<int, QByteArray> sendMapData = ttim->getSendMapData();
    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
    while (i != sendMapData.constEnd()) {
        int id = i.key();
        QByteArray data = i.value();
        (void)PacketProcBase(sock, data, id);
        ++i;
    }

    delete ttim;
}

void PacketSender::PacketProcTUPG(int sock)
{
    TUPG *tupg = new TUPG();
    QMap<int, QByteArray> sendMapData = tupg->getSendMapData();
    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
    while (i != sendMapData.constEnd()) {
        int id = i.key();
        QByteArray data = i.value();
        if(PacketProcBase(sock, data, id) == E_NORMAL)
            tupg->resultUpdate();
        else
            tupg->rollbackProgram();
        ++i;
    }
    SendEOT(sock);

    delete tupg;
}

void PacketSender::PacketProcTVER(int sock, QString stackCode)
{
    TVER *tver = new TVER(stackCode);
    QMap<int, QByteArray> sendMapData = tver->getSendMapData();
    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
    while (i != sendMapData.constEnd()) {
        int id = i.key();
        QByteArray data = i.value();
        (void)PacketProcBase(sock, data, id);
        ++i;
    }
    SendEOT(sock);

    delete tver;
}

void PacketSender::PacketProcTFCR(int sock, QString stackCode)
{
    TFCR *tfcr = new TFCR(stackCode);
    QMap<int, QByteArray> sendMapData = tfcr->getSendMapData();
    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
    while (i != sendMapData.constEnd()) {
        int id = i.key();
        QByteArray data = i.value();
        (void)PacketProcBase(sock, data, id);
        ++i;
    }
    SendEOT(sock);

    delete tfcr;
}

// V 3.0
void PacketSender::PacketProcTDAHtoTFDH()
{
    TDAH *tdah = new TDAH();
    tdah->generateTransData();
    QMap<int, QByteArray> sendMapData = tdah->getSendMapData();
    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
    while (i != sendMapData.constEnd()) {
        int id = i.key();
        QByteArray data = i.value();
//        qDebug() << Q_FUNC_INFO << __LINE__ << "change TFDH";
        tdah->convertFromTDAH_toTFDH(id, data);
        ++i;
    }
    delete tdah;
}

void PacketSender::PacketProcTDAH(int sock)
{
    TDAH *tdah = new TDAH();
    time_t     now;
    struct tm  ltime;
    time(&now);
    dutil::localtime_r(&now, &ltime);

    if (ltime.tm_min % 5 == 3)
        tdah->generateTransData(true, false);
    else if (ltime.tm_min % 5 == 1)
        tdah->generateTransData(false, true);
    else
        tdah->generateTransData(false, false);

    QMap<int, QByteArray> sendMapData = tdah->getSendMapData();
    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
    int ret = PacketBase::E_ERROR;
    if (sendMapData.size() > 0)
    {
        while (i != sendMapData.constEnd())
        {
            if(ret == PacketBase::E_SOCKET_CLOSED)
                break;

            int id = i.key();
            QByteArray data = i.value();
            ret = PacketProcBase(sock, data, id);

            if(ret == PacketBase::E_NORMAL)
            {
                tdah->resultUpdate(id);
                NetworkSettingModel::getInstance()->setShowVpnPopup();
            }
            else if(ret == PacketBase::E_NAK)
            {
                if((m_nMode == PacketBase::E_MODE_VPN) && data.contains("TDAH"))
                {
    //                qDebug() << Q_FUNC_INFO << __LINE__ << "change TFDH";
                    tdah->convertFromTDAH_toTFDH(id, data);
                }
    #if FEATURE_KECO_AUTHENTICATION_MODE
                tdah->resultUpdate(id);
    #else
                // 서버 과부하 issue로 NAk 수신시 다음 차수에 데이터 재 전송 하도록 임시 조치함.
    //            tdah->resultUpdate(id);
    #endif
            }
            else if(ret == PacketBase::E_NOT_RECV
                || ret == PacketBase::E_SOCKET_CLOSED
                || ret == PacketBase::E_ERROR)
            {
                // 무응답이 오면 해당 시간대 TDAH 자료는 모두 TFDH로 변환시킨다.
                while(i != sendMapData.constEnd())
                {
                    id = i.key();
                    data = i.value();

                    if (m_nMode == PacketBase::E_MODE_VPN && data.contains("TDAH"))
                        tdah->convertFromTDAH_toTFDH(id, data);

                    i++;
                }

                delete tdah;
                return;
            }

            usleep(1000 * 200);

            ++i;
        }

        SendEOT(sock);

    }

    delete tdah;
}

void PacketSender::PacketProcTDAHForDisp(int sock)
{
    TDAH *tdah = new TDAH();
    time_t     now;
    struct tm  ltime;
    time(&now);
    dutil::localtime_r(&now, &ltime);

    tdah->generateTransDataToDisp(true);

    QMap<int, QByteArray> sendMapData = tdah->getSendMapData();
    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
    int ret = PacketBase::E_ERROR;
    if (sendMapData.size() > 0)
    {
        while (i != sendMapData.constEnd())
        {
            if(ret == PacketBase::E_SOCKET_CLOSED)
                break;

            int id = i.key();
            QByteArray data = i.value();
            ret = PacketProcBaseDisp(sock, data, id);

            if(ret == PacketBase::E_NORMAL)
            {
                tdah->resultUpdateDisp(id);
            }

            usleep(1000 * 200);

            ++i;
        }

        SendEOTDisp(sock);
    }

    delete tdah;
}

void PacketSender::PacketProcTNOH(int sock, QString stackCode)
{
    TNOH *tnoh = new TNOH(stackCode);
    tnoh->generateTransData();
    QMap<int, QByteArray> sendMapData = tnoh->getSendMapData();
    bool pduhContinueFlag = false;
    if(sendMapData.size() > 0)
    {
        QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
        int ret = PacketBase::E_NORMAL;
        while (i != sendMapData.constEnd()) {
            int id = i.key();
            QByteArray data = i.value();
            ret = PacketProcBase(sock, data, id);

#if FEATURE_KECO_AUTHENTICATION_MODE
            if (ret == PacketBase::E_NORMAL || ret == PacketBase::E_NAK)
#else
            // 서버 과부하 issue로 NAk 수신시 다음 차수에 데이터 재 전송 하도록 임시 조치함.
            if (ret == PacketBase::E_NORMAL)
#endif
            {
                pduhContinueFlag = true;
                if(m_nMode == PacketBase::E_MODE_VPN)
                    tnoh->resultUpdate(id);
            }
            else if(ret == PacketBase::E_NOT_RECV
                || ret == PacketBase::E_SOCKET_CLOSED
                || ret == PacketBase::E_ERROR)
            {
                delete tnoh;
                return;
            }

            ++i;
        }

        SendEOT(sock);
    }
    else
        pduhContinueFlag = true;

    delete tnoh;

    if (pduhContinueFlag)
    {
        TOFH *tofh = new TOFH(stackCode);
        tofh->generateTransData(true);
        if(tofh->getSize() > 0)
        {
            CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TOFH, true, stackCode);
        }
        else
        {
            TDDH *tddh = new TDDH(stackCode);
            tddh->generateTransData(true);
            if(tddh->getSize() > 0)
            {
                CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TDDH, true, stackCode);
            }
        }
    }
}

void PacketSender::PacketProcTOFH(int sock, bool isDump, QString stackCode)
{
    TOFH *tofh = new TOFH(stackCode);
    tofh->generateTransData(isDump);

    QMap<int, QByteArray> sendMapData = tofh->getSendMapData();
    bool pduhContinueFlag = false;
    if(sendMapData.size() > 0)
    {
        QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
        int ret = PacketBase::E_ERROR;
        while (i != sendMapData.constEnd()) {
            int id = i.key();
            QByteArray data = i.value();
            ret = PacketProcBase(sock, data, id);

            if (ret == PacketBase::E_NORMAL || ret == PacketBase::E_NAK)
            {
                if (isDump)
                    pduhContinueFlag = true;
                if(m_nMode == PacketBase::E_MODE_VPN)
                    (isDump)?tofh->resultUpdateDumpTable(id):tofh->resultUpdate(id);
            }
            else if(ret == PacketBase::E_NOT_RECV
                || ret == PacketBase::E_SOCKET_CLOSED
                || ret == PacketBase::E_ERROR)
            {
                delete tofh;
                return;
            }

            ++i;
        }

        SendEOT(sock);
    }
    else
        pduhContinueFlag = true;

    delete tofh;

    if(isDump && pduhContinueFlag)
    {
        TDDH *tddh = new TDDH(stackCode);
        tddh->generateTransData(true);
        if(tddh->getSize() > 0)
        {
            CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TDDH, true, stackCode);
        }
    }
}


void PacketSender::PacketProcTDDH(int sock, bool isDump, QString stackCode)
{
    TDDH *tddh = new TDDH(stackCode);
    tddh->generateTransData(isDump);

    QMap<int, QByteArray> sendMapData = tddh->getSendMapData();
    if(sendMapData.size() > 0)
    {
        QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
        int ret = PacketBase::E_ERROR;
        while (i != sendMapData.constEnd()) {
            int id = i.key();
            QByteArray data = i.value();
            ret = PacketProcBase(sock, data, id);

            if (ret == PacketBase::E_NORMAL || ret == PacketBase::E_NAK)
            {
                if(m_nMode == PacketBase::E_MODE_VPN)
                    tddh->resultUpdate(id);
            }
            else if(ret == PacketBase::E_NOT_RECV
                || ret == PacketBase::E_SOCKET_CLOSED
                || ret == PacketBase::E_ERROR)
            {
                delete tddh;
                return;
            }

            ++i;
        }

        SendEOT(sock);
    }

    delete tddh;
}


void PacketSender::PacketProcTFDH(int sock)
{
    TDAH *tfdh = new TDAH();
    tfdh->generateTfdhTransData();
    QMap<int, QByteArray> sendMapData = tfdh->getSendMapData();
    if(sendMapData.size() > 0)
    {
        QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
        int ret = PacketBase::E_ERROR;
        while (i != sendMapData.constEnd()) {
            int id = i.key();
            QByteArray data = i.value();
            ret = PacketProcBase(sock, data, id);

#if FEATURE_KECO_AUTHENTICATION_MODE
            if (ret == PacketBase::E_NORMAL || ret == PacketBase::E_NAK)
#else
            // 서버 과부하 issue로 NAk 수신시 다음 차수에 데이터 재 전송 하도록 임시 조치함.
            if(ret == PacketBase::E_NORMAL)
#endif
            {
                if(m_nMode == PacketBase::E_MODE_VPN)
                    tfdh->resultUpdate(id);
            }
            else if(ret == PacketBase::E_NOT_RECV
                || ret == PacketBase::E_SOCKET_CLOSED
                || ret == PacketBase::E_ERROR)
            {
                delete tfdh;
                return;
            }

            ++i;
        }

        SendEOT(sock);
    }

    delete tfdh;
}

void PacketSender::PacketProcTCN2(int sock, QString stackCode)
{
    TCN2 *tcn2 = new TCN2(stackCode);
    QMap<int, QByteArray> sendMapData = tcn2->getSendMapData();
    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
    int ret = PacketBase::E_ERROR;
    while (i != sendMapData.constEnd()) {
        int id = i.key();
        QByteArray data = i.value();
        ret = PacketProcBase(sock, data, id);

        if(ret == PacketBase::E_NOT_RECV
            || ret == PacketBase::E_SOCKET_CLOSED
            || ret == PacketBase::E_ERROR)
        {
            delete tcn2;
            return;
        }

        ++i;
    }

    SendEOT(sock);

    delete tcn2;
}
