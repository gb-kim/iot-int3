#include "ModbusTcpSlaveThread.h"
#include "ConfigMngr.h"
#include "CRC16_MODBUS.h"
#include "GlobalVariable.h"
#include "ConfigMngr.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>

ModbusTcpSlaveThread::ModbusTcpSlaveThread()
{
    MB_BIT_ADDRESS              = 0x100;
    MB_BIT_NB                   = 0;
    MB_INPUT_BIT_ADDRESS        = 0x200;
    MB_INPUT_BIT_NB             = 0;
    MB_REGISTERS_ADDRESS        = 0x1000;  // holding reg addr (read-write reg)
    MB_REGISTERS_NB             = 10;      // number of holding reg
    MB_INPUT_REGISTERS_ADDRESS  = 0x0001;  // input reg addr (read only reg)
    MB_INPUT_REGISTERS_NB       = 100;      // number of input reg

    m_pModbusCtx = nullptr;
    m_pInputRegister = nullptr;
    m_nSocket = -1;

    m_sModbusLocalIp = "";
    m_nModbusLocalPort = 502;

    qDebug("libmodbus version: %s\n", LIBMODBUS_VERSION_STRING);
    qDebug("Linked with libmodbus version: %d.%d.%d\n",
           libmodbus_version_major,
           libmodbus_version_minor,
           libmodbus_version_micro);
}

ModbusTcpSlaveThread::~ModbusTcpSlaveThread()
{
    modbus_mapping_free(m_pModbusMapping);
    free(m_pQuery);
    modbus_close(m_pModbusCtx);
    modbus_free(m_pModbusCtx);
}

bool ModbusTcpSlaveThread::initModbusServer()
{
    bool ret = false;
    QList<st_net_info> netInfo = ConfigMngr::getInstance()->getNetworkInfo();


    foreach (auto net, netInfo)
    {
        if(net.dest == ConfigMngr::E_LOCAL_IP_2)
        {
            if(CONFIG->getMonitoringMode() == 1)
            {
                qDebug() << Q_FUNC_INFO << __LINE__ << "MODBUS TCP SERVER : " << net.ip  << ", PORT : " << net.port
                         << ", NETMASK : "<< net.netmask << ", GATEWAY : " << net.gateway;
                m_sModbusLocalIp = net.ip;
                m_nModbusLocalPort = net.port.toUInt();
            }
        }
    }

    if(m_sModbusLocalIp != "")
    {
        m_pModbusCtx = modbus_new_tcp(m_sModbusLocalIp.toStdString().c_str(), m_nModbusLocalPort);
        m_pQuery = (uint8_t *)malloc(MODBUS_TCP_MAX_ADU_LENGTH);
    //    int header_length = modbus_get_header_length(m_pModbusCtx);

        modbus_set_debug(m_pModbusCtx, TRUE);

#if FEATURE_ARM_TARGET_BOARD // fixed, ubuntu build error.
        m_pModbusMapping = modbus_mapping_new_start_address(MB_BIT_ADDRESS,
                                                      MB_BIT_NB,
                                                      MB_INPUT_BIT_ADDRESS,
                                                      MB_INPUT_BIT_NB,
                                                      MB_REGISTERS_ADDRESS,
                                                      MB_REGISTERS_NB,
                                                      MB_INPUT_REGISTERS_ADDRESS,
                                                      MB_INPUT_REGISTERS_NB);


#else
        m_pModbusMapping = modbus_mapping_new(
            MB_BIT_ADDRESS + MB_BIT_NB,
            MB_INPUT_BIT_ADDRESS + MB_INPUT_BIT_NB,
            MB_REGISTERS_ADDRESS + MB_REGISTERS_NB,
            MB_INPUT_REGISTERS_ADDRESS + MB_INPUT_REGISTERS_NB);
#endif

        if (m_pModbusMapping == NULL) {
            fprintf(stderr, "Failed to allocate the mapping: %s\n", modbus_strerror(errno));
            modbus_free(m_pModbusCtx);
            return ret;
        }


        m_pInputRegister = m_pModbusMapping->tab_input_registers;

        m_nSocket = modbus_tcp_listen(m_pModbusCtx, 1);
        modbus_tcp_accept(m_pModbusCtx, &m_nSocket);

        ret = true;
    }
    return ret;
}

void ModbusTcpSlaveThread::initInputRegData()
{
    for(int i = 0;i<MB_INPUT_REGISTERS_NB; i++) {
        m_pInputRegister[i] = 0x00;
    }
}

void ModbusTcpSlaveThread::setInputRegData()
{
    QMap<int, int> mbSendData = GVAR->GetModbusSendData();
    for (auto i = mbSendData.cbegin(), end = mbSendData.cend(); i != end; ++i)
    {
        m_pInputRegister[i.key()] = i.value();
    }
}

void ModbusTcpSlaveThread::flushTcpSocket()
{
    close(m_nSocket);
    m_nSocket = modbus_tcp_listen(m_pModbusCtx, 1);
    modbus_tcp_accept(m_pModbusCtx, &m_nSocket);
    modbus_set_debug(m_pModbusCtx, true);
}

void ModbusTcpSlaveThread::run()
{
    qDebug("ModbusTcpSlaveThread thread has been started.\r\n");

    int32_t   rc = -1;

    bool isStarted = initModbusServer();

    if(isStarted)
    {
        initInputRegData();
        modbus_set_debug(m_pModbusCtx, true);
    }

    while(isStarted)
    {
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(modbus_get_socket(m_pModbusCtx),&rfds);

        struct timeval timeout;
        timeout.tv_sec = 5;
        timeout.tv_usec = 0;

        rc = select(modbus_get_socket(m_pModbusCtx) + 1, &rfds, NULL, NULL, &timeout);
        if (rc > 0 && FD_ISSET(modbus_get_socket(m_pModbusCtx), &rfds))
        {
            int len = modbus_receive(m_pModbusCtx, m_pQuery);
            if(len > 0)
            {
                setInputRegData();

                rc = modbus_reply(m_pModbusCtx, m_pQuery, rc, m_pModbusMapping);
                if (rc == -1) {
                    qDebug("reply error!");
                }
            }
            else
            {
                flushTcpSocket();
            }
        }
        else
        {
            flushTcpSocket();
        }

        if(CONFIG->isChangedItemInfo(0x10))
            initInputRegData();
    }
}
