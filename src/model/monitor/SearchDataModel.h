#ifndef SEARCHDATAMODEL_H
#define SEARCHDATAMODEL_H

#include <QObject>

#include "IOT_feature.h"

#include "ConfigMngr.h"
#include "dw_types.h"

#include "DBMngr.h"

#include "ConfigMngr.h"
#include "ItemSettingModel.h"

class SearchDataModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int curStackIndex READ getCurStackIndex WRITE setCurStackIndex NOTIFY curStackIndex)

    Q_PROPERTY(int totalCount READ getTotalCount NOTIFY totalCountChanged)
    Q_PROPERTY(QStringList stackCodeList READ getStacCodeList NOTIFY stacCodeListChanged)
    Q_PROPERTY(QStringList facCodeList READ getFacCodeList NOTIFY facCodeListChanged)
    Q_PROPERTY(QStringList itemDescList READ getItemDescList NOTIFY itemDescListChanged)
    Q_PROPERTY(QStringList itemCodeList READ getItemCodeList NOTIFY itemCodeListChanged)

    Q_PROPERTY(QStringList datetimeList READ getDatetime NOTIFY datetimeChanged)
    Q_PROPERTY(QStringList valueData READ getValueData NOTIFY valueDataChanged)
    Q_PROPERTY(QStringList statusData READ getStatusData NOTIFY statusDataChanged)
    Q_PROPERTY(QStringList operData READ getOperData NOTIFY operDataChanged)
    Q_PROPERTY(QStringList prevData READ getPrevData NOTIFY prevDataChanged)

public:
    explicit SearchDataModel(QObject *parent = nullptr);
    ~SearchDataModel();
    static SearchDataModel* getInstance();

public:
    Q_INVOKABLE void createCodeList(QString stackCode="");
    Q_INVOKABLE void setSelectedFacilityCode(QString);
    Q_INVOKABLE void setSelectedItemCode(QString);
    Q_INVOKABLE void setSearchDataTime(QString, QString, QString, QString);
    Q_INVOKABLE void readRecentData(int searchType);

    int getCurStackIndex();
    int getTotalCount();
    QStringList getStacCodeList();
    QStringList getFacCodeList();
    QStringList getItemDescList();
    QStringList getItemCodeList();

    QStringList getDatetime();
    QStringList getValueData();
    QStringList getStatusData();
    QStringList getOperData();
    QStringList getPrevData();
    QString codeToDesc(QString val);

public slots:
    void setCurStackIndex(int index);

private:
    DBMngr * m_dbMngr;

    int m_nCurStackIndex;
    int m_nTotalCount;
    QString m_sCurFacilityCode;
    QString m_sCurItemCode;

    QStringList m_arrStackCodeList;
    QStringList m_arrFacCodeList;
    QStringList m_arrFacCodeUiList;
    QStringList m_arrItemCodeList;
    QStringList m_arrItemDescList;


    QString m_sYear;
    QString m_sMon;
    QString m_sDay;
    QString m_sHour;

    QStringList m_arrDateTime;
    QStringList m_arrValueData;
    QStringList m_arrStatusData;
    QStringList m_arrOperData;
    QStringList m_arrPrevData;


signals:
    void curStackIndex();
    void totalCountChanged();
    void stacCodeListChanged();
    void facCodeListChanged();
    void itemDescListChanged();
    void itemCodeListChanged();

    void datetimeChanged();
    void valueDataChanged();
    void statusDataChanged();
    void operDataChanged();
    void prevDataChanged();
};

#endif // SEARCHDATAMODEL_H

