#include "PSEP.h"
#include "ConfigMngr.h"
#include "CommonModel.h"
#include <QCryptographicHash>

PSEP::PSEP(PacketParser recvData)
{
    st_PSEP psep = recvData.getPSEP();

    unsigned char output[E_PASSWORD_DECRYPT_LEN] = { 0x00, };
    dutil::SEED_CBC_Decrypt((BYTE*)psep.password, E_PASSWORD_DECRYPT_LEN, output);

    {
        qDebug("0x%02X 0x%02X 0x%02X 0x%02X 0x%02X "
               "0x%02X 0x%02X 0x%02X 0x%02X 0x%02X "
               ,output[0] ,output[1] ,output[2] ,output[3] ,output[4]
               ,output[5] ,output[6] ,output[7] ,output[8] ,output[9] );
    }

    QByteArray pw;
    for (int i = 0;i<E_PASSWORD_LEN; i++)
        pw[i] = output[i];
    pw = pw.trimmed();

    st_system_info sysInfo = CONFIG->getSystemInfo();
    sysInfo.pw = pw;
    CommonModel::getInstance()->setPinCode(pw.trimmed());
    CONFIG->setSystemInfoToJson(sysInfo);
}
