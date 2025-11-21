#ifndef WATCHDOGTHREAD_H
#define WATCHDOGTHREAD_H

#include <QObject>
#include <QThread>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/watchdog.h>

#define WATCHDOG_PATH "/dev/watchdog"

class WatchDogThread : public QThread
{
    Q_OBJECT
public:
    WatchDogThread();
    ~WatchDogThread();

protected:
    void run() override;

private:
    int m_nFd;

};

#endif // WATCHDOGTHREAD_H
