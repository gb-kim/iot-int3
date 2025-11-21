#ifndef MISC_UTIL_H
#define MISC_UTIL_H

#include "dw_types.h"
#include <string>
#include <QStringList>

using namespace std;

namespace dutil
{

    // util functions implemented with posix standard api


    // QT dedicated functions
    QStringList GetAvailableSerialPorts();

}

#endif //MISC_UTIL_H
