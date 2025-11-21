#ifndef USBDETECTTHREAD_H
#define USBDETECTTHREAD_H

#include <QThread>
#include <QDebug>
#include <QDir>
#include <sys/statvfs.h>

#include "GlobalVariable.h"

#define USB_MOUNT_PATH "/mnt/usb"
#define USB_DIRECTORY_NAME "sda1"

class UsbDetectThread : public QThread
{
    Q_OBJECT
public:
    UsbDetectThread();

private:
    bool m_bIsRunning;

protected:
    void run() override;

signals:

public slots:
};

#endif // UsbDetectThread_H
