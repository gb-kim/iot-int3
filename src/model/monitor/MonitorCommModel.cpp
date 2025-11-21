#include "MonitorCommModel.h"

MonitorCommModel::MonitorCommModel(QObject *parent) : QObject(parent)
{
    m_sSearchDate = QDateTime::currentDateTime().toString("yy_MM_dd");
}

MonitorCommModel* MonitorCommModel::getInstance()
{
    static MonitorCommModel obj;
    return &obj;
}

void MonitorCommModel::setCommunicationData(QString direction, const char *fmt, int len)
{
    QByteArray data = QByteArray::fromRawData(fmt, len);
    data.replace(0x04, "EOT");
    data.replace(0x06, "ACK");
    data.replace(0x15, "NAK");

    if(data.contains("TCNG") || data.contains("PUPG") || data.contains("TUPG")
            || data.contains("TVER") || data.contains("PRSI") || data.contains("PSEP"))
    {
        QString transChar;
        for(int i=0;i<len-2;i++)
            transChar.append("*");

        data.replace(18, len-2, transChar.toUtf8());
    }

    emit insertItem(QDateTime::currentDateTime().toString("yyMMdd / hh:mm:ss"), direction, data);
}

void MonitorCommModel::recvSlaveData(QString channel, QByteArray data, int type)
{
    if(type == 0)
        emit sigRecvSlaveData(QDateTime::currentDateTime().toString("yyMMdd / hh:mm:ss"), channel, data);
    else
        emit sigRecvSlaveData(QDateTime::currentDateTime().toString("yyMMdd / hh:mm:ss"), channel, data.toHex());
}

void MonitorCommModel::setSearchDate(QString year, QString mon, QString day)
{
    m_sSearchDate.clear();
    m_sSearchDate = QString("%1_%2_%3").arg(year).arg(mon).arg(day);
}

void MonitorCommModel::initLastLine()
{
    m_nLastSeek = 0;
    m_nLastLine = 0;
}

void MonitorCommModel::readCommData(int line)
{
    QStringList listDateTime, listDirection, listContext;
#ifdef FEATURE_DESKTOP
    QFile *pFile = new QFile(QString("./log/vpn_%1.txt").arg(m_sSearchDate));
#else
    QFile *pFile = new QFile(QString("/app/log/vpn_%1.txt").arg(m_sSearchDate));
#endif
    if(pFile->open(QIODevice::ReadOnly))
    {
        QTextStream in(pFile);
        if(in.seek(m_nLastSeek))
        {
            while(m_nLastLine < line)
            {
                if(!in.atEnd())
                {
                    QString txt = in.readLine();
                    QString datetime = txt.mid(2, 6);
                    datetime.append(" / ");
                    datetime.append(txt.mid(9, 8));
                    QString direction = txt.mid(21,2);
                    QString context = txt.mid(23, txt.length()-2);
                    context.replace(0x04, "EOT");
                    context.replace(0x06, "ACK");
                    context.replace(0x15, "NAK");
                    if(context.contains("TCNG") || context.contains("PUPG") || context.contains("TUPG")
                            || context.contains("TVER") || context.contains("PRSI") || context.contains("PSEP"))
                    {
                        QString transChar;
                        for(int i=0;i<context.length()-2;i++)
                            transChar.append("*");

                        context.replace(27, context.length()-2, transChar.toUtf8());
                    }
                    emit appendItem(datetime, direction, context);
                    m_nLastLine++;
                }
                else
                {
                    break;
                }
            }
            m_nLastSeek = in.pos();
        }
    }

    pFile->close();
}

QString MonitorCommModel::getSearchDate()
{
    return m_sSearchDate.replace("_","/");
}
