#include <string.h>
#include <stdlib.h>
#include "PacketBase.h"
#include "PacketParser.h"
#include "PacketType.h"
#include "GlobalVariable.h"

PacketParser::PacketParser(char* recvData, int len, int mode)
{
    m_pBuf = static_cast<char*>(calloc(static_cast<size_t>(len), sizeof(char)));
    memcpy(m_pBuf, recvData, len);

    if(checkSum(recvData, len))
    {
        m_nErrCode = E_NONE_ERROR;
        parserRecvData(recvData, len, mode);
    }
    else
        m_nErrCode = E_CHECKSUM_ERROR;

    free(m_pBuf);
}

int PacketParser::isOk()
{
    return m_nErrCode;
}

PacketHeader PacketParser::getHeader()
{
    return recvHeader;
}

string PacketParser::getStack()
{
    return recvHeader.stackCode;
}

st_PDUM PacketParser::getPDUM()
{
    return m_PDUM;
}

st_PDUH PacketParser::getPDUH()
{
    return m_PDUH;
}

st_PSEP PacketParser::getPSEP()
{
    return m_PSEP;
}

st_PTIM_PSET PacketParser::getPTIM_PSET()
{
    return m_PTIM_PSET;
}

st_PUPG PacketParser::getPUPG()
{
    return m_PUPG;
}

st_PFCC PacketParser::getPFCC()
{
    return m_PFCC;
}

list<st_PAST> PacketParser::getPAST()
{
    return m_PAST;
}

list<st_PFRS> PacketParser::getPFRS()
{
    return m_PFRS;
}

st_PRSI PacketParser::getPRSI()
{
    return m_PRSI;
}

st_PDAT PacketParser::getPDAT()
{
    return m_PDAT;
}

st_PODT PacketParser::getPODT()
{
    return m_PODT;
}

bool PacketParser::checkSum(char* recvData, int len)
{
    bool ret = false;
    char *pData = static_cast<char*>(calloc(static_cast<size_t>(len-2), sizeof(char)));
    memcpy(pData, recvData, len-2);

    unsigned short chkSum = dutil::getCRC16(pData, len-2);
    char chk[2] = {0x00,};
    chk[0] = (chkSum & 0xFFFF) >> 8;
    chk[1] = (chkSum & 0x00FF);

//    qDebug("chkeSum [%02X%02X][%02X%02X]", chk[0], chk[1], recvData[len-2], recvData[len-1]);

    if((chk[0] == recvData[len - 2])
            && (chk[1] == recvData[len - 1]))
    {
        ret = true;
    }

    free(pData);
    return  ret;
}

char* PacketParser::getBodyData()
{
    return bodyData;
}

