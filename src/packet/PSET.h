#ifndef PSET_H
#define PSET_H

#include <QDateTime>

#include "PacketParser.h"
#include "PacketType.h"

#include "DBMngr.h"

#include "IFaceSingleton.h"

class PSET
{
public:
    PSET(PacketParser recvData);
    ~PSET();

private:
    void setDateTime(QString datetime);

    void procCheckTime(QDateTime setDt);

    void removeUnnecessaryData(QDateTime setDt);

    void createNewUiTable(QDateTime setDt);
    void deleteOldData(QDateTime setDt);

private:
    QString m_sDateTime;
    DBMngr *m_dbMngr;
};

#endif // PSET_H
