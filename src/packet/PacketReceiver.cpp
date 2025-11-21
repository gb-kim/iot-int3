#include "PacketReceiver.h"
#include "ClientObject.h"
#include "GlobalVariable.h"

PacketReceiver::PacketReceiver(int socket, char* recvData, int len, int mode)
{
    m_nSocketFD = socket;
    PacketProcRecvData(m_nSocketFD, recvData, len, mode);
}

void PacketReceiver::PacketProcRecvData(int sock, char* recvData, int len, int mode)
{
    char data[PacketBase::E_READ_BUFF_SIZE] = {0x00, };
    memcpy(data, recvData, sizeof(m_cRecvData));

    qDebug("%s : recv Data : %s, len , %d",QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.z").toStdString().c_str(),data, len);
    PacketParser *parser = new PacketParser(data, len, mode);
    int retCode = parser->isOk();
    if(retCode == PacketParser::E_NONE_ERROR)
    {
        PacketHeader rcData = parser->getHeader();

        switch (rcData.cmd) {
        case dwtype::E_DATA_PFST:   PacketProcPFST(sock, *parser);  break;
        case dwtype::E_DATA_PSEP:   PacketProcPSEP(sock, *parser);  break;
        case dwtype::E_DATA_PTIM:   PacketProcPTIM(sock, *parser);  break;
        case dwtype::E_DATA_PUPG:   PacketProcPUPG(sock, *parser);  break;
        case dwtype::E_DATA_PVER:   PacketProcPVER(sock, *parser);  break;
        case dwtype::E_DATA_PSET:   PacketProcPSET(sock, *parser);  break;
        case dwtype::E_DATA_PFCC:   PacketProcPFCC(sock, *parser);  break;
        case dwtype::E_DATA_PAST:   PacketProcPAST(sock, *parser);  break;
        case dwtype::E_DATA_PFCR:   PacketProcPFCR(sock, *parser);  break;
        case dwtype::E_DATA_PFRS:   PacketProcPFRS(sock, *parser);  break;
        case dwtype::E_DATA_PRSI:   PacketProcPRSI(sock, *parser);  break;
        case dwtype::E_DATA_PDUH:   PacketProcPDUH(sock, *parser);  break;
        case dwtype::E_DATA_PDAT:   PacketProcPDAT(sock, *parser);  break;
        case dwtype::E_DATA_PODT:   PacketProcPODT(sock, *parser);  break;
        case dwtype::E_DATA_PCN2:   PacketProcPCN2(sock, *parser);  break;
        case dwtype::E_DATA_PRBT:   PacketProcPRBT(sock);           break;
        default:
            break;
        }
        char *cmd = static_cast<char*>(malloc(len*2+1));
        m_dbMngr->hexString(cmd, recvData, len);
        QStringList qryList;
        qryList.append(QString("INSERT INTO HISTORY (_datetime, _rawData)"
                               " VALUES (%1, '%2')")
                       .arg(QDateTime::currentDateTime().toString("yyMMddhhmmss")).arg(cmd));
        m_dbMngr->executeQuery(qryList);
        free(cmd);
    }
    else
    {
        QByteArray NAK;
        NAK.append(dwtype::E_CODE_NAK);
        PacketProcBase(sock, NAK, -1);
        qDebug() << Q_FUNC_INFO << __LINE__ << "recvData Error!! : " << retCode;
    }

    delete parser;
}

void PacketReceiver::PacketProcPFST(int sock, PacketParser parser)
{
    PFST *pfst = new PFST(parser);
    QByteArray sendData;
    sendData.append(dwtype::E_CODE_ACK);
    PacketProcBase(sock, sendData);
    
    QString stackCode = QString::fromStdString(parser.getStack());
    CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2, false, stackCode);

    delete pfst;
}

void PacketReceiver::PacketProcPSEP(int sock, PacketParser parser)
{
    if(!GVAR->GetRemoteStatus())
    {
        GVAR->SetRemoteStatus(true);
        PSEP *psep = new PSEP(parser);
        QByteArray sendData;
        sendData.append(dwtype::E_CODE_ACK);
        PacketProcBase(sock, sendData);
        // 패스워드 변경 후 TCNG 전송 필요
        CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2);

        delete psep;
        GVAR->SetRemoteStatus(false);
    }
    else
    {
        QByteArray NAK;
        NAK.append(dwtype::E_CODE_NAK);
        PacketProcBase(sock, NAK, -1);
    }
}

