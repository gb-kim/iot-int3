#ifndef CAPTUREMODEL_H
#define CAPTUREMODEL_H

#include <QObject>
#include <QTimer>
#include <QFile>
#include <QTextStream>
#include <QImage>
#include <QMap>
#include "dw_features.h"

class BMP
{
public:
    enum{
        WIDTH = 800,
        HEIGHT = 480
    };

    char magic[2]           = {'B', 'M'};
    char size[4]            = {0x00, };
    char reserved1[2]       = {0x00, };
    char reserved2[2]       = {0x00, };
    char offset[4]          = {0x36, 0x00, 0x00, 0x00};

    char headerSize[4]      = {0x28, 0x00, 0x00, 0x00};
    char width[4]           = {0x20, 0x03, 0x00, 0x00};
#if (! F_RUN_ON_WINDOWS)
    char height[4]          = {(char)0xE0, 0x01, 0x00, 0x00};
#else
    char height[4]          = {0x00, 0x00, 0x00, 0x00};
#endif
    char colorPlane[2]      = {0x01, 0x00};
    char pixelBit[2]        = {0x18, 0x00};     //  IOT : 32 bit, Integrated : 24 bit
    char compression[4]     = {0x00, 0x00, 0x00, 0x00 };
    char imageBitSize[4]    = {0x00, 0x00, 0x00, 0x00 };
    char horResoluition[4]  = {0x00, 0x00, 0x00, 0x00 };
    char verResoluition[4]  = {0x00, 0x00, 0x00, 0x00 };
    char colorPallete[4]    = {0x00, 0x00, 0x00, 0x00 };
    char importantColor[4]  = {0x00, 0x00, 0x00, 0x00 };
};

class CaptureModel : public QObject
{
    Q_OBJECT
public:
    Q_INVOKABLE void startAllScreenCapture();
    Q_INVOKABLE void setReadyStatus();
    Q_INVOKABLE void startScreenCapture(QString screenName);

public:
    explicit CaptureModel(QObject *parent = nullptr);

    static CaptureModel* getInstance();

private:
    QTimer m_Timer;
    bool m_bIsReady;
    int m_nCurScreenId;
    QString m_strPath;
    QMap<QString, QString> m_qMapScreenInfo;
    QMap<QString, QString>::iterator m_qMapIterator;

    void capture(QString pageName);
    bool createDir(int type);
    void isExistFile(QString &file);
    void createHeader(QString path);
    void createScreenImage(QString filePath);
    void RGB565toRGB888(unsigned short *rawData, QString filePath);
    void RGB32toRGB888(int *rawData, QString filePath);

signals:
    void sigEnter(QString id);

public slots:
    void slotTimeout();
    void slotCapture(QString pageName);
};

#endif // CAPTUREMODEL_H
