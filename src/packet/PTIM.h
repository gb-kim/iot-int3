#ifndef PTIM_H
#define PTIM_H

#include <QDateTime>

#include "PacketParser.h"
#include "PacketType.h"

#include "DBMngr.h"

class PTIM
{
public:
    PTIM(PacketParser recvData);
    ~PTIM();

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

#endif // PTIM_H