void PacketReceiver::PacketProcPTIM(int sock, PacketParser parser)
{
    if(!GVAR->GetRemoteStatus())
    {
        GVAR->SetRemoteStatus(true);
        QByteArray sendData;
        sendData.append(dwtype::E_CODE_ACK);
        PacketProcBase(sock, sendData);

        PTIM *ptim = new PTIM(parser);
        delete ptim;
        GVAR->SetRemoteStatus(false);
    }
    else
    {
        QByteArray NAK;
        NAK.append(dwtype::E_CODE_NAK);
        PacketProcBase(sock, NAK, -1);
    }
}

void PacketReceiver::PacketProcPUPG(int sock, PacketParser parser)
{
    if(!GVAR->GetRemoteStatus())
    {
        GVAR->SetRemoteStatus(true);
        QByteArray sendData;
        sendData.append(dwtype::E_CODE_ACK);
        PacketProcBase(sock, sendData);

        PUPG* pupg = new PUPG(parser);
        delete pupg;

        // reboot 예정이므로 다음 PUPG가 못들어오게 유지
        // 파일을 못받아왔을 경우 PUPG 내부에서 false 처리
        // GVAR->SetRemoteStatus(false);
    }
    else
    {
        QByteArray NAK;
        NAK.append(dwtype::E_CODE_NAK);
        PacketProcBase(sock, NAK, -1);
    }
}

void PacketReceiver::PacketProcPVER(int sock, PacketParser parser)
{
    QString stackCode = QString::fromStdString(parser.getStack());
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

void PacketReceiver::PacketProcPSET(int sock, PacketParser parser)
{
    if(!GVAR->GetRemoteStatus())
    {
        GVAR->SetRemoteStatus(true);
    //    PTIM *ptim =  new PTIM(parser);
    //    QByteArray sendData;
    //    sendData.append(dwtype::E_CODE_ACK);
    //    PacketProcBase(sock, sendData);

        QByteArray sendData;
        sendData.append(dwtype::E_CODE_ACK);
        PacketProcBase(sock, sendData);

        PSET *pset =  new PSET(parser);

        delete pset;
        GVAR->SetRemoteStatus(false);
    }
    else
    {
        QByteArray NAK;
        NAK.append(dwtype::E_CODE_NAK);
        PacketProcBase(sock, NAK, -1);
    }
}

void PacketReceiver::PacketProcPFCC(int sock, PacketParser parser)
{
    PFCC *pfcc = new PFCC(parser);
    QByteArray sendData;
    if(pfcc->isSucc())
        sendData.append(dwtype::E_CODE_ACK);
    else
        sendData.append(dwtype::E_CODE_NAK);

    PacketProcBase(sock, sendData);

    // 시설코드 변경 후 TCNG 전송 필요
    QString stackCode = QString::fromStdString(parser.getStack());
    CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2, false, stackCode);

    delete pfcc;
}

void PacketReceiver::PacketProcPAST(int sock, PacketParser parser)
{
    PAST *past = new PAST(parser);
    QByteArray sendData;
    if(past->isSucc())
        sendData.append(dwtype::E_CODE_ACK);
    else
        sendData.append(dwtype::E_CODE_NAK);

    PacketProcBase(sock, sendData);

    QString stackCode = QString::fromStdString(parser.getStack());
    CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2, false, stackCode);

    delete past;
}

void PacketReceiver::PacketProcPFCR(int sock, PacketParser parser)
{
    QString stackCode = QString::fromStdString(parser.getStack());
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

void PacketReceiver::PacketProcPFRS(int sock, PacketParser parser)
{
    QString stackCode = QString::fromStdString(parser.getStack());
    PFRS *pfrs = new PFRS(parser);
    QByteArray sendData;
    if(pfrs->isSucc())
        sendData.append(dwtype::E_CODE_ACK);
    else
        sendData.append(dwtype::E_CODE_NAK);

    PacketProcBase(sock, sendData);
    CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TFCR, true, stackCode);

    delete pfrs;
}

void PacketReceiver::PacketProcPRSI(int sock, PacketParser parser)
{
    if(!GVAR->GetRemoteStatus())
    {
        GVAR->SetRemoteStatus(true);
        PRSI *prsi = new PRSI(parser);
        QByteArray sendData;
        sendData.append(dwtype::E_CODE_ACK);
        PacketProcBase(sock, sendData);
        CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2);

        delete prsi;
        GVAR->SetRemoteStatus(false);
    }
    else
    {
        QByteArray NAK;
        NAK.append(dwtype::E_CODE_NAK);
        PacketProcBase(sock, NAK, -1);
    }
}

