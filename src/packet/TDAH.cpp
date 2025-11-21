#include "TDAH.h"
#include "LogUtil.h"
#include "TOFH.h"
#include "ClientObject.h"
#include <QDebug>

TDAH::TDAH()
{
    m_qMap.clear();
    m_dbMngr = new DBMngr();
    m_sysInfo = CONFIG->getSystemInfo();
    m_nThreadId = -1;
    m_bIsTofh = false;
}

TDAH::~TDAH()
{
    m_dbMngr->close();
    delete m_dbMngr;
}

void TDAH::setThreadId(int id)
{
    m_nThreadId = id;
}

QMap<int, QByteArray> TDAH::getSendMapData()
{
    return m_qMap;
}

void TDAH::resultUpdate(int id)
{
    QStringList qryList;
    qryList.append(QString("UPDATE RAW SET _result = 1 WHERE _id = %1").arg(id));
    m_dbMngr->executeQuery(qryList);
}

void TDAH::resultUpdateDisp(int id)
{
    QStringList qryList;
    qryList.append(QString("UPDATE RAW_DISP SET _result = 1 WHERE _id = %1").arg(id));
    m_dbMngr->executeQuery(qryList);
}

void TDAH::convertFromTDAH_toTFDH(int id, QByteArray data)
{
    QByteArray TFDH = data.left(data.length() - 2);
    if(!TFDH.contains("TDAH"))
        return;
    TFDH.replace("TDAH", "TFDH");

    unsigned short chkSum = dutil::getCRC16(TFDH.data(), TFDH.length());
    TFDH.append((chkSum & 0xFFFF) >> 8);
    TFDH.append(chkSum & 0x00FF);
    size_t tfdhLen = static_cast<unsigned long>(TFDH.length());
    char *tfdh = static_cast<char*>(malloc(tfdhLen*2+1));
    m_dbMngr->hexString(tfdh, TFDH.data(), TFDH.length());
    QStringList qryList;
    qryList.append(QString("UPDATE RAW SET _cmd='TFDH',_rawData='%1' WHERE _id = %2")
                   .arg(tfdh).arg(id));
//    qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);
    m_dbMngr->executeQuery(qryList);
    free(tfdh);
}

void TDAH::create5Min(QDateTime curDt, st_stack_info stackInfo, QList<st_item_info> itemList, QStringList &exceptionItem)
{
    QStringList qryList;
    QList<st_5min> minData;
    QString typeName = "TDAH";

#if 1
    readCollectData(curDt);
#endif
//    LOG_DBG1("%s %d [%s][item len : %d]",  Q_FUNC_INFO, __LINE__, stackInfo.stackCode.toStdString().c_str(), itemList.length() );

    QList<st_5sec> secData;
    foreach(auto item, itemList)
    {
//        LOG_DBG1("%s %d [%s][%s%s%s]",  Q_FUNC_INFO, __LINE__, item.stack.toStdString().c_str(),
//                 item.facCode.toStdString().c_str(), item.facNumber.toStdString().c_str(), item.itemCode.toStdString().c_str());
#if FEATURE_SLAVE_CT_PORT_ERR_MONITOR
        m_bIsOverVoltage = false;
#endif
        secData.clear();
        secData.reserve(60);
        if(GVAR->GetIsPoweredOff())
            secData = read5SecData(item, typeName, true);
        else
            secData = read5SecData(item, typeName, false);
        minData.append(create5MinUiData(item, secData, typeName));
        if(!item.send)
            exceptionItem.append(QString("%1%2%3").arg(item.facCode).arg(item.facNumber).arg(item.itemCode));
    }

    if (!minData.isEmpty())
    {
        checkPreventStatus(minData);
        insert5MinUiData(curDt, minData);
        // 내부 회선용 데이터 생성.
        create5MinRawData(curDt, stackInfo, minData, typeName, true);

        // 공단 전송 하지 않는 항목 삭제
        if(exceptionItem.length() > 0)
            removeUnsend5MinItem(exceptionItem, minData);

        if(typeName=="TODH")
            m_bIsTofh = true;

        create5MinRawData(curDt, stackInfo, minData, typeName);
    }
}

void TDAH::create30Min(QDateTime curDt, st_stack_info stackInfo, QList<st_item_info> itemList, QStringList exceptionItem)
{
    QList<st_30min> ui30MinData;
    QString typeName = "TDAH";

    ui30MinData = create30MinUiData(curDt, itemList, typeName, stackInfo);
    if(!ui30MinData.isEmpty())
    {
        insert30MinUiData(ui30MinData);
        bool isSend = check5MinSendCondition(curDt, stackInfo, ui30MinData);
        // 내부 회선용 데이터 생성.
        create30MinRawData(curDt, stackInfo, ui30MinData, typeName, true);

        if(exceptionItem.length() > 0)
            removeUnsend30MinItem(exceptionItem, ui30MinData);

        if(typeName=="TODH")
            m_bIsTofh = true;

        create30MinRawData(curDt, stackInfo, ui30MinData, typeName);

        // create TNOH
        createTNOHRawData(curDt, stackInfo, ui30MinData, isSend);
    }
    // }
}

void TDAH::createTDAH(QDateTime curDatetime)
{
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
    QDateTime curDt = curDatetime;

    foreach(auto stack, stackInfo)
    {
        if(stack.stackCode != "")
        {
            QList<st_item_info> itemList = CONFIG->getItemInfoAlt(stack.stackCode);
            QStringList exceptionItem;
            create5Min(curDt, stack, itemList, exceptionItem);

            // create 30 min data.
            curDt = curDt.addSecs(-1500);

            if((curDt.toSecsSinceEpoch() % 1800) == 0)
                create30Min(curDt, stack, itemList, exceptionItem);

            curDt = curDt.addSecs(1500);
        }
    }

    checkTofh();
}

void TDAH::createMissedTDAH(QDateTime curDatetime, st_stack_info stack, QString type)
{
    QDateTime curDt = curDatetime;
    QStringList qryList;
    QList<st_5min> minData;
    QStringList removeItems;
    QString typeName = "TDAH";

    QList<st_item_info> itemList = CONFIG->getItemInfoAlt(stack.stackCode);
    if(itemList.length() > 0)
    {
        if(type == "FIV")
        {
            foreach(auto item, itemList)
            {
                QList<st_5sec> secData = read5SecData(item, typeName, true);
                minData.append(create5MinUiData(item, secData, typeName));

                if(!item.send)
                    removeItems.append(QString("%1%2%3").arg(item.facCode).arg(item.facNumber).arg(item.itemCode));
            }

            checkPreventStatus(minData);
            insert5MinUiData(curDt, minData);
            // 내부 회선용 데이터 생성.
        //    create5MinRawData(curDt, minData, typeName, true);

            // 공단 전송 하지 않는 항목 삭제
            if(removeItems.length() > 0)
                removeUnsend5MinItem(removeItems, minData);

            create5MinRawData(curDt, stack, minData, typeName);
        }
        else if(type == "HAF")
        {
            foreach(auto item, itemList)
            {
                if(!item.send)
                    removeItems.append(QString("%1%2%3").arg(item.facCode).arg(item.facNumber).arg(item.itemCode));
            }

            // create 30 min data.
            QList<st_30min> ui30MinData;
            ui30MinData = create30MinUiData(curDt, itemList, typeName, stack);

            if(!ui30MinData.isEmpty())
            {
                insert30MinUiData(ui30MinData);
                bool isSend = check5MinSendCondition(curDt, stack, ui30MinData);
                // 내부 회선용 데이터 생성.
        //        create30MinRawData(curDt, stack, ui30MinData, typeName, true);

                if(removeItems.length() > 0)
                    removeUnsend30MinItem(removeItems, ui30MinData);

                create30MinRawData(curDt, stack, ui30MinData, typeName);

                // create TNOH
                createTNOHRawData(curDt, stack, ui30MinData, isSend);
            }
        }
    }
}

