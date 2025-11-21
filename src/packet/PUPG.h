#ifndef PUPG_H
#define PUPG_H

#include <QObject>
#include <QDateTime>
#include <QProcess>

#include "PacketParser.h"
#include "PacketType.h"
#include "GlobalVariable.h"

#include "SEED128_CBC.h"

class PUPG : public QObject
{
    Q_OBJECT
    enum{
        E_CMD_LEN = 4,
        E_COMPANY_LEN = 7,
        E_STACK_LEN = 3,
        E_TOTAL_LEN = 4,
        E_FTP_TYPE_LEN = 1,
        E_FTP_DOMAIN_LEN = 40,
        E_FTP_PORT_LEN = 5,
        E_PATH_LEN = 50,
        E_FTP_ID_LEN = 10,
        E_FTP_PW_LEN = 10,
        E_SERVER_IP_LEN = 15,
        // 131
    };
    enum { E_PUPG_LEN = E_CMD_LEN + E_COMPANY_LEN + E_STACK_LEN + E_STACK_LEN
            + E_TOTAL_LEN + E_FTP_TYPE_LEN + E_FTP_DOMAIN_LEN + E_FTP_PORT_LEN + E_PATH_LEN
            + E_FTP_ID_LEN + E_FTP_PW_LEN + E_SERVER_IP_LEN };
public:
    PUPG(PacketParser recvData);
    ~PUPG();

private:
    void downloadProgram();
    void regSshKey();
    void getUpdateImage(char type);

    void updateVersionDBInfo();
    void upgradeProgram();

private:
    QProcess *m_qProc;

    char m_cType;
    QString m_sDomin;
    QString m_sPort;
    QString m_sPath;
    QString m_sID;
    QString m_sPW;
    QString m_sServerIp;

    bool m_bIsDownloaded;

public slots:
    void slotReadyReadStandardOutput();
    void slotReadyReadStandardError();
    void slotFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void slotError(QProcess::ProcessError error);
};

#endif // PUPG_H
