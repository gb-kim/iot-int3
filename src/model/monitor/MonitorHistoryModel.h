#ifndef MONITORHISTORYMODEL_H
#define MONITORHISTORYMODEL_H

#include <QObject>

#include "ConfigMngr.h"
#include "dw_types.h"

#include "DBMngr.h"

#include "ConfigMngr.h"

class MonitorHistoryModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int totalCnt READ getTotalCnt NOTIFY totalCntChanged)
    Q_PROPERTY(QStringList datetimeList READ getDatetimeList NOTIFY datetimeListChanged)
    Q_PROPERTY(QStringList directionList READ getDirectionList NOTIFY directionListChanged)
    Q_PROPERTY(QStringList ctxList READ getCtxList NOTIFY ctxListChanged)

public:
    Q_INVOKABLE void readHistoryData();

public:
    explicit MonitorHistoryModel(QObject *parent = nullptr);
    ~MonitorHistoryModel();
    static MonitorHistoryModel* getInstance();

public:
    int getTotalCnt();
    QStringList getDatetimeList();
    QStringList getDirectionList();
    QStringList getCtxList();

private:
    DBMngr* m_dbMngr;

    int m_nTotalCnt;
    QStringList m_arrDateTime;
    QStringList m_arrDirection;
    QStringList m_arrCtx;

signals:
    void totalCntChanged();
    void datetimeListChanged();
    void directionListChanged();
    void ctxListChanged();


};

#endif // MONITORHISTORYMODEL_H