void TDAH::createDummyTDAH(QString curDatetime, st_stack_info stack, QString type)
{
    QList<st_5min> minData;
    QStringList removeItems;
    QString typeName = DATA_TODH;
    QDateTime curDt = QDateTime::fromString(curDatetime, "yyyyMMddhhmm");

    QList<st_item_info> itemList = CONFIG->getItemInfoAlt(stack.stackCode);
    if(itemList.length() > 0)
    {
        if(type == "FIV")
        {
            insertDummyTdahUi5MinData(curDatetime, stack.stackCode, itemList, minData, removeItems);
            // 내부 회선용 데이터 생성.
    //        create5MinRawData(curDt, stack, minData, typeName, true);

            // 공단 전송 하지 않는 항목 삭제
            removeUnsend5MinItem(removeItems, minData);
            // 공단 전송 데이터 생성
            create5MinRawData(curDt, stack, minData, typeName);

            // create 30 min data.

        }
        else if(type == "HAF")
        {
            foreach(auto item, itemList)
            {
                if(!item.send)
                    removeItems.append(QString("%1%2%3").arg(item.facCode).arg(item.facNumber).arg(item.itemCode));
            }

            // ------------------ non Thread
            // QList<st_30min> ui30MinData;
            // QString curDatetime = curDt.addSecs(-1800).toString("yyyyMMddHHmm");
//             insertDummyTdahUi30MinData(curDatetime, stack.stackCode, itemList, ui30MinData, removeItems);

//             // 내부 회선용 데이터 생성.
// //                    create30MinRawData(curDt, stack, ui30MinData, typeName, true);
//             removeUnsend30MinItem(removeItems, ui30MinData);
//             create30MinRawData(curDt, stack, ui30MinData, typeName);
            // ------------------

            QList<st_30min> ui30MinData;
            ui30MinData = create30MinUiData(curDt, itemList, typeName, stack);
            insertDummyTdahUi30MinData(ui30MinData);
            bool isSend = check5MinSendCondition(curDt, stack, ui30MinData);

            // 내부 회선용 데이터 생성.
            if(removeItems.length() > 0)
                removeUnsend30MinItem(removeItems, ui30MinData);
            
            create30MinRawData(curDt, stack, ui30MinData, typeName);

            // create TNOH
            createTNOHRawData(curDt, stack, ui30MinData, isSend);
        }
    }
}


void TDAH::insertDummyTdahUi5MinData(QString curDatetime, QString stackCode, QList<st_item_info> itemList, QList<st_5min> &minData, QStringList &removeItems)
{
    QStringList qryList;
    foreach (auto item, itemList)
    {
        st_5min tmpMin;
        tmpMin.datetime = curDatetime;
        tmpMin.stackCode = stackCode;
        tmpMin.facCode = QString("%1%2").arg(item.facCode).arg(item.facNumber);
        tmpMin.itemCode = item.itemCode;
        tmpMin.analogValue = 0;
        tmpMin.value = 0;
        tmpMin.dataStatus = dwtype::E_STATUS_POWER_FAIL;
        tmpMin.operationStatus = dwtype::E_OPER_STATUS_NO;
        tmpMin.preventionStatus = (item.rep)?dwtype::E_PREV_STATUS_NORMAL:dwtype::E_PREV_STATUS_NONE;

        qryList.append(QString("INSERT INTO UI_5MIN (_datetime, _stack, _facCode, _itemCode, _analogValue"
                               ", _value, _dataStatus, _operStatus, _prevenStatus)"
                               " VALUES (%1, '%2', '%3', '%4', %5"
                               ", %6, %7, %8, %9)")
                       .arg(tmpMin.datetime).arg(tmpMin.stackCode).arg(tmpMin.facCode).arg(tmpMin.itemCode).arg(tmpMin.analogValue)
                       .arg(tmpMin.value).arg(tmpMin.dataStatus).arg(tmpMin.operationStatus).arg(tmpMin.preventionStatus));

        minData.append(tmpMin);

        if(!item.send)
            removeItems.append(QString("%1%2%3").arg(item.facCode).arg(item.facNumber).arg(item.itemCode));
    }
    m_dbMngr->executeQuery(qryList);
}

// void TDAH::insertDummyTdahUi30MinData(QString curDatetime, QString stackCode, QList<st_item_info> itemList, QList<st_30min> &minData, QStringList &removeItems)
// {
//     QStringList qryList;
//     foreach (auto item, itemList)
//     {
//         st_30min tmp30MinData;
//         tmp30MinData.datetime = curDatetime;
//         tmp30MinData.stackCode = stackCode;
//         tmp30MinData.facCode = QString("%1%2").arg(item.facCode).arg(item.facNumber);
//         tmp30MinData.itemCode = item.itemCode;
//         tmp30MinData.value = 0;
//         tmp30MinData.dataStatus = dwtype::E_STATUS_POWER_FAIL;
//         tmp30MinData.operationStatus = 0;
//         tmp30MinData.preventionStatus = dwtype::E_STATUS_POWER_FAIL;

//         qryList.append(QString("INSERT INTO UI_30MIN (_datetime, _stack, _facCode, _itemCode, _value"
//                                ", _dataStatus, _operStatus, _prevenStatus)"
//                                " values ('%1', '%2', '%3', '%4', %5, %6, %7, %8)")
//                        .arg(tmp30MinData.datetime).arg(tmp30MinData.stackCode).arg(tmp30MinData.facCode).arg(tmp30MinData.itemCode).arg(tmp30MinData.value)
//                        .arg(tmp30MinData.dataStatus).arg(tmp30MinData.operationStatus).arg(tmp30MinData.preventionStatus));

//         minData.append(tmp30MinData);

//         if(!item.send)
//             removeItems.append(QString("%1%2%3").arg(item.facCode).arg(item.facNumber).arg(item.itemCode));
//     }
//     m_dbMngr->executeQuery(qryList);
// }

void TDAH::insertDummyTdahUi30MinData(QList<st_30min> minData)
{
    QStringList qryList;

    foreach(auto data, minData)
    {
        qryList.append(QString("INSERT INTO UI_30MIN (_datetime, _stack, _facCode, _itemCode, _value"
                               ", _dataStatus, _operStatus, _prevenStatus)"
                               " values ('%1', '%2', '%3', '%4', %5, %6, %7, %8)")
                       .arg(data.datetime).arg(data.stackCode).arg(data.facCode).arg(data.itemCode).arg(data.value)
                       .arg(data.dataStatus).arg(data.operationStatus).arg(data.preventionStatus));
    }
    
    m_dbMngr->executeQuery(qryList);
}

QStringList TDAH::getTodhMissedDateList(QDateTime begin, QDateTime end, QString stackCode, QString type)
{
    int interval = type=="FIV"?300:1800;
    quint64 beginDt = begin.toMSecsSinceEpoch() / 1000;
    quint64 endDt = end.toMSecsSinceEpoch() / 1000;
    if(type == "FIV")
    {
        endDt -= interval;
        endDt -= (endDt % interval);
    }
    else if(type == "HAF")
    {
        endDt -= interval;
        endDt -= (endDt % interval);
    }

    QStringList listMissedDate;
    while(endDt >= beginDt)
    {
        listMissedDate.append(QDateTime::fromSecsSinceEpoch(endDt).toString("yyyyMMddhhmm"));
        endDt -= interval;
    }

    QString qry = QString("SELECT _datetime FROM RAW WHERE _datetime >= %1"
                           " AND _datetime < %2 AND _stack='%3' AND _type='%4'"
                           " GROUP BY _datetime ORDER BY _datetime ASC")
                   .arg(begin.toString("yyyyMMddhhmm")).arg(end.toString("yyyyMMddhhmm"))
                   .arg(stackCode).arg(type);

//    qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        while( (row=mysql_fetch_row(res)) != nullptr)
            listMissedDate.removeOne(row[0]);

        mysql_free_result(res);
    }

    // Missed 자료를 Thread로 생성하도록 바꾸면서 Missed 자료는 최신 자료부터 생성되어야
    // 전원이 막 켜졌을 때 30분 자료를 만들어야 되는 시간대의 상황에서
    // 5분 데이터 6개가 정상 수집되어 문제를 안일으킨다
    // listMissedDate.sort();
    return listMissedDate;
}

