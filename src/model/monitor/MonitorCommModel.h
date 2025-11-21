#ifndef MONITORCOMMMODEL_H
#define MONITORCOMMMODEL_H

#include <QObject>
#include <QDateTime>
#include <QTextStream>
#include <QFile>
#include <QDebug>

class MonitorCommModel : public QObject
{
    Q_OBJECT
private:
    explicit MonitorCommModel(QObject *parent = nullptr);

public:
    Q_INVOKABLE void setSearchDate(QString year, QString mon, QString day);
    Q_INVOKABLE void initLastLine();
    Q_INVOKABLE void readCommData(int line);
    Q_INVOKABLE QString getSearchDate();


public:
    static MonitorCommModel* getInstance();

    void setCommunicationData(QString direction, const char *fmt, int len);
    void recvSlaveData(QString channel, QByteArray data, int type = 0);

private:
    QString m_sSearchDate;
    int m_nLastSeek = 0;
    int m_nLastLine = 0;

signals:
    void appendItem(QString datetime, QString direction, QString data);
    void insertItem(QString datetime, QString direction, QString data);
    void sigRecvSlaveData(QString datetime, QString channel, QString data);

};

#endif // MONITORCOMMMODEL_H
