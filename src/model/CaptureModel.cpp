#include "CaptureModel.h"
#include <QDebug>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sstream>
#include <iostream>
#include <QDateTime>

#include "FileUtil.h"
#include "LogUtil.h"


CaptureModel::CaptureModel(QObject *parent) : QObject(parent)
{
    m_qMapScreenInfo.clear();

    m_qMapScreenInfo.insert("qrc:/qml/MainMenu.qml" , "MainMenu");
//    m_qMapScreenInfo.insert("qrc:/qml/CheckPassword.qml" , "Password");

    m_qMapScreenInfo.insert("qrc:/qml/monitor/Monitor5Min.qml" , "5min");
    m_qMapScreenInfo.insert("qrc:/qml/monitor/Monitor5Sec.qml", "5sec");
    m_qMapScreenInfo.insert("qrc:/qml/monitor/MonitorComm.qml", "Comm");
    m_qMapScreenInfo.insert("qrc:/qml/monitor/MonitorCommHistory.qml", "CommHistory");
    m_qMapScreenInfo.insert("qrc:/qml/monitor/MonitorHistory.qml", "History");
    m_qMapScreenInfo.insert("qrc:/qml/monitor/MonitorInfo.qml", "Info");
    m_qMapScreenInfo.insert("qrc:/qml/monitor/MonitorOverall.qml", "Overall");

    m_qMapScreenInfo.insert("qrc:/qml/settings/AnalogSetting.qml", "Analog");
    m_qMapScreenInfo.insert("qrc:/qml/settings/DcsSetting.qml", "DCS");
    m_qMapScreenInfo.insert("qrc:/qml/settings/ItemAddScreen.qml", "ItemAdd");
    m_qMapScreenInfo.insert("qrc:/qml/settings/ItemSetting.qml", "ItemSetting");
    m_qMapScreenInfo.insert("qrc:/qml/settings/SerialNumber.qml", "SN");
    m_qMapScreenInfo.insert("qrc:/qml/settings/SystemSetting.qml", "Setting");
    m_qMapScreenInfo.insert("qrc:/qml/settings/SystemTime.qml", "Time");
    m_qMapScreenInfo.insert("qrc:/qml/settings/VpnSetting.qml", "VPN");

    m_qMapScreenInfo.insert("qrc:/qml/hidden/HiddenMenu.qml", "HiddenMenu");
    m_qMapScreenInfo.insert("qrc:/qml/hidden/HiddenInitMenu.qml", "Init");
    m_qMapScreenInfo.insert("qrc:/qml/hidden/HiddenCaptureMenu.qml", "Capture");

    m_qMapIterator = m_qMapScreenInfo.begin();

    m_strPath.clear();

    connect(&m_Timer, SIGNAL(timeout()), this, SLOT(slotTimeout()));
    m_nCurScreenId = 0;
    m_bIsReady = false;

//    QDBusConnection connection = QDBusConnection::sessionBus();
//    connection.registerService("org.dwoptron.xgate.IotInterface");
//    connection.connect(QString(), QString(), "org.dwoptron.xgate.IotInterface", "capture", this, SLOT(slotCapture(QString)));

}

CaptureModel* CaptureModel::getInstance()
{
    static CaptureModel  obj;
    return &obj;
}

void CaptureModel::startAllScreenCapture()
{
    m_bIsReady = true;
    if(createDir(0))
        m_Timer.start(1000);
}

void CaptureModel::startScreenCapture(QString screenName)
{
//    qDebug() << Q_FUNC_INFO << __LINE__ << screenName;
    if(createDir(1))
        capture(screenName.replace(" ", "_"));
}

void CaptureModel::setReadyStatus()
{
    m_bIsReady = true;
}

void CaptureModel::slotTimeout()
{
    if(m_qMapIterator != m_qMapScreenInfo.end())
    {
        if(m_bIsReady)
        {
            m_bIsReady = false;
            sigEnter(m_qMapIterator.key());
            capture(m_qMapIterator.value());
            m_qMapIterator++;
        }
    }
    else
    {
        m_qMapIterator = m_qMapScreenInfo.begin();
        m_Timer.stop();
        system("rm -rf *.bmp & sync");
    }
}


void CaptureModel::capture(QString pageName)
{
    QString file_name = QString("%1").arg(pageName);
    QString path = m_strPath;
    QString f = QString("%1%2").arg(path).arg(file_name);

    isExistFile(f);
    createHeader(f);
    createScreenImage(f);
    system("sync");
}

void CaptureModel::isExistFile(QString &file)
{
    QString tmpFile = file;
    tmpFile.append(".bmp");
    int idx = 0;
    while(true)
    {
        if(QFile::exists(tmpFile))
        {
            tmpFile = file;
            tmpFile.append(QString("_%1.bmp").arg(++idx));
        }
        else
            break;
    }

    file = tmpFile;
}