void TDAH::createMissedData(QDateTime begin, QDateTime end)
{
    st_stack_info stack = CONFIG->getStackInfo(m_nThreadId);
    QString stackCode = stack.stackCode;
    if(stackCode != "")
    {
        QStringList listMissedDate5Min = getTodhMissedDateList(begin, end, stackCode, "FIV");
        QStringList listMissedDate30Min = getTodhMissedDateList(begin, end, stackCode, "HAF");
        
        int missedDateLen5Min = listMissedDate5Min.length();
        int missedDateLen30Min = listMissedDate30Min.length();
        
        if(!GVAR->GetIsPoweredOff() && missedDateLen5Min != 0 && missedDateLen5Min < 5)
            GVAR->SetIsPoweredOff(true);

        QString first5Min = "";
        if (missedDateLen5Min > 0)
            first5Min = listMissedDate5Min.at(0);

        for(int i=0; i<missedDateLen5Min; i++)
        {
            // 시간 바뀌기 전 돌고있던 createMissedData Thread 제거
            if (GVAR->GetTimeReset(m_nThreadId))
                break;

            QString strCurDt = listMissedDate5Min.at(i);

            if((i == 0) || missedDateLen5Min < 5)
                createMissedTDAH(QDateTime::fromString(strCurDt, "yyyyMMddhhmm"), stack, "FIV");
            else
                createDummyTDAH(strCurDt, stack, "FIV");
        }

        for(int i=0; i<missedDateLen30Min; i++)
        {
            // 시간 바뀌기 전 돌고있던 createMissedData Thread 제거
            if (GVAR->GetTimeReset(m_nThreadId))
                break;

            QString strCurDt = listMissedDate30Min.at(i);

            if((first5Min == strCurDt) || missedDateLen5Min < 5)
                createMissedTDAH(QDateTime::fromString(strCurDt, "yyyyMMddhhmm"), stack, "HAF");
            else
                createDummyTDAH(strCurDt, stack, "HAF");
        }

        GVAR->SetTimeReset(m_nThreadId, false);
    }
}

void TDAH::generateTransData(bool withTdfh, bool withTnoh)
{

    QDateTime curDt = QDateTime::currentDateTime();
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();

    m_qMap.clear();

    foreach(auto stack, stackInfo)
    {
        if(stack.stackCode != "")
        {
            QString tfdhCond = "_cmd='TDAH'";
#if FEATURE_KECO_AUTHENTICATION_MODE
            if(stack.tfdtTime == "9999" && withTdfh)
                tfdhCond.append(" OR _cmd='TFDH'");
#else
            if (withTdfh)
                tfdhCond.append(" OR _cmd='TFDH'");
#endif
            QString sendOption = "";
            switch (stack.sendType) {
            case 0: //  30min (conditionally 5min - TNOH)
                if (withTnoh)
                    tfdhCond.append(" OR _cmd='TNOH'");
                // sendOption.append(" AND _type='HAF'");  //  30min
                break;
            case 1: //  5min, 30min
                break;
            case 2: //  5min
                sendOption.append(" AND _type='FIV'");
                break;
            }

            QString qry = QString("SELECT _id, _rawData FROM RAW WHERE _stack='%1' AND _result=0"
                                   " AND _datetime >= %2 AND _datetime < %3 AND (%4) %5"
                                   " ORDER BY _datetime ASC")
                           .arg(stack.stackCode)
                           .arg(curDt.addDays(-3).toString("yyyyMMddhhmm")).arg(curDt.toString("yyyyMMddhhmm"))
                           .arg(tfdhCond).arg(sendOption);

//            qDebug() << Q_FUNC_INFO << __LINE__ << qry;

            MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
            if (res != nullptr)
            {
                MYSQL_ROW row;

                while( (row=mysql_fetch_row(res)) != nullptr)
                {
                    QString _id=row[0], _rawData =row[1];
                    m_qMap.insert(_id.toInt(), QByteArray::fromHex(_rawData.toUtf8()));
                }
                mysql_free_result(res);

                if(((curDt.toString("mm") == "00") || (curDt.toString("mm") == "30"))
                    && stack.sendType == 0)
                    generateTodhData(stack.stackCode);
            }
        }
    }
}

void TDAH::generateTransDataToDisp(bool is30Min)
{
    QDateTime curDt = QDateTime::currentDateTime();
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();

    m_qMap.clear();

    foreach(auto stack, stackInfo)
    {
        if(stack.stackCode != "")
        {
            QString sendOption = " _type='FIV'";

            if(is30Min == true)
                sendOption.append(" OR _type = 'HAF'");

            QString qry = QString("SELECT _id, _rawData FROM RAW_DISP WHERE _stack='%1' AND _result=0"
                                   " AND (%2)")
                           .arg(stack.stackCode)
                           .arg(sendOption);

//            qDebug() << Q_FUNC_INFO << __LINE__ << qry;

            MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
            if (res != nullptr)
            {
                MYSQL_ROW row;

                while( (row=mysql_fetch_row(res)) != nullptr)
                {
                    QString _id=row[0], _rawData =row[1];
                    m_qMap.insert(_id.toInt(), QByteArray::fromHex(_rawData.toUtf8()));
                }
                mysql_free_result(res);
            }
        }
    }
}

void TDAH::generateTodhData(QString stack)
{
    QDateTime curDt = QDateTime::currentDateTime();
    QString qry = QString("SELECT _id, _rawData FROM RAW WHERE _stack='%1' AND _result=0"
                           " AND _datetime >= %2 AND _datetime < %3 AND _cmd='TODH'"
                           " ORDER BY _datetime ASC")
                   .arg(stack).arg(curDt.addSecs(-1860).toString("yyyyMMddhhmm")).arg(curDt.toString("yyyyMMddhhmm"));

//    qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QString _id=row[0], _rawData =row[1];
            QByteArray data = QByteArray::fromHex(_rawData.toUtf8());
            QByteArray TDAH = data.left(data.length() - 2);
            TDAH.replace("TODH", "TDAH");
            unsigned short chkSum = dutil::getCRC16(TDAH.data(), TDAH.length());
            TDAH.append((chkSum & 0xFFFF) >> 8);
            TDAH.append(chkSum & 0x00FF);
            m_qMap.insert(_id.toInt(), TDAH);
        }
        mysql_free_result(res);
    }
}

