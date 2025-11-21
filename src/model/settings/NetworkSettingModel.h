#ifndef NETWORKMODEL_H
#define NETWORKMODEL_H

#include <QObject>
#include <unistd.h>

#include "IOT_feature.h"

#include "ConfigMngr.h"

class NetworkSettingModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString localIp READ getLocalIp WRITE setLocalIp NOTIFY localIpChanged)
    Q_PROPERTY(QString localPort READ getLocalPort WRITE setLocalPort NOTIFY localPortChanged)
    Q_PROPERTY(QString localMask READ getLocalMask WRITE setLocalMask NOTIFY localMaskChanged)
    Q_PROPERTY(QString localGateway READ getLocalGateway WRITE setLocalGateway NOTIFY localGatewayChanged)

    Q_PROPERTY(QString vpnServerIp READ getVpnServerIp WRITE setVpnServerIp NOTIFY vpnServerIpChanged)
    Q_PROPERTY(QString vpnServerPort READ getVpnServerPort WRITE setVpnServerPort NOTIFY vpnServerPortChanged)

    Q_PROPERTY(QString local2Ip READ getLocal2Ip WRITE setLocal2Ip NOTIFY local2IpChanged)
    Q_PROPERTY(QString local2Port READ getLocal2Port WRITE setLocal2Port NOTIFY local2PortChanged)
    Q_PROPERTY(QString local2Mask READ getLocal2Mask WRITE setLocal2Mask NOTIFY local2MaskChanged)
    Q_PROPERTY(QString local2Gateway READ getLocal2Gateway WRITE setLocal2Gateway NOTIFY local2GatewayChanged)

    Q_PROPERTY(int dcsIndex READ getDcsIndex WRITE setDcsIndex NOTIFY dcsIndexChanged)
    Q_PROPERTY(QString dcsServerIp READ getDcsServerIp WRITE setDcsServerIp NOTIFY dcsServerIpChanged)
    Q_PROPERTY(QString dcsServerPort READ getDcsServerPort WRITE setDcsServerPort NOTIFY dcsServerPortChanged)

public:
    explicit NetworkSettingModel(QObject *parent = nullptr);

    static NetworkSettingModel* getInstance();

public:
    Q_INVOKABLE void loadNetData();
    Q_INVOKABLE void saveData(bool isReset = true);
    Q_INVOKABLE void deleteData();
    Q_INVOKABLE void goToPrevItem();
    Q_INVOKABLE void goToNextItem();
    Q_INVOKABLE int getDcsCount();
    Q_INVOKABLE void initModbusServerIp();
    Q_INVOKABLE void initModbusData(bool isReset = true);

    Q_INVOKABLE bool getVpnPopupStatus();
    Q_INVOKABLE void setVpnPopupStatus(bool val);
    Q_INVOKABLE bool getShowVpnPopup();

    Q_INVOKABLE bool verifyModbusTcpAddr(QString ip, QString port, QString netmask, QString gateway);

private:
    int checkIndex(int type);

    void createInterfaceFile();
    void createRouteTable();
    bool checkIPv4Format(QString addr);

public:
    QString getLocalIp();
    QString getLocalPort();
    QString getLocalMask();
    QString getLocalGateway();

    QString getVpnServerIp();
    QString getVpnServerPort();

    QString getLocal2Ip();
    QString getLocal2Port();
    QString getLocal2Mask();
    QString getLocal2Gateway();

    int getDcsIndex();
    QString getDcsServerIp();
    QString getDcsServerPort();

    void setShowVpnPopup();

public slots:
    void setLocalIp(QString val);
    void setLocalPort(QString val);
    void setLocalMask(QString val);
    void setLocalGateway(QString val);

    void setVpnServerIp(QString val);
    void setVpnServerPort(QString val);

    void setLocal2Ip(QString val);
    void setLocal2Port(QString val);
    void setLocal2Mask(QString val);
    void setLocal2Gateway(QString val);

    void setDcsIndex(int val);
    void setDcsServerIp(QString val);
    void setDcsServerPort(QString val);

signals:
    void localIpChanged();
    void localPortChanged();
    void localMaskChanged();
    void localGatewayChanged();

    void vpnServerIpChanged();
    void vpnServerPortChanged();

    void local2IpChanged();
    void local2PortChanged();
    void local2MaskChanged();
    void local2GatewayChanged();

    void dcsIndexChanged();
    void dcsServerIpChanged();
    void dcsServerPortChanged();

private:
    QList<st_net_info> m_netInfo;

    st_net_info m_localInfo;
    st_net_info m_vpnServerInfo;
    st_net_info m_local2Info;

    int m_nDcsCurIndex;
    int m_nDcsPrevIndex;
    QList<st_net_info> m_dcsServerInfo;

    QString m_dcsIp;
    QString m_dcsPort;
    QString m_dcsNetmask;
    QString m_dcsGateway;

    bool m_bIsFirst;
    bool m_bVpnStatus;
    bool m_bVpnPopupStatus;

signals:

};

#endif // NETWORKMODEL_H
