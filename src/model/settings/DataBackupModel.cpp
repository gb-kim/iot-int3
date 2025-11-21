#include "DataBackupModel.h"
#include "FileUtil.h"
#include "LogUtil.h"
#include "CRC16.h"
#include "unistd.h"

DataBackupModel::DataBackupModel(QObject *parent) : QObject(parent)
{
    m_dbMngr = new DBMngr();
    m_nStatus = E_DATA_BACKUP_READY;
}

DataBackupModel::~DataBackupModel()
{
    delete m_dbMngr;
}

DataBackupModel* DataBackupModel::getInstance()
{
    static DataBackupModel  obj;
    return &obj;
}

void DataBackupModel::exportRawData(QString type)
{
    m_nStatus = E_DATA_BACKUP_COPY;
    emit statusChanged();

    createDir();

    if(type == "ALL")
    {
        createTdahFile();
        createTfdhFile();
        createTddhFile();
        createTofhFile();
    }
    else if(type == "TDAH")
    {
        createTdahFile();
        createTfdhFile();
    }
    else if(type == "TDDH")
    {
        createTddhFile();
    }
    else if(type == "TOFH")
    {
        createTofhFile();
    }

    m_nStatus = E_DATA_BACKUP_READY;
    emit statusChanged();
}

int DataBackupModel::getStatus()
{
    return m_nStatus;
}

bool DataBackupModel::createDir()
{
    qDebug() << Q_FUNC_INFO << __LINE__;
    std::string  timeStamp;
    char         destDir[256] = {0};
    char         usbRootDir[256] = {0};
    bool         ret = dutil::check_dongwoo_usb(usbRootDir);
    if(ret)
    {
        qDebug() << Q_FUNC_INFO << __LINE__;

            timeStamp = LogUtil::GetInstance()->GetTimeStamp(4);
            sprintf(destDir, "%s/XGate/RAW_DATA/%s/",
                    usbRootDir, timeStamp.c_str());

        if (dutil::CreateDir(destDir) == false)
            qDebug("err: fail to create dir (%s)", destDir);

        m_sPath = destDir;

        qDebug() << Q_FUNC_INFO << __LINE__ <<  m_sPath;
    }
    return ret;
}

void DataBackupModel::createTdahFile()
{
    QString qry = "SELECT _rawData FROM RAW WHERE _cmd ='TDAH'";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;

        QString path = m_sPath;
        path.append("TDAH.txt");

        if(res->row_count > 0)
        {
            QFile *pFile = new QFile(path);
            if(pFile->open(QIODevice::ReadWrite))
            {
                while( (row=mysql_fetch_row(res)) != nullptr)
                {
                    QString rawData = row[0];
                    QByteArray tmp = rawData.toUtf8();
                    tmp.append((char)0x0D);
                    pFile->write(tmp);
                }
            }

            pFile->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                                | QFile::ReadGroup|QFile::ExeGroup
                                | QFile::ReadOther|QFile::ExeOther);
            pFile->close();
            delete pFile;
        }
        mysql_free_result(res);
    }
}


QByteArray DataBackupModel::convertTODHtoTFDH(QByteArray data)
{
    QByteArray TFDH = data.left(data.length() - 2);
    TFDH.replace("TODH", "TFDH");

    unsigned short chkSum = dutil::getCRC16(TFDH.data(), TFDH.length());
    TFDH.append((chkSum & 0xFFFF) >> 8);
    TFDH.append(chkSum & 0x00FF);

    return TFDH;
}

void DataBackupModel::createTfdhFile()
{
    QString qry = "SELECT _rawData FROM RAW WHERE _cmd = 'TFDH' OR _cmd = 'TODH'";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        QString path = m_sPath;
        path.append("TFDH.txt");

        if(res->row_count > 0)
        {
            QFile *pFile = new QFile(path);
            if(pFile->open(QIODevice::ReadWrite))
            {
                while( (row=mysql_fetch_row(res)) != nullptr)
                {
                    QString rawData = row[0];
                    QByteArray tmp = rawData.toUtf8();
                    if(tmp.contains("TODH"))
                        tmp = convertTODHtoTFDH(tmp);
                    tmp.append((char)0x0D);
                    pFile->write(tmp);
                }
            }

            pFile->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                                | QFile::ReadGroup|QFile::ExeGroup
                                | QFile::ReadOther|QFile::ExeOther);

            pFile->close();
            delete pFile;
        }
        mysql_free_result(res);
    }
}

void DataBackupModel::createTddhFile()
{
    QString qry = "SELECT _rawData FROM TDDH";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        QString path = m_sPath;
        path.append("TDDH.txt");

        if(res->row_count > 0)
        {
            QFile *pFile = new QFile(path);
            if(pFile->open(QIODevice::ReadWrite))
            {
                while( (row=mysql_fetch_row(res)) != nullptr)
                {
                    QString rawData = row[0];
                    QByteArray tmp = rawData.toUtf8();
                    tmp.append((char)0x0D);
                    pFile->write(tmp);
                }
            }

            pFile->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                                | QFile::ReadGroup|QFile::ExeGroup
                                | QFile::ReadOther|QFile::ExeOther);

            pFile->close();
            delete pFile;
        }
        mysql_free_result(res);
    }
}

void DataBackupModel::createTofhFile()
{
    QString qry = "SELECT _rawData FROM TOFH";
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;

        QString path = m_sPath;
        path.append("TOFH.txt");

        if(qry.size() > 0)
        {
            QFile *pFile = new QFile(path);
            if(pFile->open(QIODevice::ReadWrite))
            {
                while( (row=mysql_fetch_row(res)) != nullptr)
                {
                    QString rawData = row[0];
                    pFile->write(rawData.toUtf8());
                }
            }

            pFile->setPermissions(QFile::ReadUser|QFile::WriteUser|QFile::WriteUser
                                | QFile::ReadGroup|QFile::ExeGroup
                                | QFile::ReadOther|QFile::ExeOther);

            pFile->close();
            delete pFile;
        }
        mysql_free_result(res);
    }
}