void TDAH::generateTfdhTransData()
{
    QDateTime curDt = QDateTime::currentDateTime();
    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();

    foreach(auto stack, stackInfo)
    {
        if((stack.stackCode != "" ) && (stack.tfdtTime == QDateTime::currentDateTime().toString("hhmm")))
        {
            QString tfdtCond = "_cmd='TFDH'";

            QString qry = QString("SELECT _id, _rawData FROM RAW WHERE _stack='%1' AND _result=0"
                                   " AND _datetime >= %2 AND _datetime < %3 AND (%4)"
                                   " ORDER BY _datetime ASC")
                           .arg(stack.stackCode)
                           .arg(curDt.addDays(-3).toString("yyyyMMddhhmm")).arg(curDt.toString("yyyyMMddhhmm"))
                           .arg(tfdtCond);
            MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
            if (res != nullptr)
            {
                MYSQL_ROW row;
                while( (row=mysql_fetch_row(res)) != nullptr)
                {
                    QString _id=row[0], _rawData =row[1];
                    m_qMap.insert(_id.toInt(), QByteArray::fromHex(_rawData.toUtf8()));
                }
                mysql_free_result(res);
            }
        }
    }
}

void TDAH::readCollectData(QDateTime dt)
{
    QStringList qryList;
    qryList.append(QString("DELETE FROM TMP_UI_5SEC"));
    m_dbMngr->executeQuery(qryList);

    QString qry = QString("SELECT _stack, _facCode, _itemCode, _analogValue, _value, _dataStatus"
                          ", _operStatus, _prevenStatus"
                           " FROM UI_5SEC_%1 WHERE _datetime >= '%2%3' AND _datetime < '%4%5'")
                          .arg(dt.toString("yyyyMMdd"))
                          .arg(dt.toString("yyyyMMddhhmm")).arg("00")
                          .arg(dt.addSecs(300).toString("yyyyMMddhhmm")).arg("00");

//    qDebug() << Q_FUNC_INFO << __LINE__ << qry;

    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;

        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            qryList.clear();
            qryList.append(QString("INSERT INTO TMP_UI_5SEC (_stack, _facCode, _itemCode"
                                ", _analogValue, _value, _dataStatus, _operStatus"
                                ", _prevenStatus)"
                                " VALUES ('%1', '%2', '%3', '%4'"
                                ", %5, %6, %7, %8)")
                            .arg(row[0]).arg(row[1]).arg(row[2])
                            .arg(row[3]).arg(row[4]).arg(row[5]).arg(row[6]).arg(row[7]));
            m_dbMngr->executeQuery(qryList);
        }
    //    m_dbMngr->executeQuery(qryList);
        mysql_free_result(res);
    }
}

QList<st_5sec> TDAH::read5SecData(st_item_info itemInfo, QString &typeName, bool ignoreDisconn)
{
    QString sStack = itemInfo.stack;
    QString sfacCode = QString("%1%2").arg(itemInfo.facCode).arg(itemInfo.facNumber);
    QString sItemCode = itemInfo.itemCode;
    QList<st_5sec> secData;
    int secDataLen = 0;

    st_5sec spareSecData;
    spareSecData.stackCode = sStack;
    spareSecData.facCode = sfacCode;
    spareSecData.itemCode = sItemCode;
    spareSecData.analogValue = 0;
    spareSecData.normalValue = 0;
    spareSecData.abnormalValue = 0;
    spareSecData.dataStatus = dwtype::E_STATUS_POWER_FAIL;
    spareSecData.operationStatus = dwtype::E_OPER_STATUS_NO;
    spareSecData.preventionStatus = dwtype::E_PREV_STATUS_NORMAL;

#if 0
    QString qry = QString("SELECT _dataStatus, _value, _analogValue, _operStatus, _prevenStatus"
                           " FROM UI_5SEC_%1 WHERE _stack='%2' AND _facCode='%3' AND _itemCode='%4'"
                                   " AND _datetime >= '%5%6' AND _datetime < '%7%8'")
                          .arg(dt.toString("yyyyMMdd"))
                          .arg(sStack).arg(sfacCode).arg(sItemCode)
                          .arg(dt.toString("yyyyMMddhhmm")).arg("00")
                          .arg(dt.addSecs(300).toString("yyyyMMddhhmm")).arg("00");
#else
    QString qry = QString("SELECT _dataStatus, _value, _analogValue, _operStatus, _prevenStatus"
                           " FROM TMP_UI_5SEC WHERE _stack='%1' AND _facCode='%2' AND _itemCode='%3'")
                          .arg(sStack).arg(sfacCode).arg(sItemCode);
#endif
//    qDebug() << qry;

    
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        int fieldCount = static_cast<int>(res->field_count);

        QDateTime curDt = QDateTime::currentDateTime().addSecs(-300);
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QStringList columnData;
            for(int i=0;i<fieldCount;i++)
                columnData.append(row[i]);

            st_5sec tmpSecData;
            tmpSecData.datetime = curDt.toString("yyyyMMddhhmm");
            tmpSecData.stackCode = sStack;
            tmpSecData.facCode = sfacCode;
            tmpSecData.itemCode = sItemCode;

            int _dataStatus = columnData[0].toInt();
            double _value = columnData[1].toDouble();
            double _analogValue = columnData[2].toDouble();

            if(columnData[0].toInt() != dwtype::E_STATUS_NORMAL)
            {
                tmpSecData.abnormalValue = _value;
                tmpSecData.abnormalAiValue = _analogValue;
            }
            else
            {
                tmpSecData.normalValue = _value;
                tmpSecData.normalAiValue = _analogValue;
            }

    #if FEATURE_SLAVE_CT_PORT_ERR_MONITOR
            if(_analogValue >= itemInfo.max)
                m_bIsOverVoltage = true;
    #endif

            tmpSecData.dataStatus= _dataStatus;
            tmpSecData.operationStatus= columnData[3].toInt();
            tmpSecData.preventionStatus = columnData[4].toInt();

            secData.append(tmpSecData);
        }
        mysql_free_result(res);

        secDataLen = secData.length();
        if(secDataLen == 0)
            typeName = "TODH";
        else
        {
            st_5sec lastSecData = secData[secDataLen - 1];

            // 5초 자료의 짧은 손실 시 방지시설 비정상 전원단절이 아닌 마지막 자료상태 유지 처리
            // 우선순위 판단으로 전원단절이 될 경우 같은 XGATE인데 아이템마다 전원단절 상태가 통일되지 않아서
            // TDDH 통계나 테스트할 때 이상하게 보고되어서 혼란을 야기
            if(secDataLen > 30)
            {
                if(lastSecData.dataStatus == dwtype::E_STATUS_COMM_ERR)
                    spareSecData.dataStatus = dwtype::E_STATUS_COMM_ERR;
                else if(lastSecData.dataStatus == dwtype::E_STATUS_ABNORMAL)
                {
                    spareSecData.dataStatus = dwtype::E_STATUS_ABNORMAL;
                    spareSecData.abnormalValue = lastSecData.normalValue;
                    spareSecData.abnormalAiValue = lastSecData.analogValue;
                }
            }
            
            // 5분 자료의 짧은 손실 시 부족한 5초 자료는 마지막 데이터로 채워넣도록 하여 전원단절 방지
            if(ignoreDisconn)
                spareSecData = lastSecData;
        }
    }

    for(int i=secDataLen;i<60;i++)
        secData.append(spareSecData);

    return secData;
}

