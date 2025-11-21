#ifndef HIDDENINITMODEL_H
#define HIDDENINITMODEL_H

#include <QObject>
#include <QProcess>
#include <QDirIterator>
#include <QDebug>
#include <unistd.h>

class HiddenInitModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QStringList versions READ getVersions NOTIFY versionsChanged)
    Q_PROPERTY(int debuggingPort READ getDebuggingPort WRITE setDebuggingPort NOTIFY debuggingPortChanged)

public:
    Q_INVOKABLE void initData(QString Type);
    Q_INVOKABLE void commData(QString type);
    Q_INVOKABLE bool loadVersion();
    Q_INVOKABLE void setUpdateVersion(QString ver);
    Q_INVOKABLE void updateVersion();
    Q_INVOKABLE bool loadFactoryVersion();
    Q_INVOKABLE void factoryUpdateStatus();

    Q_INVOKABLE int currentPrograme();
    Q_INVOKABLE void changePrograme(QString type);

    Q_INVOKABLE int getVersionStatus();

    Q_INVOKABLE bool powermeterStatus();
    Q_INVOKABLE void changePowermeterStatus(bool val);

    Q_INVOKABLE void setDebuggingIpPort(int type);

    Q_INVOKABLE void setAnalogInputOffset();
    Q_INVOKABLE void initAnalogInputOffset();

    Q_INVOKABLE bool getExhibitionMode();
    Q_INVOKABLE void setExhibitionMode(bool mode);

    Q_INVOKABLE int getBaudrate();
    Q_INVOKABLE void setBaudrate(int baudrate);

    Q_INVOKABLE int getSlaveBoardType();
    Q_INVOKABLE void setSlaveBoardType(int type);

    Q_INVOKABLE int getMonitoringType();
    Q_INVOKABLE void setMonitoringType(int type);

    Q_INVOKABLE void terminate();

public:
    explicit HiddenInitModel(QObject *parent = nullptr);
    static HiddenInitModel* getInstance();

    QStringList getVersions();
    int getDebuggingPort();

private:
    bool createDir();

private:
    QString m_strPath;
    QStringList m_versionList;
    QString m_sUpdateVersion;
    int m_nDebuggingPort;
    QProcess* m_qProc;
    int m_nFactoryUpdateStatus;

signals:
    void versionsChanged();
    void debuggingPortChanged();

public slots:
    void setDebuggingPort(int val);
    void slotReadyReadStandardOutput();
    void slotReadyReadStandardError();
    void slotFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void slotError(QProcess::ProcessError error);
};

#endif // HIDDENINITMODEL_H
