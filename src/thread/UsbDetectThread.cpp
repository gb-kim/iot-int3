#include "UsbDetectThread.h"

UsbDetectThread::UsbDetectThread()
    : m_bIsRunning(true)
{
}

void UsbDetectThread::run()
{
    bool bIsInserted = false;
    struct statvfs stat;
    QStringList usbInfo;

    while(m_bIsRunning)
    {
        QDir dir(USB_MOUNT_PATH);
        QStringList folders = dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

        foreach (const QString& folderName, folders)
        {
            if(folderName != USB_DIRECTORY_NAME)
                continue;

            if(bIsInserted == false)
            {
                QString usbPath = USB_MOUNT_PATH;
                usbPath.append("/" + folderName);
                if (statvfs(usbPath.toUtf8().constData(), &stat) != 0)
                {
                    qDebug() << "Failed to access USB:" << usbPath;
                }
                long double total =  static_cast<long double>(stat.f_blocks) * stat.f_frsize;
                long double free =  static_cast<long double>(stat.f_bfree) * stat.f_frsize;
                long double used = total - free;

                usbInfo.clear();
                usbInfo.append(QString("%1 GB").arg(QString::number((double)(total / (1024 * 1024 * 1024)), 'f', 2)));

                if((used/(1024*1024)) < 1024)
                    usbInfo.append(QString("%1 MB").arg(QString::number((double)(used / (1024 * 1024 * 1024)), 'f', 2)));
                else
                    usbInfo.append(QString("%1 GB").arg(QString::number((double)(used / (1024 * 1024 * 1024)), 'f', 2)));

                usbInfo.append(QString("%1 GB").arg(QString::number((double)(free / (1024 * 1024 * 1024)), 'f', 2)));
                usbInfo.append(usbPath);

                qDebug() << usbPath;
                qDebug() << "Total Size:" << QString::number((double)(total / (1024 * 1024 * 1024)), 'f', 2) << "GB";
                qDebug() << "Used Size:" << QString::number((double)(used / (1024 * 1024 * 1024)), 'f', 2) << "GB";
                qDebug() << "Free Size:" << QString::number((double)(free / (1024 * 1024 * 1024)), 'f', 2) << "GB";

                bIsInserted = true;

                GVAR->SetUsbStatus(bIsInserted);
                GVAR->SetUsbInfo(usbInfo);
            }
        }

        if(bIsInserted == true && !folders.contains(USB_DIRECTORY_NAME))
        {
            bIsInserted = false;
            usbInfo.clear();
            GVAR->SetUsbStatus(bIsInserted);
            GVAR->SetUsbInfo(usbInfo);
        }

        sleep(1);
    }
}