bool CaptureModel::createDir(int type)
{
//    qDebug() << Q_FUNC_INFO << __LINE__;
    std::string  timeStamp;
    char         destDir[256] = {0};
    char         usbRootDir[256] = {0};
    bool         ret = dutil::check_dongwoo_usb(usbRootDir);
    if(ret)
    {
//        qDebug() << Q_FUNC_INFO << __LINE__;
        if(type == 0)
        {
            timeStamp = LogUtil::GetInstance()->GetTimeStamp(4);
            sprintf(destDir, "%s/capture/IOT/all_%s/",
                    usbRootDir, timeStamp.c_str());
        }
        else
        {
            timeStamp = LogUtil::GetInstance()->GetTimeStamp(3);
            sprintf(destDir, "%s/capture/IOT/page_%s/",
                    usbRootDir, timeStamp.c_str());
        }

        if (dutil::CreateDir(destDir) == false)
        {
            qDebug("err: fail to create dir (%s)", destDir);
        }

        m_strPath = destDir;

//        qDebug() << Q_FUNC_INFO << __LINE__ <<  m_strPath;
    }
    return ret;
}

void CaptureModel::createHeader(QString path)
{
    BMP bmp;
    QFile* file = new QFile(path);
    if(file->open(QIODevice::ReadWrite))
    {
        file->write(bmp.magic, sizeof(bmp.magic));
        file->write(bmp.size, sizeof(bmp.size));
        file->write(bmp.reserved1, sizeof(bmp.reserved1));
        file->write(bmp.reserved2, sizeof(bmp.reserved2));
        file->write(bmp.offset, sizeof(bmp.offset));

        file->write(bmp.headerSize, sizeof(bmp.headerSize));
        file->write(bmp.width, sizeof(bmp.width));
#if (! F_RUN_ON_WINDOWS)
        file->write(bmp.height, sizeof(bmp.height));
#else
        QByteArray height;
        height.append(0xE0);
        height.append(0x01);
        file->write(height, sizeof(height.length()));
#endif

        file->write(bmp.colorPlane, sizeof(bmp.colorPlane));
        file->write(bmp.pixelBit, sizeof(bmp.pixelBit));

        file->write(bmp.compression, sizeof(bmp.compression));
        file->write(bmp.imageBitSize, sizeof(bmp.imageBitSize));
        file->write(bmp.horResoluition, sizeof(bmp.horResoluition));
        file->write(bmp.verResoluition, sizeof(bmp.verResoluition));
        file->write(bmp.colorPallete, sizeof(bmp.colorPallete));
        file->write(bmp.importantColor, sizeof(bmp.importantColor));
    }

    file->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                          | QFile::ReadGroup|QFile::ExeGroup
                          | QFile::ReadOther|QFile::ExeOther);

    file->close();
    delete file;
}

void CaptureModel::createScreenImage(QString filePath)
{
    int pRaw[BMP::HEIGHT * BMP::WIDTH * 4] = {0x00,};
    QString cmd = QString("cat /dev/fb0");
    FILE* stream = popen(cmd.toUtf8(), "r");
    string result;

    while(!feof(stream) && !ferror(stream))
        (void)fread(pRaw, sizeof(unsigned short), sizeof(pRaw), stream);

    fclose(stream);
    RGB32toRGB888(pRaw, filePath);
//    RGB565toRGB888(pRaw, filePath);
}

void CaptureModel::RGB32toRGB888(int *rawData, QString filePath)
{
    char buffData[BMP::HEIGHT * BMP::WIDTH * 3] = {0x00,};

    FILE* pWriteFile = fopen(filePath.toUtf8(), "ab+");
    int idx = 0;
    for (int y = BMP::HEIGHT - 1; y >= 0; --y)
    {
        for (int x = 0; x < BMP::WIDTH; ++x)
        {
            int color;

            color = rawData[y * BMP::WIDTH + x];
//            buffData[idx++] = 0xF0;//(color & 0xFF000000); // A
            buffData[idx++] = (color & 0x0000FF); // B
            buffData[idx++] = (color & 0x00FF00) >> 8; // G
            buffData[idx++] = (color & 0xFF0000) >> 16; // R
        }
    }

    fwrite(buffData, sizeof(char), idx, pWriteFile);
    fclose(pWriteFile);
}


void CaptureModel::RGB565toRGB888(unsigned short *rawData, QString filePath)
{
    unsigned char buffData[BMP::HEIGHT * BMP::WIDTH * 3] = {0x00,};

    FILE* pWriteFile = fopen(filePath.toUtf8(), "ab+");
    int idx = 0;
    for (int y = BMP::HEIGHT - 1; y >= 0; --y)
    {
        for (int x = 0; x < BMP::WIDTH; ++x)
        {
            unsigned short color;

            color = rawData[y * BMP::WIDTH + x];
            buffData[idx++] = ((color & 0x001F) * 527 + 23) >> 6; // B
            buffData[idx++] = (((color & 0x07E0) >> 6) * 527 + 23) >> 6; // G
            buffData[idx++] = (((color & 0xF800) >> 11) * 527 + 23) >> 6; // R
        }
    }

    fwrite(buffData, sizeof(unsigned char), idx, pWriteFile);
    fclose(pWriteFile);
}


// ========================================================
// publics slot
// ========================================================
void CaptureModel::slotCapture(QString pageName)
{
//    qDebug() << Q_FUNC_INFO << __LINE__ << pageName;
    QString file_name = QString("/app/capture/%1_%2").arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmss")).arg(pageName);
    file_name.append(".bmp");
    createHeader(file_name);
    createScreenImage(file_name);
    system("sync");
}
