#ifndef CLIENTOBJECT_H
#define CLIENTOBJECT_H

#pragma once

#include <stdint.h>
#include <mutex>
#include "dw_types.h"
#include <QString>
#include <QByteArray>
#include <QMap>
#include <QDateTime>
#include <QList>

#include "IOT_feature.h"

#include "ClientThread.h"
#include "ConfigMngr.h"

#define CLIENT        ClientObject::GetInstance()

typedef struct
{
    int type = -1;
    bool isDump = false;
    QString stackCode = "";
} st_trigger_queue;

class ClientObject
{
    // (5) 게이트웨이와 관제서버간 연결소켓 사용제한 (3개 이하)
#if FEATURE_KECO_AUTHENTICATION_MODE
    enum { E_VPN_CLIENT_LIMIT = 1 };
#else
    enum { E_VPN_CLIENT_LIMIT = 2 };
#endif
    enum {
        E_DEST_VPN = 0,
        E_DEST_DCS,
    };

public:
    ClientObject();
    ~ClientObject();

    void init();
    void updateKecoServerIp(QString ip);

    bool setSendEvent(int dest, int type, bool isDump = false, QString stackCode = "");
    st_trigger_queue getSendEvent(int dest);



public:
    static ClientObject* GetInstance();

private:
    QMutex m_mutex;
    static ClientObject*    m_pInstance;

    QList<st_trigger_queue> m_vpn_queue;
    QList<st_trigger_queue> m_dcs_queue;

    QList<ClientThread*> m_vpn_client;
    QList<ClientThread*> m_dcs_client;

};

#endif // CLIENTOBJECT_H
