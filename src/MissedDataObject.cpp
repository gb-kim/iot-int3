#include "MissedDataObject.h"
#include <QDateTime>
#include "LogUtil.h"
#include "ClientObject.h"

MissedDataObject::MissedDataObject()
{
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();

    m_stack1_thead = new MinDataQThread(0);
    m_stack2_thead = new MinDataQThread(1);
    m_stack3_thead = new MinDataQThread(2);
    m_stack4_thead = new MinDataQThread(3);

    foreach(auto stack, stackInfo)
    {

        if(stack.stackCode != "")
        {
//            qDebug() << Q_FUNC_INFO << __LINE__ << stack.stackCode << "start";
            switch (stack.id) {
            case 1: m_stack1_thead->start();    break;
            case 2: m_stack2_thead->start();    break;
            case 3: m_stack3_thead->start();    break;
            case 4: m_stack4_thead->start();    break;
            default:
                break;
            }
        }
    }
    
    m_stack1_thead->wait();
    m_stack2_thead->wait();
    m_stack3_thead->wait();
    m_stack4_thead->wait();
}

MissedDataObject::~MissedDataObject()
{
    delete m_stack1_thead;
    delete m_stack2_thead;
    delete m_stack3_thead;
    delete m_stack4_thead;
}

// 호출하는 위치에 따라 진행중 충돌이 발생하니
// 1회성 인스턴스 내부 함수가 아닌
// 계속 유지되는 Thread 객체 안에서 호출해야 한다
void MissedDataObject::createMissedObject()
{
    pthread_attr_t ta;
    pthread_attr_init(&ta);
    pthread_attr_setdetachstate(&ta, PTHREAD_CREATE_DETACHED);
    void *args = NULL;

    pthread_t thread_id;
    int rc;

    rc = pthread_create(&thread_id, &ta, createMO, args);

    if (rc != 0) {
        qDebug() << "createMissedObject() failed...";
    } else {
        qDebug() << "createMissedObject() complete !";
    }
}

void *createMO(void* arg)
{
    Q_UNUSED(arg);
    MissedDataObject missedDataObject;

    return NULL;
}