st_5min TDAH::create5MinUiData(st_item_info itemInfo, QList<st_5sec> secData, QString &typeName)
{
    st_5min tmp5MinData;
    double nomalValue = 0.0;
    double nomalAiValue = 0.0;
    double abnomalValue = 0.0;
    int itemCnt = secData.length();
    int normalStatus = 0, abnormalStatus = 0, commErrStatus = 0, pwFailStatus= 0, mtnStatus = 0;
    int prevAbnormal = 0, prevNormal = 0, prevNone = 0, prevPrevtion = 0, prevDischarge = 0;
    int abnormalOperStatus = 0, normalOperStatus = 0;

    foreach(auto secData, secData)
    {
        tmp5MinData.stackCode = secData.stackCode;
        tmp5MinData.facCode = secData.facCode;
        tmp5MinData.itemCode = secData.itemCode;
        switch (secData.dataStatus) {
        case dwtype::E_STATUS_NORMAL:
            nomalValue += secData.normalValue;
            nomalAiValue += secData.normalAiValue;
            normalStatus++;
            break;

        case dwtype::E_STATUS_ABNORMAL:
            abnomalValue += secData.abnormalValue;
            abnormalStatus++;
            break;

        case dwtype::E_STATUS_COMM_ERR:
            abnomalValue += secData.abnormalValue;
            commErrStatus++;
            break;

        case dwtype::E_STATUS_POWER_FAIL:
            abnomalValue += secData.abnormalValue;
            pwFailStatus++;
            break;

        case dwtype::E_STATUS_MAINTENANCE:
            abnomalValue += secData.abnormalValue;
            mtnStatus++;
            break;
        }

        switch (secData.preventionStatus) {
        case dwtype::E_PREV_STATUS_ABNORMAL:
            prevAbnormal++;
            break;
        case dwtype::E_PREV_STATUS_NORMAL:
            prevNormal++;
            break;
        case dwtype::E_PREV_STATUS_NONE:
            prevNone++;
            break;
        case dwtype::E_PREV_STATUS_ABNORMAL_PREVENTION:
            prevPrevtion++;
            break;
        case dwtype::E_PREV_STATUS_ABNORMAL_DISCHARGE:
            prevDischarge++;
            break;
        }

        switch (secData.operationStatus) {
        case dwtype::E_OPER_STATUS_NO:
            abnormalOperStatus++;
            break;

        case dwtype::E_OPER_STATUS_YES:
            normalOperStatus++;
            break;
        }
    }

    if(itemInfo.rep)
    {
        if(prevNormal > 30)
            tmp5MinData.preventionStatus = dwtype::E_PREV_STATUS_NORMAL;
        else if(prevDischarge > 0)
            tmp5MinData.preventionStatus = dwtype::E_PREV_STATUS_ABNORMAL_DISCHARGE;
        else if(prevPrevtion > 0)
            tmp5MinData.preventionStatus = dwtype::E_PREV_STATUS_ABNORMAL_PREVENTION;
        else
            tmp5MinData.preventionStatus = dwtype::E_PREV_STATUS_ABNORMAL;
    }
    else
    {
        tmp5MinData.preventionStatus = dwtype::E_PREV_STATUS_NONE;
    }

    if(normalStatus > 30)
    {
        tmp5MinData.value = round((nomalValue/normalStatus) * 100)/100;
        tmp5MinData.analogValue = round((nomalAiValue/normalStatus) * 100)/100;

        tmp5MinData.dataStatus = dwtype::E_STATUS_NORMAL;

        if(tmp5MinData.value >= itemInfo.stdMin)
        {
            // 공단과 수정 합의 25/09/30
            // if(normalOperStatus > 30)
                tmp5MinData.operationStatus = dwtype::E_OPER_STATUS_YES;
            // else
                // tmp5MinData.operationStatus = dwtype::E_OPER_STATUS_NO;
        }
        else
            tmp5MinData.operationStatus = dwtype::E_OPER_STATUS_NO;
    }
    else
    {
        tmp5MinData.value = round(((nomalValue + abnomalValue)/ 60 ) * 100 ) / 100;
        tmp5MinData.analogValue = round(((nomalAiValue +abnomalValue)/60) * 100)/100;

        if(mtnStatus > 0)
            tmp5MinData.dataStatus = dwtype::E_STATUS_MAINTENANCE;
        else if((pwFailStatus > 2) || (itemCnt < 58))
        {
            tmp5MinData.dataStatus = dwtype::E_STATUS_POWER_FAIL;
            typeName = "TODH";
        }
        else if(commErrStatus > 0)
            tmp5MinData.dataStatus = dwtype::E_STATUS_COMM_ERR;
        else if(abnormalStatus > 0)
            tmp5MinData.dataStatus = dwtype::E_STATUS_ABNORMAL;

        tmp5MinData.operationStatus = dwtype::E_OPER_STATUS_NO;
    }

#if FEATURE_SLAVE_CT_PORT_ERR_MONITOR
    if(m_bIsOverVoltage)
    {
        tmp5MinData.value = itemInfo.outMax;
        tmp5MinData.analogValue = itemInfo.max;
    }
#endif

//    qDebug() << Q_FUNC_INFO << __LINE__ << "=================================================";
//    qDebug() << Q_FUNC_INFO << __LINE__ << tmp5MinData.facCode << tmp5MinData.itemCode;
//    qDebug() << Q_FUNC_INFO << __LINE__ << normalStatus << tmp5MinData.value << tmp5MinData.analogValue << nomalValue << normalStatus;
//    qDebug() << Q_FUNC_INFO << __LINE__ << normalStatus << tmp5MinData.value << tmp5MinData.analogValue << nomalAiValue << normalStatus;
//    qDebug() << Q_FUNC_INFO << __LINE__ << normalStatus << tmp5MinData.value << tmp5MinData.analogValue << nomalValue + abnomalValue << itemCnt;

    tmp5MinData.repCode = itemInfo.repFacCode;

    return tmp5MinData;
}

void TDAH::checkPreventStatus(QList<st_5min> &minData)
{
    QList<st_5min> arr5MinData = minData;
    QList<st_pending_period> pendingList;
    QList<QString> exceptionCode;
    exceptionCode << "b" << "c" << "e" << "f";

    foreach(auto data, arr5MinData)
    {
        if((data.facCode.contains("F")) && (data.itemCode == "A"))
        {
            st_pending_period tmp;
            tmp.fanCode = data.facCode;
            tmp.dataStatus = data.dataStatus;
            tmp.operStatus = data.operationStatus;
            pendingList.append(tmp);
        }
    }

    foreach(auto pendingData, pendingList)
    {
        for(int i=0;i<arr5MinData.length();i++)
        {
            if(exceptionCode.contains(arr5MinData.at(i).itemCode))
                continue;

            if((arr5MinData[i].repCode == pendingData.fanCode)
                    && (arr5MinData[i].dataStatus == dwtype::E_STATUS_NORMAL)
                    && (arr5MinData[i].operationStatus == dwtype::E_OPER_STATUS_YES)
                    && (arr5MinData[i].preventionStatus != dwtype::E_PREV_STATUS_ABNORMAL_DISCHARGE)
                    && (arr5MinData[i].preventionStatus != dwtype::E_PREV_STATUS_ABNORMAL_PREVENTION)
                    && (pendingData.dataStatus == dwtype::E_STATUS_NORMAL)
                    && (pendingData.operStatus == dwtype::E_OPER_STATUS_NO))
            {
                arr5MinData[i].preventionStatus = dwtype::E_PREV_STATUS_ABNORMAL;
            }
        }
    }

    minData.clear();
    minData = arr5MinData;
}

void TDAH::insert5MinUiData(QDateTime curDt, QList<st_5min> minData)
{
    QStringList qryList;
    foreach(auto data, minData)
    {
        qryList.append(QString("INSERT INTO UI_5MIN (_datetime, _stack, _facCode, _itemCode, _analogValue, _value"
                            ", _dataStatus, _operStatus, _prevenStatus)"
                            " values (%1, '%2', '%3', '%4', %5, %6, %7, %8, %9)")
                    .arg(curDt.toString("yyyyMMddhhmm"))
                    .arg(data.stackCode).arg(data.facCode).arg(data.itemCode).arg(data.analogValue).arg(data.value)
                    .arg(data.dataStatus).arg(data.operationStatus)
                    .arg(data.preventionStatus));
    }
    m_dbMngr->executeQuery(qryList);
}

