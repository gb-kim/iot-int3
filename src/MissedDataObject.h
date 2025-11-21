#ifndef MISSEDDATAOBJECT_H
#define MISSEDDATAOBJECT_H

#include <pthread.h>
#include "MinDataQThread.h"

#include "IFaceSingleton.h"

#include "PacketType.h"
//#include "TDDD.h"
//#include "TDAT.h"

//#include "TDDH.h"
#include "TOFH.h"

class MissedDataObject
{
public:
    MissedDataObject();
    ~MissedDataObject();

public:
    void setFinishedThread(int id);
    static void createMissedObject();

private:
    MinDataQThread *m_stack1_thead;
    MinDataQThread *m_stack2_thead;
    MinDataQThread *m_stack3_thead;
    MinDataQThread *m_stack4_thead;

};

void *createMO(void* arg);

#endif // MISSEDDATAOBJECT_H
