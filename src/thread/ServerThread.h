#ifndef SERVERTHREAD_H
#define SERVERTHREAD_H

#include <QDateTime>

#include "dw_types.h"
#include "BaseThread.h"
#include "TimeUtil.h"
#include "Server.h"

class ServerThread : public BaseThread, public Server
{
public:
    ServerThread();

public:
    int startThread();

    static ServerThread* getInstance();
    static void* thread_fn(void *arg);

private:
    void Server_thread();

private:

};

#endif // SERVERTHREAD_H
