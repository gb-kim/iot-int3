#ifndef IOT_VENTILATION_CODE_H
#define IOT_VENTILATION_CODE_H

#include <QObject>
#include <QMap>

#include "IOT_feature.h"

class IOT_VENTILATION_CODE : public QObject
{
    Q_OBJECT
public:
    explicit IOT_VENTILATION_CODE(QObject *parent = nullptr);

public:
    QMap<QString, QString> getDefaultVentilationCode();

private:
    void createDefaultVentilationCode();

private:
    int m_nType = E_CATEGORY_VENTILATION;
    QMap<QString, QString> m_qMap;
signals:


};

#endif // IOT_VENTILATION_CODE_H
