#ifndef SYSTEMTIMEMODEL_H
#define SYSTEMTIMEMODEL_H

#include <QObject>
#include <QDebug>

#include "DBMngr.h"

#include "IFaceSingleton.h"

class SystemTimeModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString year READ getYear NOTIFY yearChanged)
    Q_PROPERTY(QString mon READ getMon NOTIFY monChanged)
    Q_PROPERTY(QString day READ getDay NOTIFY dayChanged)

    Q_PROPERTY(QString hour READ getHour NOTIFY hourChanged)
    Q_PROPERTY(QString min READ getMin NOTIFY minChanged)
    Q_PROPERTY(QString sec READ getSec NOTIFY secChanged)

    Q_PROPERTY(bool isRunning READ getIsRunning WRITE setIsRunning NOTIFY isRunningChanged)
protected:
    explicit SystemTimeModel(QObject *parent = nullptr);
    ~SystemTimeModel();

public:
    static SystemTimeModel* getInstance();

    Q_INVOKABLE void setSystemTime(int year, int mon, int day, int hour, int min, int sec, bool factorySetting=false);

    QString getYear();
    QString getMon();
    QString getDay();

    QString getHour();
    QString getMin();
    QString getSec();

    bool getIsRunning();

private:
    void procCheckTime(QDateTime setDt);
    void removeUnnecessaryData(QDateTime setDt);
    void createNewUiTable(QDateTime setDt);
    void deleteOldData(QDateTime setDt);

private:
    DBMngr *m_dbMngr;

    QString m_sYear;
    QString m_sMon;
    QString m_sDay;

    QString m_sHour;
    QString m_sMin;
    QString m_sSec;

    bool m_bIsRunning;

public slots:
    void setIsRunning(bool val);

signals:
    void yearChanged();
    void monChanged();
    void dayChanged();
    void hourChanged();
    void minChanged();
    void secChanged();
    void isRunningChanged();
};

#endif // SYSTEMTIMEMODEL_H
