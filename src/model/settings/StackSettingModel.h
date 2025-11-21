#ifndef STACKSETTINGMODEL_H
#define STACKSETTINGMODEL_H

#include <QObject>
#include "IOT_feature.h"
#include "ConfigMngr.h"
class StackSettingModel : public QObject
{
    enum{
        E_STACK_1 = 0,
        E_STACK_2,
        E_STACK_3,
        E_STACK_4,
    };

    Q_OBJECT
    Q_PROPERTY(int curStackIndex    READ getCurStackIndex   NOTIFY curStackIndexChanged)
    Q_PROPERTY(int stackCount       READ getStackCount      NOTIFY stackCountChanged)
    Q_PROPERTY(QString stackCode    READ getStackCode       WRITE setStackCode      NOTIFY stackCodeChanged)
    Q_PROPERTY(QString tfdtTime     READ getTfdtTime        WRITE setTfdtTime       NOTIFY tfdtTimeChanged)
    Q_PROPERTY(int dischargeTime     READ getDischargeTime    WRITE setDischargeTime   NOTIFY dischargeTimeChanged)
    Q_PROPERTY(int preventTime      READ getPreventTime     WRITE setPreventTime    NOTIFY preventTimeChanged)
    Q_PROPERTY(int sendMode         READ getSendMode        WRITE setSendMode       NOTIFY sendModeChanged)
    Q_PROPERTY(QString curMode      READ getCurMode         NOTIFY curModeChanged)

public:
    explicit StackSettingModel(QObject *parent = nullptr);
    static StackSettingModel* getInstance();

public:
    Q_INVOKABLE void goToPrevStack();
    Q_INVOKABLE void goToNextStack();
    Q_INVOKABLE void deleteStack();
    Q_INVOKABLE void modifyStackFrom();
    Q_INVOKABLE void modifyStackTo();
    Q_INVOKABLE void loadStackInfo();
    Q_INVOKABLE void saveData(bool isChaned = false);
    Q_INVOKABLE bool checkItemsStack();
    Q_INVOKABLE void deleteItemsStack();
    Q_INVOKABLE void modifyItemsStack();
    Q_INVOKABLE void resetIndex();

public:
    int getCurStackIndex();
    int getStackCount();
    QString getStackCode();
    QString getTfdtTime();
    int getDischargeTime();
    int getPreventTime();
    int getSendMode();

    QString getCurMode();

    void setStackAutoSetting(QStringList list);

public slots:
    void setStackCode(QString val);
    void setTfdtTime(QString val);
    void setDischargeTime(int val);
    void setPreventTime(int val);
    void setSendMode(int val);

private:
    int m_nCurIndex;
    int m_nStackCount;
    QList<st_stack_info> m_stackInfo;
    st_stack_info m_curStackInfo;

    QString m_nCurMode;
    QMap<int, QString> m_mapModifyStackFrom;
    QMap<int, QString> m_mapModifyStackTo;
    QMap<int, QString> m_mapDeleteStack;

signals:
    void curStackIndexChanged();
    void stackCountChanged();
    void stackCodeChanged();
    void tfdtTimeChanged();
    void dischargeTimeChanged();
    void preventTimeChanged();
    void sendModeChanged();
    void curModeChanged();

};

#endif // STACKSETTINGMODEL_H

