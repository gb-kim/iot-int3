#ifndef DATABACKUPMODEL_H
#define DATABACKUPMODEL_H

#include <QObject>
#include "DBMngr.h"
#include "CommonModel.h"

class DataBackupModel : public QObject
{
    Q_OBJECT
    enum {
        E_DATA_BACKUP_READY = 0,
        E_DATA_BACKUP_COPY,
    };

    Q_PROPERTY(int status READ getStatus NOTIFY statusChanged)

public:
    explicit DataBackupModel(QObject *parent = nullptr);
    ~DataBackupModel();
    static DataBackupModel* getInstance();

public:
    Q_INVOKABLE void exportRawData(QString type);

    int getStatus();


private:
    bool createDir();
    void createTdahFile();
    void createTfdhFile();
    void createTddhFile();
    void createTofhFile();

    QByteArray convertTODHtoTFDH(QByteArray data);

private:
    DBMngr *m_dbMngr;

    int m_nStatus;
    QString m_sPath;

signals:
    void statusChanged();

};

#endif // DATABACKUPMODEL_H
