#include "SHA256.h"

QByteArray dutil::getBianaryHashCode()
{
    QByteArray ret;
    QByteArray input;

#ifdef FEATURE_DESKTOP
    QFile *file = new QFile("./IOT");
#else
    QFile *file = new QFile("/app/bin/IOT");
#endif
    if(file->open(QIODevice::ReadOnly)){
        while (!file->atEnd())
        {
            input.append(file->readAll());
        }
    }

    file->close();
    delete file;

    QCryptographicHash hash(QCryptographicHash::Sha256);
    hash.addData(input);

    ret = hash.result();//.toHex();
    return ret;
}