void TDAH::create5MinRawData(QDateTime curDt, st_stack_info stackInfo, QList<st_5min> minData, QString typeName, bool isDisp)
{
    QByteArray tmpHeaderByteArr;
    QByteArray tmpBodyByteArr;
//    tmpHeaderByteArr.append(_cmd);
    tmpHeaderByteArr.append(m_sysInfo.companyCode);
    tmpHeaderByteArr.append(stackInfo.stackCode);

    tmpBodyByteArr.append("FIV");
    tmpBodyByteArr.append(curDt.toString("yyMMddhhmm"));
    tmpBodyByteArr.append(QString::number(minData.length()).rightJustified(2, ' '));

    int dataStatus = 0;

    foreach(auto data, minData)
    {
        tmpBodyByteArr.append(data.facCode);
        tmpBodyByteArr.append(data.itemCode);
        tmpBodyByteArr.append(QString::number(data.value).rightJustified(6, ' '));
        tmpBodyByteArr.append(QString::number(data.dataStatus));
        tmpBodyByteArr.append(QString::number(data.operationStatus));
        tmpBodyByteArr.append(QString::number(data.preventionStatus));

        dataStatus = data.dataStatus;
    }

    QString tbl = (!isDisp)?"RAW":"RAW_DISP";
    if(typeName == "TODH")
    {
        if(dataStatus == dwtype::E_STATUS_POWER_FAIL)
            typeName = "TODH";
        else
            typeName = "TFDH";
    }

    tmpHeaderByteArr.push_front(typeName.toUtf8());
    int totalLen = tmpHeaderByteArr.length() + tmpBodyByteArr.length()
                    + dwtype::E_TOTAL_LEN + dwtype::E_TAIL_LEN;

    tmpHeaderByteArr.append(QString::number(totalLen).rightJustified(4, ' '));

    QByteArray data;
    data.append(tmpHeaderByteArr);
    data.append(tmpBodyByteArr);

    unsigned short chkSum = dutil::getCRC16(data.data(), data.length());
    data.append((chkSum & 0xFFFF) >> 8);
    data.append(chkSum & 0x00FF);

    size_t min5Len = static_cast<unsigned long>(data.length());
    char *min5Data = static_cast<char*>(malloc(min5Len*2+1));
    m_dbMngr->hexString(min5Data, data.data(), data.length());

    QStringList qryList;
    if(isDisp)
    {
        qryList.append(QString("INSERT INTO %1 (_createtime, _datetime, _stack, _cmd, _type, _result, _rawData)"
                                " VALUES ('%2', '%3', '%4', '%5', 'FIV', %6, '%7')")
                                .arg(tbl)
                                .arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz"))
                                .arg(curDt.toString("yyyyMMddhhmm"))
                                .arg(stackInfo.stackCode).arg(typeName)
                                .arg(0).arg(min5Data));
    }
    else
    {
        qryList.append(QString("INSERT INTO %1 (_createtime, _datetime, _stack, _cmd, _type, _result, _rawData)"
                                " VALUES ('%2', '%3', '%4', '%5', 'FIV', %6, '%7')")
                                .arg(tbl)
                                .arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz"))
                                .arg(curDt.toString("yyyyMMddhhmm"))
                                .arg(stackInfo.stackCode).arg(typeName)
                                .arg((stackInfo.sendType==0)?1:0).arg(min5Data));
    }
    m_dbMngr->executeQuery(qryList);

    free(min5Data);
}

void TDAH::removeUnsend5MinItem(QStringList removeItems, QList<st_5min>& minData)
{
    QList<int> removeIdx;
    foreach(auto rmItem, removeItems)
    {
        for(int i=0;i<minData.length();i++)
        {
            if((rmItem.left(5) == minData[i].facCode)
                    && rmItem.right(1) == minData[i].itemCode)
                removeIdx.append(i);
        }
    }

    foreach(auto i, removeIdx)
        minData.removeAt(i);
}


QList<st_5min> TDAH::get30MinItemData(QDateTime curDt, st_item_info item)
{
    QString sStack = item.stack;
    QString sFacCode = QString("%1%2").arg(item.facCode).arg(item.facNumber);
    QString sItemCode = item.itemCode;

    QList<st_5min> minData;
    // Query문 주의점:
    // DISTINCT, MIN()함수, GROUP BY(여러필드사용) 등을 사용할 때
    // 연산이 많이 필요한 Query문이 작성될 경우
    // /tmp 경로에 임시 버퍼로 사용할 파일을 Write하려고 시도하는데
    // /tmp 디렉터리에 권한이 없어서 에러로 프로그램이 무한 재시작이된다
    // 항상 Query문이 /tmp을 사용하는지 확인하고 적당히 간소화 시켜서 작성한다

    // 만약 같은 측정 항목에 대해 2개의 방지시설 정상여부가 다른 자료가 만들어질 경우
    // 아래 DISTINCT는 의도대로 동작하지 않는다
    // QString qry = QString("SELECT DISTINCT _datetime,_value,_dataStatus,_operStatus,_prevenStatus"
    // 아래 Query는 동시간대 2개 만들어져도 중복되게 들어오진 않지만
    // 원하는 레코드를 선택하는 기능은 없다, 나중에 방법을 강구해야한다
    QString qry = QString("SELECT _datetime,_value,_dataStatus,_operStatus,_prevenStatus"
                           " FROM UI_5MIN WHERE _datetime >= %1 AND _datetime < %2"
                           " AND _stack='%3' AND _facCode='%4' AND _itemCode='%5'"
                           " GROUP BY _datetime;")
                        // 여러 필드를 GROUP BY할 경우 연산량이 많아져 /tmp를 사용한다
                        //    " GROUP BY _datetime, _stack, _facCode, _itemCode;")
                   .arg(curDt.toString("yyyyMMddhhmm")).arg(curDt.addSecs(1800).toString("yyyyMMddhhmm"))
                   .arg(sStack).arg(sFacCode).arg(sItemCode);
    MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
    if (res != nullptr)
    {
        MYSQL_ROW row;
        int fieldCount = static_cast<int>(res->field_count);
        while( (row=mysql_fetch_row(res)) != nullptr)
        {
            QStringList columnData;
            for(int i=0;i<fieldCount;i++)
                columnData.append(row[i]);

            st_5min tmpData;
            tmpData.datetime = columnData[0];
            tmpData.stackCode = sStack;
            tmpData.facCode = sFacCode;
            tmpData.itemCode = sItemCode;
            tmpData.value = columnData[1].toDouble();
            tmpData.dataStatus = columnData[2].toInt();
            tmpData.operationStatus = columnData[3].toInt();
            tmpData.preventionStatus = columnData[4].toInt();
            minData.append(tmpData);
        }
        mysql_free_result(res);

    }
    return minData;
}

