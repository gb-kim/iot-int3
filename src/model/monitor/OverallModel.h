#ifndef OVERALLMODEL_H
#define OVERALLMODEL_H

#include <QObject>
#include <QMap>
#include <QVariant>
#include "IOT_feature.h"
#include "ItemSettingModel.h"

class OverallModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int stackCount READ getStackCount NOTIFY stackCountChanged)
    Q_PROPERTY(int itemTotalCount READ getItemTotalCount NOTIFY itemTotalCountChanged)
    Q_PROPERTY(QStringList itemFacility READ getItemFacility NOTIFY itemFacilityChanged)
    Q_PROPERTY(QStringList itemCode READ getItemCode NOTIFY itemCodeChanged)
    Q_PROPERTY(QStringList itemValue READ getItemValue NOTIFY itemValueChanged)
    Q_PROPERTY(QStringList itemAnalogValue READ getItemAnalogValue NOTIFY itemAnalogValueChanged)
    Q_PROPERTY(QList<int> itemDataStatus READ getItemDataStatus NOTIFY itemDataStatusChanged)
    Q_PROPERTY(QList<int> itemOperationStatus READ getItemOperationStatus NOTIFY operationStatusChanged)

    Q_PROPERTY(QMap stackData READ getStackData NOTIFY stackDataChanged)
    Q_PROPERTY(QStringList itemData READ getItemData NOTIFY itemDataChanged)

    // differential pressure Decimal point
    Q_PROPERTY(int useDpDecPoint READ getUseDpDecPoint WRITE setUseDpDecPoint NOTIFY useDpDecPointChanged)
    Q_PROPERTY(int viewType READ getViewType WRITE setViewType NOTIFY viewTypeChanged)

public:
    explicit OverallModel(QObject *parent = nullptr);
    static OverallModel* getInstance();

    Q_INVOKABLE
    Q_INVOKABLE QString getStackCode(int curIdx);
    Q_INVOKABLE int getItemCount(int curIdx);
    Q_INVOKABLE QStringList getItemDataAll();

public:
    int getStackCount();
    int getItemTotalCount();
    QStringList getItemFacility();
    QStringList getItemCode();
    QStringList getItemValue();
    QStringList getItemAnalogValue();
    QList<int>  getItemDataStatus();
    QList<int>  getItemOperationStatus();

    QMap<QString, QVariant> getStackData();
    QStringList getItemData();

    int getUseDpDecPoint();
    int getViewType();

    void setItemValue(QList<st_5sec> listData);

public slots:
    void setUseDpDecPoint(int bVal);
    void setViewType(int type);

private:
    QString codeToDesc(int type, QString val);

private:
    int         m_nTotalItemCount;
    QStringList m_sStackCode;
    QStringList m_sFacCode;
    QStringList m_sItemCode;
    QStringList m_sItemValue;
    QStringList m_sItemAnalogValue;
    QList<int> m_sItemDataStatus;
    QList<int> m_sItemOperationStatus;
    int m_sItemCount;

    QMap<QString, QVariant> m_stackData;
    QStringList m_itemData;

    QString m_sCurStackCode;
    QList<st_5sec> m_list5SecData;

    int m_nDiffPressDecPoint;
    int m_nViewType;

signals:
    void stackCountChanged();
    void itemTotalCountChanged();
    void itemFacilityChanged();
    void itemCodeChanged();
    void itemValueChanged();
    void itemValueUnitChanged();
    void itemAnalogValueChanged();
    void itemDataStatusChanged();
    void operationStatusChanged();

    void stackDataChanged();
    void itemDataChanged();

    void useDpDecPointChanged();
    void viewTypeChanged();
};

#endif // OVERALLMODEL_H
