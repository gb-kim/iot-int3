#ifndef SYSTEMSETTINGMODEL_H
#define SYSTEMSETTINGMODEL_H

#include <QObject>
#include <QDateTime>
#include "IOT_feature.h"
#include "ConfigMngr.h"

class SystemSettingModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString companyCode  READ getCompanyCode WRITE setCompanyCode    NOTIFY companyCodeChanged)
    Q_PROPERTY(QString ntpIp        READ getNtpIp       WRITE setNtpIp          NOTIFY ntpIpChanged)
    Q_PROPERTY(QString ntpPort      READ getNtpPort     WRITE setNtpPort        NOTIFY ntpPortChanged)
    Q_PROPERTY(QString ntpTime      READ getNtpTime     WRITE setNtpTime        NOTIFY ntpTimeChanged)
    Q_PROPERTY(QString gwModel    READ getGwModel   WRITE setGwModel    NOTIFY gwModelChanged)
    Q_PROPERTY(QString version    READ getVersion   NOTIFY versionChanged)
    Q_PROPERTY(QString hash       READ getHash      NOTIFY hashChanged)
    Q_PROPERTY(QString verDate    READ getVerDate   NOTIFY verDateChanged)
    Q_PROPERTY(QString manCode    READ getManCode   NOTIFY manChanged)
    Q_PROPERTY(QString protocol   READ getProtocol  NOTIFY protocolChanged)
    Q_PROPERTY(QStringList usbInfo   READ getUsbInfo  WRITE setUsbInfo NOTIFY usbInfoChanged)
public:
    explicit SystemSettingModel(QObject *parent = nullptr);

    static SystemSettingModel* getInstance();

public:
    Q_INVOKABLE void loadSystemInfo();
    Q_INVOKABLE void loadUsbInfo();
    Q_INVOKABLE void saveData();

public:
    QString getCompanyCode();
    QString getNtpIp();
    QString getNtpPort();
    QString getNtpTime();
    QString getGwModel();
    QString getVersion();
    QString getHash();
    QString getVerDate();
    QString getManCode();
    QString getProtocol();
    QStringList getUsbInfo();



public slots:
    void setCompanyCode(QString val);
    void setNtpIp(QString val);
    void setNtpPort(QString val);
    void setNtpTime(QString val);
    void setGwModel(QString val);
    void setUsbInfo(QStringList val);


signals:
    void companyCodeChanged();
    void ntpIpChanged();
    void ntpPortChanged();
    void ntpTimeChanged();
    void gwModelChanged();
    void versionChanged();
    void hashChanged();
    void verDateChanged();
    void manChanged();
    void protocolChanged();
    void usbInfoChanged();



private:
    st_system_info m_SystemInfo;
    QStringList m_sUsbInfo;

};

#endif // SYSTEMSETTINGMODEL_H