void PacketReceiver::PacketProcPDUH(int sock, PacketParser parser)
{
    // 그린링크에서 최대 48시간의 5분/30분 자료를 요청하면
    // 프로토콜 형식상 소켓 연결을 유지한 채로 TDUH를 보내야 하고
    // 675개 자료 기준 TDUH를 처리하는데 약 40초의 시간이 소요된다
    // 그린링크는 PDUH 요청에 30~40초 정도의 Timeout을 기다리고 이후에는 소켓을 닫아버린다
    // 1번 배출구 자료를 다 생성하고 2번 배출구 요청을 처리할 때가 되면 Timeout이 걸려 실패가 뜬다
    // 프로토콜에는 P계열 소켓은 1개만 생성하라 되어있지만
    // 그린링크에서 복수굴뚝에 선택해서 명령을 내리면 거의 동시에 보내는 기능이 있다
    // XGATE Server 소켓이 최대 5개를 select로 비동기 순차적으로 처리하기 때문에
    // 대부분 명령에는 모두 응답은 할 수 있지만 Timeout에 걸리는 상황에서는 다중 요청에 응답을 못한다
    // 그린링크 프로토콜 동작에는 문제 없지만 안정성을 우선하면 현상 유지
    // 병렬로 처리량을 개선하고 싶다면 요청 응답을 Thread로 돌아가게 수정 필요
    PDUH *pduh = new PDUH(parser);
    QString cmdType = pduh->getCmdType();
    QMap<int, QByteArray> sendMapData = pduh->getSendMapData();
    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
    int ret = PacketBase::E_ERROR;
    bool pduhContinueFlag = false;

    while (i != sendMapData.constEnd()) {
        int id = i.key();
        QByteArray data = i.value();
        ret = PacketProcBase(sock, data, id);
#if FEATURE_KECO_AUTHENTICATION_MODE
        if(ret == PacketBase::E_NORMAL || ret == PacketBase::E_NAK)
#else
        if(ret == PacketBase::E_NORMAL)
#endif
        {
            pduhContinueFlag = true;
            pduh->resultUpdate(id);
        }
        else if(ret == PacketBase::E_NOT_RECV
            || ret == PacketBase::E_SOCKET_CLOSED
            || ret == PacketBase::E_ERROR)
        {
            delete pduh;
            return;
        }
#ifndef FEATURE_KECO_AUTHENTICATION_MODE
        else if(ret == PacketBase::E_NAK)
        {
            pduhContinueFlag = true;
        }
#endif
        ++i;
    }

    SendEOT(sock);

    delete pduh;

    sleep(1);

    QString stackCode = QString::fromStdString(parser.getStack());
    if(pduhContinueFlag)
    {
        if (cmdType != "FIV")
        {
            TNOH *tnoh = new TNOH(stackCode);
            tnoh->generateTransData();
            if(tnoh->getSize() > 0)
            {
                CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TNOH, true, stackCode);
            }
            else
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
        else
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
}

void PacketReceiver::PacketProcPDAT(int sock, PacketParser parser)
{
    PDAT *ptat = new PDAT(parser);
    QByteArray sendData;
    sendData.append(dwtype::E_CODE_ACK);
    PacketProcBase(sock, sendData);
    delete ptat;

    QString stackCode = QString::fromStdString(parser.getStack());
    CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2, false, stackCode);
}

void PacketReceiver::PacketProcPODT(int sock, PacketParser parser)
{
    PODT *podt = new PODT(parser);
    QByteArray sendData;
    sendData.append(dwtype::E_CODE_ACK);
    PacketProcBase(sock, sendData);
    delete podt;

    QString stackCode = QString::fromStdString(parser.getStack());
    CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TCN2, false, stackCode);
}

void PacketReceiver::PacketProcPCN2(int sock, PacketParser parser)
{
    QString stackCode = QString::fromStdString(parser.getStack());
    TCN2 *tcn2 = new TCN2(stackCode);
    QMap<int, QByteArray> sendMapData = tcn2->getSendMapData();
    QMap<int, QByteArray>::const_iterator i = sendMapData.constBegin();
    while (i != sendMapData.constEnd()) {
        int id = i.key();
        QByteArray data = i.value();
        (void)PacketProcBase(sock, data, id);
        ++i;
    }
    SendEOT(sock);

    delete tcn2;
}

void PacketReceiver::PacketProcPRBT(int sock)
{
    if(!GVAR->GetRemoteStatus() || (GVAR->GetRemoteIgnoreCount() > dwtype::STACK_MAX))
    {
        GVAR->SetRemoteStatus(true);
        GVAR->resetRemoteIgnoreCount();
        PRBT *prbt = new PRBT();
        QByteArray sendData;
        sendData.append(dwtype::E_CODE_ACK);
        PacketProcBase(sock, sendData);
        delete prbt;

        sleep(2);
#ifdef FEATURE_BOARD_ONLY
        system("reboot");
#endif

        // GVAR->SetRemoteStatus(false);  // reboot
    }
    else
    {
        QByteArray NAK;
        NAK.append(dwtype::E_CODE_NAK);
        PacketProcBase(sock, NAK, -1);
    }
}
