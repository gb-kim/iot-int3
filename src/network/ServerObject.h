#ifndef SERVEROBJECT_H
#define SERVEROBJECT_H

#pragma once

#include <stdint.h>
#include <mutex>
#include "dw_types.h"
#include <QString>

#include "IOT_feature.h"
#include "ServerThread.h"
#include "ConfigMngr.h"

#define SERVER        ServerObject::GetInstance()

class ServerObject
{
public:
    ServerObject();
    ~ServerObject();

    void init();

public:
    static ServerObject* GetInstance();

private:
    static ServerObject*    m_pInstance;
    std::mutex                m_mutex;

    ServerThread vpn;
    ServerThread dcs;
};

#endif // SERVEROBJECT_H