QList<st_30min> TDAH::create30MinUiData(QDateTime curDt, QList<st_item_info> itemList, QString &typeName, st_stack_info stackInfo)
{
    QList<st_30min> retData;
    foreach (auto item, itemList)
    {
        QList<st_5min> minData = get30MinItemData(curDt, item);

        if(minData.length() == 0)
        {
            QStringList exceptionItem;
            QDateTime missed5MinDt = curDt;
            for(int i=0; i<6; i++)
            {
                create5Min(missed5MinDt, stackInfo, itemList, exceptionItem);
                missed5MinDt = missed5MinDt.addSecs(300);
            }
        }
        // 일반적인 상황에서는 잘 생성되지만 예외 상황으로
        // 6보다 초과할 경우는 get30MinItemData에서 DISTINCT, GROUP BY 쿼리문으로 커버가 되고,
        // 6보다 아래일 경우는 RAW, UI_5MIN, UI_30MIN 테이블의 자료생성 여부와 PDUH 요청으로 재생성되는 상황인지 등을 고려해야 되서
        // 일단 개수가 부족하더라도 만들어지도록 수정
        // if(minData.length() == 6)
        else if(minData.length() != 0)
        {
//            qDebug() << Q_FUNC_INFO << __LINE__ << minData.length();
            double nomalValue = 0.0;
            double abnomalValue = 0.0;
            int normalStatus = 0, abnormalStatus = 0, commErrStatus = 0, pwFailStatus= 0, mtnStatus = 0;
            int prevAbnomalStatus = 0, prevNoneStatus = 0, prevPreventionStatus = 0, prevDischargeStatus = 0;

            QString stackCode, facCode, itemCode;
            double value = 0.0;
            int dataStatus = 0, operCnt = 0, prevStatus = 1;
            foreach(auto data, minData)
            {
                stackCode = data.stackCode;
                facCode = data.facCode;
                itemCode = data.itemCode;
                switch (data.dataStatus) {
                case dwtype::E_STATUS_NORMAL:
                    nomalValue += data.value;
                    normalStatus++;
                    break;

                case dwtype::E_STATUS_ABNORMAL:
                    abnomalValue += data.value;
                    abnormalStatus++;
                    break;

                case dwtype::E_STATUS_COMM_ERR:
                    abnomalValue += data.value;
                    commErrStatus++;
                    break;

                case dwtype::E_STATUS_POWER_FAIL:
                    abnomalValue += data.value;
                    pwFailStatus++;
                    break;

                case dwtype::E_STATUS_MAINTENANCE:
                    abnomalValue += data.value;
                    mtnStatus++;
                    break;
                }

                if(data.operationStatus == 1)
                    operCnt++;

                switch (data.preventionStatus) {
                case dwtype::E_PREV_STATUS_ABNORMAL:
                    prevAbnomalStatus++;
                    break;

                case dwtype::E_PREV_STATUS_NONE:
                    prevNoneStatus++;
                    break;

                case dwtype::E_PREV_STATUS_ABNORMAL_PREVENTION:
                    prevPreventionStatus++;
                    break;

                case dwtype::E_PREV_STATUS_ABNORMAL_DISCHARGE:
                    prevDischargeStatus++;
                    break;
                }
            }

            if(pwFailStatus >= 6)
                typeName = "TODH";
            else
                typeName = "TDAH";

            if(prevDischargeStatus != 0)
                prevStatus = dwtype::E_PREV_STATUS_ABNORMAL_DISCHARGE;
            else if(prevPreventionStatus != 0)
                prevStatus = dwtype::E_PREV_STATUS_ABNORMAL_PREVENTION;
            else if(prevNoneStatus != 0)
                prevStatus = dwtype::E_PREV_STATUS_NONE;
            else if(prevAbnomalStatus != 0)
                prevStatus = dwtype::E_PREV_STATUS_ABNORMAL;

            if(normalStatus >= 5)
                value = round((nomalValue/(double)normalStatus)*100)/100;
            else
                value = round(((nomalValue + abnomalValue) / (normalStatus + abnormalStatus + commErrStatus + pwFailStatus + mtnStatus)) * 100)/100;

            if(normalStatus >= 3)
                dataStatus = 0;
            else
            {
                if(mtnStatus != 0)
                    dataStatus = dwtype::E_STATUS_MAINTENANCE;
                else if(pwFailStatus != 0)
                {
                    dataStatus = dwtype::E_STATUS_POWER_FAIL;
                    typeName = "TODH";
                }
                else if(commErrStatus != 0)
                    dataStatus = dwtype::E_STATUS_COMM_ERR;
                else if(abnormalStatus != 0)
                    dataStatus = dwtype::E_STATUS_ABNORMAL;
            }

            st_30min tmp30MinData;
            tmp30MinData.datetime = curDt.toString("yyyyMMddHHmm");
            tmp30MinData.stackCode = stackCode;
            tmp30MinData.facCode = facCode;
            tmp30MinData.itemCode = itemCode;
            tmp30MinData.value = value;
            tmp30MinData.dataStatus = dataStatus;
            tmp30MinData.operationStatus = operCnt;
            tmp30MinData.preventionStatus = prevStatus;
            retData.append(tmp30MinData);
        }
    }
    return retData;
}

void TDAH::insert30MinUiData(QList<st_30min> ui30MinData)
{
    QStringList qryList;
    foreach(auto data, ui30MinData)
    {
        qryList.append(QString("INSERT INTO UI_30MIN (_datetime, _stack, _facCode, _itemCode, _value"
                            ", _dataStatus, _operStatus, _prevenStatus)"
                            " values ('%1', '%2', '%3', '%4', %5, %6, %7, %8)")
                    .arg(data.datetime).arg(data.stackCode).arg(data.facCode).arg(data.itemCode).arg(data.value)
                    .arg(data.dataStatus).arg(data.operationStatus).arg(data.preventionStatus));
    }
    m_dbMngr->executeQuery(qryList);
}

bool TDAH::check5MinSendCondition(QDateTime curDt, st_stack_info stackInfo, QList<st_30min> ui30MinData)
{
    bool isSend = false;
    if(stackInfo.sendType == 0)
    {
        foreach(auto data, ui30MinData)
        {
            if(data.facCode.contains("E") && (data.itemCode == "A"))
            {
                if((data.operationStatus != 0) && (data.operationStatus != 6))
                {
                    isSend = true;
                    break;
                }

                if((data.preventionStatus == dwtype::E_PREV_STATUS_ABNORMAL)
                    || (data.preventionStatus == dwtype::E_PREV_STATUS_ABNORMAL_PREVENTION)
                    || (data.preventionStatus == dwtype::E_PREV_STATUS_ABNORMAL_DISCHARGE))
                {
                    isSend = true;
                    break;
                }
            }
        }

        if(isSend)
        {
            QStringList qryList;
            qryList.append(QString("UPDATE RAW SET _result=0 WHERE _stack='%1' AND _datetime>='%2' AND _datetime<'%3' AND _type='FIV'")
                           .arg(stackInfo.stackCode)
                           .arg(curDt.toString("yyyyMMddhhmm")).arg(curDt.addSecs(1800).toString("yyyyMMddhhmm")));
//            qDebug() << Q_FUNC_INFO << __LINE__ << qryList.at(0);
            m_dbMngr->executeQuery(qryList);
        }
    }
    return isSend;
}

