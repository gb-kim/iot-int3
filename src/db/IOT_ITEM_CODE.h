#ifndef IOT_ITEM_CODE_H
#define IOT_ITEM_CODE_H

#include <QObject>
#include <QMap>

#include "IOT_feature.h"

class IOT_ITEM_CODE : public QObject
{
    Q_OBJECT
public:
    explicit IOT_ITEM_CODE(QObject *parent = nullptr);
public:
    QMap<QString, QString> getDefaultItemCode();

private:
    void createDefaultItemCode();

private:
    int m_nType = E_CATEGORY_ITEM;
    QMap<QString, QString> m_qMap;
signals:


};

#endif // IOT_ITEM_CODE_H
