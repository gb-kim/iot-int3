#include "PRSI.h"
#include "ConfigMngr.h"
#include "ClientObject.h"

PRSI::PRSI(PacketParser recvData)
{
    st_PRSI prsi = recvData.getPRSI();

    unsigned char output[E_SEED_128_INPUT_LEN] = { 0x00, };
    dutil::SEED_CBC_Decrypt((BYTE*)prsi.serverIp, E_SEED_128_OUTPUT_LEN, output);

    {
        qDebug("0x%02X 0x%02X 0x%02X 0x%02X 0x%02X "
               "0x%02X 0x%02X 0x%02X 0x%02X 0x%02X "
               "0x%02X 0x%02X 0x%02X 0x%02X 0x%02X "
               "0x%02X"
               ,output[0] ,output[1] ,output[2] ,output[3] ,output[4]
               ,output[5] ,output[6] ,output[7] ,output[8] ,output[9]
               ,output[10] ,output[11] ,output[12] ,output[13] ,output[14]
               ,output[15]);
    }

    QString serverIp;
    for(int i=0;i<E_SEED_128_INPUT_LEN-1;i++)
        serverIp = serverIp + output[i];

    QList<st_net_info> netInfo = CONFIG->getNetworkInfo();

    for(int i=0;i<netInfo.length();i++)
    {
        if(netInfo[i].dest == ConfigMngr::E_LOCAL_VPN_SERVER)
        {
            netInfo[i].ip = serverIp.trimmed();
            break;
        }
    }

    CONFIG->setNetworkInfoToJson(netInfo, false);

    ClientObject::GetInstance()->updateKecoServerIp(serverIp.trimmed());

}