void TDAH::create30MinRawData(QDateTime curDt, st_stack_info stackInfo, QList<st_30min> uiData, QString typeName, bool isDisp)
{
    QByteArray tmpHeaderByteArr;
    QByteArray tmpBodyByteArr;
    tmpHeaderByteArr.append(m_sysInfo.companyCode);
    tmpHeaderByteArr.append(stackInfo.stackCode);

    tmpBodyByteArr.append("HAF");
    tmpBodyByteArr.append(curDt.toString("yyMMddhhmm"));
    tmpBodyByteArr.append(QString::number(uiData.length()).rightJustified(2, ' '));

    int dataStatus = 0;
    foreach(auto data, uiData)
    {
        tmpBodyByteArr.append(data.facCode);
        tmpBodyByteArr.append(data.itemCode);
        tmpBodyByteArr.append(QString::number(data.value).rightJustified(6, ' '));
        tmpBodyByteArr.append(QString::number(data.dataStatus));
        tmpBodyByteArr.append(QString::number(data.operationStatus));
        tmpBodyByteArr.append(QString::number(data.preventionStatus));

        dataStatus = data.dataStatus;
    }

    QString tbl = (!isDisp)?"RAW":"RAW_DISP";
    if(typeName == "TODH")
    {
        if(dataStatus == dwtype::E_STATUS_POWER_FAIL)
            typeName = "TODH";
        else
            typeName = "TFDH";
    }

    tmpHeaderByteArr.push_front(typeName.toUtf8());

    int totalLen = tmpHeaderByteArr.length() + tmpBodyByteArr.length()
                    + dwtype::E_TOTAL_LEN + dwtype::E_TAIL_LEN;

    tmpHeaderByteArr.append(QString::number(totalLen).rightJustified(4, ' '));

    QByteArray data;
    data.append(tmpHeaderByteArr);
    data.append(tmpBodyByteArr);

    unsigned short chkSum = dutil::getCRC16(data.data(), data.length());
    data.append((chkSum & 0xFFFF) >> 8);
    data.append(chkSum & 0x00FF);

    size_t min30Len = static_cast<unsigned long>(data.length());
    char *min30Data = static_cast<char*>(malloc(min30Len*2+1));
    m_dbMngr->hexString(min30Data, data.data(), data.length());
    QStringList qryList;
    if(isDisp)
    {
        qryList.append(QString("INSERT INTO %1 (_createtime, _datetime, _stack, _cmd, _type, _result, _rawData)"
                                " VALUES ('%2', '%3', '%4', '%5', 'HAF', %6, '%7')")
                                .arg(tbl)
                                .arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz"))
                                .arg(curDt.toString("yyyyMMddhhmm"))
                                .arg(stackInfo.stackCode).arg(typeName)
                                .arg(0).arg(min30Data));
    }
    else
    {
        qryList.append(QString("INSERT INTO %1 (_createtime, _datetime, _stack, _cmd, _type, _result, _rawData)"
                                " VALUES ('%2', '%3', '%4', '%5', 'HAF', %6, '%7')")
                                .arg(tbl)
                                .arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz"))
                                .arg(curDt.toString("yyyyMMddhhmm"))
                                .arg(stackInfo.stackCode).arg(typeName)
                                .arg((stackInfo.sendType!=2)?0:1).arg(min30Data));
    }

    m_dbMngr->executeQuery(qryList);

    free(min30Data);
}

void TDAH::createTNOHRawData(QDateTime curDt, st_stack_info stackInfo, QList<st_30min> uiData, bool isSend)
{
    if((stackInfo.sendType == 0) && (isSend))
    {
        QByteArray tmpTnohHeader;
        QByteArray tmpTnohBody;

        tmpTnohHeader.append("TNOH");
        tmpTnohHeader.append(m_sysInfo.companyCode);
        tmpTnohHeader.append(stackInfo.stackCode);
        tmpTnohBody.append("HAF");
        tmpTnohBody.append(curDt.toString("yyMMddhhmm"));

        int itemCount = 0;
        QByteArray tmpTnohBodyItemData;
        tmpTnohBodyItemData.clear();
        foreach(auto data, uiData)
        {
            if((data.facCode.contains("E")) && (data.itemCode == "A"))
            {
                itemCount++;
                tmpTnohBodyItemData.append(data.facCode);
                tmpTnohBodyItemData.append(data.itemCode);
                tmpTnohBodyItemData.append(QString::number(data.operationStatus));
                tmpTnohBodyItemData.append(QString::number(data.preventionStatus));
            }
        }

        tmpTnohBody.append(QString::number(itemCount).rightJustified(2, ' '));
        tmpTnohBody.append(tmpTnohBodyItemData);

        QString tbl = "RAW";
        int totalLen = tmpTnohHeader.length() + tmpTnohBody.length()
                        + dwtype::E_TOTAL_LEN + dwtype::E_TAIL_LEN;
        tmpTnohHeader.append(QString::number(totalLen).rightJustified(4, ' '));

        QByteArray tnohData;
        tnohData.append(tmpTnohHeader);
        tnohData.append(tmpTnohBody);

        unsigned short chkSum = dutil::getCRC16(tnohData.data(), tnohData.length());
        tnohData.append((chkSum & 0xFFFF) >> 8);
        tnohData.append(chkSum & 0x00FF);

        size_t tnohLen = static_cast<unsigned long>(tnohData.length());
        char *tnoh = static_cast<char*>(malloc(tnohLen*2+1));
        m_dbMngr->hexString(tnoh, tnohData.data(), tnohData.length());
        
        bool isExists = false;
        QString qry = QString("SELECT COUNT(*) FROM %1"
                                " WHERE _datetime='%2' AND _stack='%3' AND _cmd='TNOH'")
                                .arg(tbl)
                                .arg(curDt.toString("yyyyMMddhhmm")).arg(stackInfo.stackCode);
        MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
        if (res != nullptr)
        {
            MYSQL_ROW row;
            if((row=mysql_fetch_row(res)) != nullptr)
            {
                QString cnt = row[0];
                if(cnt.toInt() > 0)
                    isExists = true;
            }
            mysql_free_result(res);

            QStringList qryList;
            if(isExists)
            {
                qryList.append(QString("UPDATE %1 SET _rawData='%2', _result='0'"
                                        " WHERE _datetime='%3' AND _stack='%4' AND _cmd='TNOH'")
                                        .arg(tbl).arg(tnoh)
                                        .arg(curDt.toString("yyyyMMddhhmm")).arg(stackInfo.stackCode));
            }
            else
            {
                qryList.append(QString("INSERT INTO %1 (_createtime, _datetime, _stack, _cmd, _type, _result, _rawData)"
                                    " VALUES ('%2', '%3', '%4', 'TNOH', 'HAF', 0, '%5')")
                                    .arg(tbl)
                                    .arg(QDateTime::currentDateTime().toString("yyyyMMddhhmmsszzz"))
                                    .arg(curDt.toString("yyyyMMddhhmm"))
                                    .arg(stackInfo.stackCode).arg(tnoh));
            }
            m_dbMngr->executeQuery(qryList);
        }

        free(tnoh);
    }
}


void TDAH::removeUnsend30MinItem(QStringList removeItems, QList<st_30min>& uiData)
{
    QList<int> removeIdx;
    foreach(auto rmItem, removeItems)
    {
        for(int i=0;i<uiData.length();i++)
        {
            if((rmItem.left(5) == uiData[i].facCode)
                    && rmItem.right(1) == uiData[i].itemCode)
                removeIdx.append(i);
        }
    }

    foreach(auto i, removeIdx)
        uiData.removeAt(i);
}

void TDAH::checkTofh()
{
    if(m_bIsTofh)
    {
        m_bIsTofh = false;
        TOFH* tofh = new TOFH();
    
        QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
        for(int i=0; i<stackInfo.length(); i++)
        {
            m_nThreadId = i;
            tofh->setThreadId(m_nThreadId);
            tofh->createTOFH();
        }

        tofh->generateTransData(false);

        if(tofh->getSize() > 0)
        {
            CLIENT->setSendEvent(PacketBase::E_MODE_VPN, dwtype::E_DATA_TOFH);
            CLIENT->setSendEvent(PacketBase::E_MODE_DCS, dwtype::E_DATA_TOFH);
        }

        delete tofh;
    }
}

void TDAH::regenerateTDAH(int type, QDateTime datetime, QString stack)
{
    st_stack_info stackInfo = CONFIG->getStackInfo(stack);
    QList<st_item_info> itemList = CONFIG->getItemInfoAlt(stack);
    QStringList exceptionItem;

    if(type == 5)
        create5Min(datetime, stackInfo, itemList, exceptionItem);
    else if(type == 30)
    {
        foreach(auto item, itemList)
        {
            if(!item.send)
                exceptionItem.append(QString("%1%2%3").arg(item.facCode).arg(item.facNumber).arg(item.itemCode));
        }
        create30Min(datetime, stackInfo, itemList, exceptionItem);
    }
}
