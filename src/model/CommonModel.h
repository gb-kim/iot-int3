#ifndef COMMONMODEL_H
#define COMMONMODEL_H

#include <mutex>
#include <QObject>
#include "TimeUtil.h"
#include "IOT_feature.h"
#include "GlobalVariable.h"

class CommonModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString pageName    READ getPageName    WRITE setPageName    NOTIFY pageNameChanged)
    Q_PROPERTY(QString pinCode     READ getPinCode     WRITE setPinCode     NOTIFY pinCodeChanged)
    Q_PROPERTY(QString usbRoot     READ getUsbRoot     WRITE setUsbRoot     NOTIFY usbRootChanged)
    Q_PROPERTY(QString modelName   READ getModelName   NOTIFY modelNameChanged)
    
    Q_PROPERTY(QStringList headerInfo  READ getHeaderInfo     WRITE setHeaderInfo     NOTIFY headerInfoChanged)

protected:
    CommonModel();
    ~CommonModel();

public:
    static CommonModel* getInstance();

public:
    Q_INVOKABLE void logDBG(QString str);
    Q_INVOKABLE bool scanUSB();
    Q_INVOKABLE bool unmountUSB();
    Q_INVOKABLE int detectingUSB();
    Q_INVOKABLE void changePage();
    Q_INVOKABLE bool checkUsbDongle();

public:
    QString getPageName();
    QString getPinCode();
    QString getUsbRoot();
    QString getModelName();
    QStringList getHeaderInfo();
    bool isMonitored();

public slots:
    void setPageName(QString val);
    void setPinCode(QString val);
    void setUsbRoot(QString val);
    void setHeaderInfo(QStringList val);

signals:
    void pageNameChanged();
    void pinCodeChanged();
    void usbRootChanged();
    void modelNameChanged();
    void headerInfoChanged();
    void pageChanged();

private:
    std::mutex    m_lock;

    QString       m_strPageName;
    QString       m_strPinCode;
    QString       m_strUsbRoot;
    QString       m_strModelName;

    bool          m_bIsMonitored;
    int           m_nIsFirstNotification;
    QStringList   m_sHeaderInfo;

};

#endif // COMMONMODEL_H