void PacketParser::parserRecvData(char* recvData, int len, int mode)
{
    int offset = 0;
    char cmd[4] = {0x00,};
    char companyCode[7];
    char stackCode[3];
    char cLen[4];
//    char *body;

    memcpy(cmd, recvData, sizeof(cmd));
    offset+= sizeof(cmd); //  PDUM

    memset(companyCode, 0x00, sizeof(companyCode));
    memcpy(companyCode, &recvData[offset], sizeof(companyCode));
    offset+= sizeof(companyCode); //  1100001

    memset(stackCode, 0x00, sizeof(stackCode));
    memcpy(stackCode, &recvData[offset], sizeof(stackCode));
    offset+= sizeof(stackCode); //  001

    memset(cLen, 0x00, sizeof(cLen));
    memcpy(cLen, &recvData[offset], sizeof(cLen));
    offset+= sizeof(cLen); //  __58

//    int bodyLen = len - (offset+2);
//    body = static_cast<char*>(calloc(static_cast<size_t>(bodyLen), sizeof(char)));
//    memcpy(body, &recvData[offset], sizeof (bodyLen));

    string str;
    for (int i = 0;i<(int)sizeof(cmd); i++)
        str = str + cmd[i];

    recvHeader.companyCode.assign(companyCode);
    recvHeader.stackCode.assign(stackCode);

    recvHeader.companyCode = recvHeader.companyCode.substr(0,7);
    recvHeader.stackCode = recvHeader.stackCode.substr(0,3);
    recvHeader.len = len;

    GVAR->SetRemoteStack(recvHeader.stackCode);

    if(mode == PacketBase::E_MODE_DCS)
    {
        // V 3.0
        if(str == "PDUH")
        {
            recvHeader.cmd = dwtype::E_DATA_PDUH;
            memcpy(m_PDUM.beginDateTime, &recvData[offset], sizeof(m_PDUM.beginDateTime));
            offset+= sizeof(m_PDUM.beginDateTime); //  YYMMDDhhmm

            memcpy(m_PDUM.endDateTime, &recvData[offset], sizeof(m_PDUM.endDateTime));
            offset+= sizeof(m_PDUM.beginDateTime); //  YYMMDDhhmm
        }
        else
            m_nErrCode = E_CMD_PERMISSION_DENIED_ERROR;
    }
    else
    {
        if(str == "PFST")
        {
            recvHeader.cmd = dwtype::E_DATA_PFST;
            memcpy(bodyData, &recvData[offset], sizeof(bodyData));
        }
        else if(str == "PSEP")
        {
            recvHeader.cmd = dwtype::E_DATA_PSEP;
            memcpy(m_PSEP.password, &recvData[offset], sizeof(m_PSEP.password));
        }
        else if(str == "PTIM")
        {
            recvHeader.cmd = dwtype::E_DATA_PTIM;
            memcpy(m_PTIM_PSET.serverTime, &recvData[offset], sizeof(m_PTIM_PSET.serverTime));
        }
        else if(str == "PUPG")
        {
            recvHeader.cmd = dwtype::E_DATA_PUPG;
            memset(m_PUPG.bodyData, 0x00, sizeof(m_PUPG.bodyData));
            memcpy(m_PUPG.bodyData, &recvData[offset], sizeof(m_PUPG.bodyData));
        }
        else if(str == "PVER")
        {
            recvHeader.cmd = dwtype::E_DATA_PVER;
        }
        else if(str == "PSET")
        {
            recvHeader.cmd = dwtype::E_DATA_PSET;
            memcpy(m_PTIM_PSET.serverTime, &recvData[offset], sizeof(m_PTIM_PSET.serverTime));
        }
        else if(str == "PFCC")
        {
            recvHeader.cmd = dwtype::E_DATA_PFCC;
            memcpy(m_PFCC.prevFacCode, &recvData[offset], sizeof(m_PFCC.prevFacCode));
            offset+=sizeof(m_PFCC.prevFacCode);

            memcpy(m_PFCC.setFacCode, &recvData[offset], sizeof(m_PFCC.setFacCode));

        }
        else if(str == "PAST")
        {
            recvHeader.cmd = dwtype::E_DATA_PAST;
            // char cLen[2] = {0x00,};
            char cLen[3] = {0x00,};
            
            // memcpy(cLen, &recvData[offset], sizeof(cLen));
            memcpy(cLen, &recvData[offset], 2);
            cLen[2] = '\0';
            offset += 2;
            int count = atoi(cLen);

            m_PAST.clear();

            for(int i=0;i<count;i++)
            {
                st_PAST tmp;
                memcpy(tmp.facCode, &recvData[offset], sizeof(tmp.facCode));
                offset += sizeof(tmp.facCode);

                tmp.itemCode = recvData[offset++];

                char tmpBuff[6] = {0x00,};
                memcpy(tmpBuff, &recvData[offset], sizeof(tmpBuff));
                offset += sizeof(tmpBuff);
                tmp.min = atof(tmpBuff);

                memset(tmpBuff, 0x00, sizeof(tmpBuff));
                memcpy(tmpBuff, &recvData[offset], sizeof(tmpBuff));
                offset += sizeof(tmpBuff);
                tmp.max = atof(tmpBuff);

                memset(tmpBuff, 0x00, sizeof(tmpBuff));
                memcpy(tmpBuff, &recvData[offset], sizeof(tmpBuff));
                offset += sizeof(tmpBuff);
                tmp.stdMin = atof(tmpBuff);

                qDebug() << Q_FUNC_INFO << __LINE__ << tmp.facCode << tmp.min << tmp.max << tmp.stdMin;

                m_PAST.push_back(tmp);
            }
        }
        else if(str == "PFCR")
        {
            recvHeader.cmd = dwtype::E_DATA_PFCR;
        }
        else if(str == "PFRS")
        {
            recvHeader.cmd = dwtype::E_DATA_PFRS;
            // char cLen[2] = {0x00,};
            char cLen[3] = {0x00,};

            memcpy(cLen, &recvData[offset], 2);
            cLen[2] = '\0';
            offset += 2;

            int count = atoi(cLen);

            m_PFRS.clear();

            for(int i=0;i<count;i++)
            {
                st_PFRS tmp;
                memcpy(tmp.dischargeCode, &recvData[offset], sizeof(tmp.dischargeCode));
                offset+=sizeof(tmp.dischargeCode);

                memcpy(tmp.preventionCode, &recvData[offset], sizeof(tmp.preventionCode));
                offset+=sizeof(tmp.preventionCode);

                m_PFRS.push_back(tmp);
            }
        }
        else if(str == "PRSI")
        {
            recvHeader.cmd = dwtype::E_DATA_PRSI;
            memcpy(m_PRSI.serverIp, &recvData[offset], sizeof(m_PRSI.serverIp));
        }

        // V 3.0
        else if((str == "PDUH") || (str == "PDUM"))
        {
            recvHeader.cmd = dwtype::E_DATA_PDUH;
            memcpy(m_PDUH.type, &recvData[offset], sizeof(m_PDUH.type));
            offset+= sizeof(m_PDUH.type); //  FIV / HAF / ALL

            memcpy(m_PDUH.beginDateTime, &recvData[offset], sizeof(m_PDUH.beginDateTime));
            offset+= sizeof(m_PDUH.beginDateTime); //  YYMMDDhhmm

            memcpy(m_PDUH.endDateTime, &recvData[offset], sizeof(m_PDUH.endDateTime));
            offset+= sizeof(m_PDUH.endDateTime); //  YYMMDDhhmm
        }
        else if(str == "PDAT")
        {
            recvHeader.cmd = dwtype::E_DATA_PDAT;
            m_PDAT.sendType = recvData[offset];
            qDebug() << Q_FUNC_INFO << __LINE__ << recvData;
            qDebug() << Q_FUNC_INFO << __LINE__ << m_PDAT.sendType;
        }
        else if(str == "PODT")
        {
            recvHeader.cmd = dwtype::E_DATA_PODT;
            memcpy(m_PODT.disWaitTime, &recvData[offset], sizeof(m_PODT.disWaitTime));
            offset+= sizeof(m_PODT.disWaitTime); //  YYMMDDhhmm

            memcpy(m_PODT.prevWaitTime, &recvData[offset], sizeof(m_PODT.prevWaitTime));
            offset+= sizeof(m_PODT.prevWaitTime); //  YYMMDDhhmm

            qDebug() << Q_FUNC_INFO << __LINE__ << recvData;
            qDebug() << Q_FUNC_INFO << __LINE__ << m_PODT.disWaitTime;
            qDebug() << Q_FUNC_INFO << __LINE__ << m_PODT.prevWaitTime;
        }
        else if((str == "PCN2") || (str == "PCNG"))
            recvHeader.cmd = dwtype::E_DATA_PCN2;
        else if(str == "PRBT")
            recvHeader.cmd = dwtype::E_DATA_PRBT;
    }
}
