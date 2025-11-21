#ifndef IOT_DISCHARGE_CODE_H
#define IOT_DISCHARGE_CODE_H

#include <QObject>
#include <QMap>

#include "IOT_feature.h"

class IOT_DISCHARGE_CODE : public QObject
{
    Q_OBJECT
public:
    explicit IOT_DISCHARGE_CODE(QObject *parent = nullptr);

public:
    QMap<QString, QString> getDefaultDischargeCode();

private:
    void createDefaultDischargeCode();

private:
    int m_nType = E_CATEGORY_DISCHARGE;

    QMap<QString, QString> m_qMap;
signals:

};

#endif // IOT_DISCHARGE_CODE_H
