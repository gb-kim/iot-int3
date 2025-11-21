#include "PUPG.h"
#include "ConfigMngr.h"
#include "LogUtil.h"
//#include <QDebug>

PUPG::PUPG(PacketParser recvData)
{
    unsigned char output[E_PUPG_LEN] = { 0x00, };
    st_PUPG pupg = recvData.getPUPG();

    dutil::SEED_CBC_Decrypt((BYTE*)pupg.bodyData, 144, output);

    int offset = 0;
    m_cType = output[offset++];

    for (int i = offset;i<(E_FTP_DOMAIN_LEN+offset); i++)
        m_sDomin = m_sDomin + output[i];
    offset += E_FTP_DOMAIN_LEN;

    for (int i = offset;i<(E_FTP_PORT_LEN+offset); i++)
        m_sPort = m_sPort + output[i];
    offset += E_FTP_PORT_LEN;

    for (int i = offset;i<(E_PATH_LEN+offset); i++)
        m_sPath = m_sPath + output[i];
    offset += E_PATH_LEN;

    for (int i = offset;i<(E_FTP_ID_LEN+offset); i++)
        m_sID = m_sID + output[i];
    offset += E_FTP_ID_LEN;

    for (int i = offset;i<(E_FTP_PW_LEN+offset); i++)
        m_sPW = m_sPW + output[i];
    offset += E_FTP_PW_LEN;

    // **** PUPG 프로토콜에 포함된 통신 서버 IP는 TUPG 통신에만 사용됨.
    for (int i = offset;i<(E_SERVER_IP_LEN+offset); i++)
        m_sServerIp = m_sServerIp + output[i];
    offset += E_SERVER_IP_LEN;

    qDebug() << Q_FUNC_INFO << __LINE__ << "PUPG - IP : " << m_sDomin << ",PORT : " << m_sPort;
    qDebug() << Q_FUNC_INFO << __LINE__ << "PATH : " << m_sPath;
    qDebug() << Q_FUNC_INFO << __LINE__ << "ID : " << m_sID << ", PW : " << m_sPW;
    qDebug() << Q_FUNC_INFO << __LINE__ << "SERVER IP : " << m_sServerIp;

    LOG_DBG1("\n=============== PUGP ===============");
    LOG_DBG1("IP : %s ,PORT : %s", m_sDomin.toStdString().c_str(), m_sPort.toStdString().c_str());
    LOG_DBG1("PATH : %s", m_sPath.toStdString().c_str());
    LOG_DBG1("ID : %s ,pw : %s", m_sID.toStdString().c_str(), m_sPW.toStdString().c_str());
    LOG_DBG1("SERVER IP : %s", m_sServerIp.toStdString().c_str());
    LOG_DBG1("====================================\n");

    system("rm -rf /app/download/*");

//    system("cp /app/bin/SystemConfig.bat /app/bin/SystemConfig.bat.bak");
//    system("cp /app/bin/StackConfig.bat /app/bin/StackConfig.bat.bak");
//    system("cp /app/bin/ItemConfig.bat /app/bin/ItemConfig.bat.bak");
//    system("cp /app/bin/AiConfig.bat /app/bin/AiConfig.bat.bak");

    system("sync");




    CONFIG->setDbBlock();
    sleep(2);

    downloadProgram();

}

PUPG::~PUPG()
{
//    delete(qProc);
}

void PUPG::downloadProgram()
{
    m_bIsDownloaded = false;
//  0. ssh 등록
    regSshKey();

//    1. lftp 이용하여 file download
    getUpdateImage(m_cType);

    if(m_bIsDownloaded)
    {
//        2. download 완료 후 DB update
        updateVersionDBInfo();

//        3. Program Update.
        upgradeProgram();
    }
    else
    {
        CONFIG->setDbUnBlock();
        GVAR->SetRemoteStatus(false);
    }
}

void PUPG::regSshKey()
{
    QString cmd = QString("./reg.sh %1 %2 %3").arg(m_sPort.trimmed()).arg(m_sID.trimmed()).arg(m_sDomin.trimmed());
    qDebug() << cmd;
    system(cmd.toUtf8());
}

void PUPG::getUpdateImage(char type)
{
//    항상 SFPT만 사용 한는 것으로 보임.
    m_qProc = new QProcess;
    connect(m_qProc, SIGNAL(readyReadStandardOutput()), this, SLOT(slotReadyReadStandardOutput()));
    connect(m_qProc, SIGNAL(readyReadStandardError()), this, SLOT(slotReadyReadStandardError()));
    connect(m_qProc, SIGNAL(finished(int, QProcess::ExitStatus)), this, SLOT(slotFinished(int, QProcess::ExitStatus)));
    connect(m_qProc, SIGNAL(error(QProcess::ProcessError)), this, SLOT(slotError(QProcess::ProcessError)));

    QString cmd = QString("lftp sftp://%1 -p %2 -u %3,%4 -e \"set net:timeout 30;set net:max-retries 2;mget %5 -O ../download/;exit;\"")
            .arg(m_sDomin.trimmed()).arg(m_sPort.trimmed()).arg(m_sID.trimmed())
            .arg(m_sPW.trimmed()).arg(m_sPath.trimmed());

    qDebug() << Q_FUNC_INFO << __LINE__ << cmd << type;

    m_qProc->start(cmd);
    m_qProc->waitForFinished();
}

void PUPG::updateVersionDBInfo()
{
    CONFIG->setEtcInfoToJson("TUPG", "1");

    st_system_info sysInfo = CONFIG->getSystemInfo();
    sysInfo.verDate = QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
    sysInfo.tupgOldIp = sysInfo.tupgIp;
    sysInfo.tupgOldPort = sysInfo.tupgPort;
    sysInfo.tupgIp = m_sServerIp;
    sysInfo.tupgPort = "5010";
    CONFIG->setSystemInfoToJson(sysInfo);
}

void PUPG::upgradeProgram()
{
    qDebug() << Q_FUNC_INFO << __LINE__;
    system("./upgrade.sh");
}

void PUPG::slotReadyReadStandardOutput()
{
    QByteArray newData = m_qProc->readAllStandardOutput();
    qDebug() << Q_FUNC_INFO << __LINE__ << newData;
    m_qProc->kill();
}

void PUPG::slotReadyReadStandardError()
{
    QByteArray newData = m_qProc->readAllStandardError();
    qDebug() << Q_FUNC_INFO << __LINE__ << newData;

    if(newData.contains("No such file"))
        m_bIsDownloaded = false;
    else if(newData.contains("file already exists"))
        m_bIsDownloaded = false;
    else
        m_bIsDownloaded = true;

    m_qProc->kill();
}
void PUPG::slotFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    qDebug() << Q_FUNC_INFO << __LINE__ << exitCode << exitStatus;
    if(exitCode == QProcess::NormalExit)
        m_bIsDownloaded = true;

    m_qProc->kill();
}

void PUPG::slotError(QProcess::ProcessError error)
{
    qDebug() << Q_FUNC_INFO << __LINE__ << error;
    m_qProc->kill();
}
