#ifndef AUTOSETTINGMODEL_H
#define AUTOSETTINGMODEL_H

#include <QObject>
#include <dirent.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

class AutoSettingModel : public QObject
{
    Q_OBJECT

    enum {
        E_AUTOSETTING_NORMAL,
        E_AUTOSETTING_ERR_FORMAT,
        E_AUTOSETTING_ERR_VALUE
    };

public:
    explicit AutoSettingModel(QObject *parent = nullptr);
    static AutoSettingModel* getInstance();

public:
    Q_INVOKABLE QList<QString> getSettingList();
    Q_INVOKABLE int setSettingData(QString path, bool isLocalFile=false);

    Q_INVOKABLE bool checkUsb();
    Q_INVOKABLE void exportSettingData();

private:
    void deleteOldSettingFile();
    void backupSettingFile();
    QString restoreSettingFile();

signals:

};

#endif // AUTOSETTINGMODEL_H
