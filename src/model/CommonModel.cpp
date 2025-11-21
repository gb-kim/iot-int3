#include "CommonModel.h"
#include "LogUtil.h"
#include "FileUtil.h"
#include <string>
#include <QDir>
#include "ConfigMngr.h"
#include "util/DxgUsbDongle.h"

CommonModel::CommonModel()
{
    st_system_info sysInfo = CONFIG->getSystemInfo();
    m_strPinCode = sysInfo.pw;
    m_strUsbRoot = "null";
    m_bIsMonitored = false;
    m_nIsFirstNotification = false;
    m_sHeaderInfo = GVAR->GetHeaderInfo();

    qDebug() << Q_FUNC_INFO << __LINE__ << "PW : " << m_strPinCode;

    m_strModelName = sysInfo.gwModel;
}

CommonModel::~CommonModel()
{
}

CommonModel* CommonModel::getInstance()
{
    static CommonModel  obj;
    return &obj;
}

///////////////////////////////////////////////////////
// invokable functions
///////////////////////////////////////////////////////
void CommonModel::logDBG(QString str)
{
    qDebug("%s", str.toStdString().c_str());
    LOG_DBG1("%s", str.toStdString().c_str());
}

bool CommonModel::scanUSB()
{
    char  usbRootDir[256] = {0};
    bool  bRet;

    if (dutil::check_dongwoo_usb(usbRootDir) == true)
    {
        bRet = true;
        setUsbRoot(usbRootDir);
    }
    else
    {
        bRet = false;
        setUsbRoot("null");
    }
    return bRet;
}

bool CommonModel::unmountUSB()
{
    return dutil::unmount_dongwoo_usb();
}

int CommonModel::detectingUSB()
{
    bool isDetected = GVAR->GetUsbStatus();

    if (isDetected)
    {
        if (!m_nIsFirstNotification)
        {
            m_nIsFirstNotification = true;
            return 1;
        }
        else
        {
            return 2;
        }
    }
    else
        m_nIsFirstNotification = false;

    return 0;
}

void CommonModel::changePage()
{
    emit pageChanged();
}

bool CommonModel::checkUsbDongle()
{
#if (F_RUN_ON_WINDOWS)
    return true;
#else
    int          nRet;
    std::string  strKeyInfo;

    nRet = DxgUsbDongle::getInstance()->checkUsbDongle();

    if (nRet == 0)
    {
        return true;
    }
    return false;
#endif
}

///////////////////////////////////////////////////////
// getter functions
///////////////////////////////////////////////////////
QString CommonModel::getPageName()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QString  ret = m_strPageName;
    return ret;
}

QString CommonModel::getPinCode()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QString  ret = m_strPinCode;
    return ret;
}

QString CommonModel::getUsbRoot()
{
    std::lock_guard<std::mutex>  lg(m_lock);
    QString  ret = m_strUsbRoot;
    return ret;
}

QString CommonModel::getModelName()
{
    return m_strModelName;
}

QStringList CommonModel::getHeaderInfo()
{
    m_sHeaderInfo = GVAR->GetHeaderInfo();
    return m_sHeaderInfo;
}

bool CommonModel::isMonitored()
{
    return m_bIsMonitored;
}

///////////////////////////////////////////////////////
// setter functions
///////////////////////////////////////////////////////
void CommonModel::setPageName(QString val)
{
    if (val != m_strPageName)
    {
        m_lock.lock();
        m_strPageName = val;
        m_lock.unlock();
        emit pageNameChanged();

        if(m_strPageName == "analogSetting"
            || m_strPageName == "hiddenDataMonitoringMenu"
            || m_strPageName == "factoryAnalogSettingSlave"
            || m_strPageName == "factorySlaveDiagram"
            || m_strPageName == "factoryMainDiagram")
        {
            m_bIsMonitored = true;
        }
        else
            m_bIsMonitored = false;
    }
}

void CommonModel::setPinCode(QString val)
{
    if (val != m_strPinCode)
    {
        m_lock.lock();
        m_strPinCode = val;
        m_lock.unlock();
        emit pinCodeChanged();
    }
}

void CommonModel::setUsbRoot(QString val)
{
    if (val != m_strUsbRoot)
    {
        m_lock.lock();
        m_strUsbRoot = val;
        m_lock.unlock();
        emit usbRootChanged();
    }
}

void CommonModel::setHeaderInfo(QStringList val)
{
    m_sHeaderInfo = val;
    GVAR->SetHeaderInfo(m_sHeaderInfo);
    emit headerInfoChanged();
}
