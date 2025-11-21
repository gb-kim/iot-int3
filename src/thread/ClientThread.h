#ifndef CLIENTTHREAD_H
#define CLIENTTHREAD_H

#include <QTime>
#include <string>
#include <QMap>
#include <QByteArray>

#include "dw_types.h"
#include "BaseThread.h"
#include "TimeUtil.h"
#include "Client.h"

class ClientThread : public BaseThread, public Client
{
    enum{   E_RETRY_CNT = 2 };
public:
    ClientThread();
    ~ClientThread();

public:
    int startThread();

    static ClientThread* getInstance();
    static void* thread_fn(void *arg);

    void setId(QString id);

private:
    void client_thread();

private:
    QString m_threadId;
    int m_nFailCnt;
};

#endif // CLIENTTHREAD_H
