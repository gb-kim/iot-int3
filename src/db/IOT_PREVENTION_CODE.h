#ifndef IOT_PREVENTION_CODE_H
#define IOT_PREVENTION_CODE_H

#include <QObject>
#include <QMap>

#include "IOT_feature.h"

class IOT_PREVENTION_CODE : public QObject
{
    Q_OBJECT
public:
    explicit IOT_PREVENTION_CODE(QObject *parent = nullptr);
public:
    QMap<QString, QString> getDefaultPreventionCode();

private:
    void createDefaultPreventionCode();

private:
    int m_nType = E_CATEGORY_PREVENTION;
    QMap<QString, QString> m_qMap;
signals:


};

#endif // IOT_PREVENTION_CODE_H
