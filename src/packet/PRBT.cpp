#include "PRBT.h"
#include <unistd.h>

PRBT::PRBT()
{
    CONFIG->setDbBlock();
    CONFIG->setEtcInfoToJson("PRBT", "1");
}

PRBT::~PRBT()
{

}
