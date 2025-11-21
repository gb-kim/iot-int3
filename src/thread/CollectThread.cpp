#include "CollectThread.h"
#include <cstdint>
#include <cstdlib>
#include <unistd.h>
#include <QDebug>
#include <QList>
#include <QDateTime>
#include <cmath>

#include "LogUtil.h"

#include "CommonModel.h"
#include "AnalogInputModel.h"
#include "ItemSettingModel.h"
#include "OverallModel.h"

#include "GlobalVariable.h"

CollectThread::CollectThread()
{
    m_listItem.clear();
    m_list5SecData.clear();
    m_dbMngr = new DBMngr();

    m_lstDischargePending.clear();
    m_lstPreventionPending.clear();
    m_bPowerMeterMode = false;
    m_bModbusTcpMode = false;

    m_bExhibitionMode = CONFIG->getEtcValue("EXHIBITION MODE").toInt();

#ifndef FEATURE_KECO_AUTHENTICATION_MODE
    m_bIsPoweredOff = false;
    checkPowerFlicker();
#endif
}

CollectThread::~CollectThread()
{
    delete m_dbMngr;
}

int CollectThread::startThread()
{
    return start(CollectThread::thread_fn, this);
}

CollectThread* CollectThread::getInstance()
{
    static CollectThread  obj;
    return &obj;
}

void* CollectThread::thread_fn(void *arg)
{
    if(!arg) return nullptr;

    CollectThread *pInst = static_cast<CollectThread*>(arg);
    pInst->collect_thread();

    return nullptr;
}

void CollectThread::collect_thread()
{
    DPRINTF("collect thread has been started. \r\n");

    m_bPowerMeterMode = CONFIG->getEtcValue("POWER METER").toInt();
    m_bModbusTcpMode = CONFIG->getModbusTcpStatus();

    while(m_bStarted)
    {
        if(CONFIG->isChangedItemInfo(0x01))
        {
            getSettingInfo();
        }

        if(CommonModel::getInstance()->isMonitored())
        {
            double AnalogIn[dwtype::AI_CH_MAX] = {0.0, };
            GVAR->GetAnalogInput(AnalogIn);
            int channel = AnalogInputModel::getInstance()->getCurIndex();
//            qDebug() << Q_FUNC_INFO << __LINE__ << channel;
            if(channel == 0)
                AnalogInputModel::getInstance()->setAnalogInputValue(AnalogIn);
        }

        if (GVAR->GetTimeReset5Sec())
        {
            GVAR->SetTimeReset5Sec(false);
            resetPendingTime(GVAR->GetTimeResetCurDt());

            usleep(1000 * 1000);
            continue;
        }

        if((QTime::currentTime().second() % E_DB_INSERT_CYCLE) == 0)
        {
            create5secData();
            insert5secData();
            setUiDataToModel();
        }
        usleep(1000 * 1000);  // wait for 1000ms
    }

    return;
}

void CollectThread::checkDischargeFacilityList(QList<stDischargePending> data)
{
    if(data.size() == 0)
    {
        m_lstDischargePending.clear();
        return;
    }

    if(m_lstDischargePending.size() == 0)
    {
        m_lstDischargePending = data;
    }
    else
    {
        QList<stDischargePending> newList = data;
        QList<stDischargePending> curList = m_lstDischargePending;
        QList<stDischargePending> resultList;

        for(int i=0; i<newList.size(); i++)
        {
            stDischargePending newPending = newList.at(i);
            bool isExsit = false;
            for(int j=0; j<curList.size(); j++)
            {
                stDischargePending curPending = curList.at(j);
                if (curPending.sDischargeUniqueCode == newPending.sDischargeUniqueCode)
                {
                    resultList.append(curPending);
                    isExsit = true;
                    break;   
                }
            }

            if(!isExsit)
                resultList.append(newPending);
        }

        m_lstDischargePending = resultList;
    }
}

void CollectThread::checkPreventionFacilityList(QList<stPreventionPending> data)
{
    if(data.size() == 0)
    {
        m_lstPreventionPending.clear();
        return;
    }

    if(m_lstPreventionPending.size() == 0)
    {
        m_lstPreventionPending = data;
    }
    else
    {
        QList<stPreventionPending> newList = data;
        QList<stPreventionPending> curList = m_lstPreventionPending;
        QList<stPreventionPending> resultList;

        for(int i=0; i<newList.size(); i++)
        {
            stPreventionPending newPending = newList.at(i);
            bool isExsit = false;
            for(int j=0; j<curList.size(); j++)
            {
                stPreventionPending curPending = curList.at(j);
                if (curPending.sPreventionUniqueCode == newPending.sPreventionUniqueCode)
                {
                    resultList.append(curPending);
                    isExsit = true;
                    break;
                }
            }

            if(!isExsit)
                resultList.append(newPending);
        }

        m_lstPreventionPending = resultList;
    }
}

void CollectThread::getSettingInfo()
{
    m_listItem = CONFIG->getItemInfo();
    QList<st_item_info> altItemList = CONFIG->getItemInfoAlt();

    QList<stDischargePending> lstDischargePending;
    QList<stPreventionPending> lstPreventionPending;
    lstDischargePending.clear();
    lstPreventionPending.clear();

    QList<QString> duplicateCheck;
    foreach(auto item, altItemList)
    {
        QString dischargeUniqueCode = QString("%1%2%3%4").arg(item.stack).arg(item.facCode).arg(item.facNumber).arg(item.itemCode);
        if(item.rep)
        {
            stDischargePending tmpDischarge;
            tmpDischarge.sDischargeUniqueCode = dischargeUniqueCode;
            tmpDischarge.cDischargeStatus = E_STATUS_TURN_OFF;
            tmpDischarge.qFinishDateTime = QDateTime();
            lstDischargePending.append(tmpDischarge);

            if(!item.repFacCode.isEmpty())
            {
                QString preventionUniqueCode = QString("%1%2%3").arg(item.stack).arg(item.repFacCode).arg(item.itemCode);
                if(!duplicateCheck.contains(preventionUniqueCode))
                {
                    duplicateCheck.append(preventionUniqueCode);
                    stPreventionPending tmpPrevent;
                    tmpPrevent.sPreventionUniqueCode = preventionUniqueCode;
                    tmpPrevent.cPreventionStatus = E_STATUS_TURN_OFF;
                    tmpPrevent.qFinishDateTime = QDateTime();
                    lstPreventionPending.append(tmpPrevent);
#ifndef FEATURE_KECO_AUTHENTICATION_MODE
                    m_mapPreventTurnOffCnt[preventionUniqueCode] = 0;
#endif
                }
            }
        }

#ifndef FEATURE_KECO_AUTHENTICATION_MODE
        m_mapDischargeTurnOnCnt[dischargeUniqueCode] = 0;
        m_mapDischargeTurnOffCnt[dischargeUniqueCode] = 0;
#endif
    }

    checkDischargeFacilityList(lstDischargePending);
    checkPreventionFacilityList(lstPreventionPending);
}

void CollectThread::getAnalogData(double *aiData)
{
    double AnalogIn[dwtype::AI_CH_MAX] = {0.0, };

    GVAR->GetAnalogInput(AnalogIn);
    memcpy(aiData, AnalogIn, sizeof(AnalogIn));

    if(CommonModel::getInstance()->getPageName() == "analogSetting")
        AnalogInputModel::getInstance()->setAnalogInputValue(AnalogIn);
}

QList<QVariant> CollectThread::agingTest(int slaveAddr)
{
    QList<QVariant> ret;

    int slaveType = CONFIG->getSlaveType(QString::number(slaveAddr)).toInt();
    for (int i=0; i<dwtype::SLAVE_CH_MAX; i++)
    {
        if (slaveType == dwtype::E_SLAVE_TYPE_CT8AI2 || slaveType == dwtype::E_SLAVE_TYPE_CT8AI8)
        {
            if(i < 8)
                ret.append(rand() % 1000);
            else
                ret.append(rand() % 1600 + 400);
        }
        else if (slaveType == dwtype::E_SLAVE_TYPE_CT12AI4)
        {
            if(i < 12)
                ret.append(rand() % 1000);
            else
                ret.append(rand() % 1600 + 400);
        }
        else if (slaveType == dwtype::E_SLAVE_TYPE_AI16)
        {
            ret.append(rand() % 1600 + 400);
        }
    }

    return ret;
}

void CollectThread::create5secData()
{
    QList<QList<QVariant>> qListChannel;
    double AnalogIn[dwtype::AI_CH_MAX] = {0.0, };
    GVAR->GetAnalogInput(AnalogIn);
#if FEATURE_DESKTOP
    for(int i=0;i<dwtype::SLAVE_CNT_MAX;i++)
        qListChannel.append(agingTest(i+1));
#else
    if(m_bExhibitionMode)
    {
        for(int i=0;i<dwtype::SLAVE_CNT_MAX;i++)
            qListChannel.append(agingTest(i+1));
    }
    else
    {
        for(int i=0;i<dwtype::SLAVE_CNT_MAX;i++)
            qListChannel.append(GVAR->getModbusData(i+1));
    }
#endif

    m_list5SecData.clear();
    QString curDateTime = QDateTime::currentDateTime().toString("yyyyMMddhhmmss");

    QList<st_item_info> items = m_listItem;

    // for power meter
    QMap<int, int> modbusSendData;
    // for altermation drive mode
    // 시설코드별로 등록된 교대전류 아이템 목록
    QMap<QString, QMap<QString, st_item_info>> altItemMap = ItemSettingModel::getInstance()->getAltItemMap();
    st_item_info tmpAltItemRep;
    QMap<QString, double> altItemVal;

    // 교대전류(b, c, e, f)를 이용하여 대표전류 생성
    // 교대전류 값을 OR 연산(실제로는 OR 연산이 아니라 자료상태와 우선순위를 따라 정상인 값을 저장)
    QMap<QString, QMap<QString, st_item_info>>::iterator itemMapIter = altItemMap.begin();
    while (itemMapIter != altItemMap.end())
    {
        QString facCode = itemMapIter.key();
        QMap<QString, st_item_info> altItems = itemMapIter.value();
        QString altRepCode = altItems.firstKey();
        double altRepModbusData = 0;
        
        // (측정값 우선순위) 측정자료 (대표, A) 측정값, 자료상태, 기본 연산(OR) 결과는
        // 측정자료(교대1, b) 결과를 우선 적용한다. (우선순위 순서 : b > c > e > f)
        // Automatically ascending sorted by QMap.begin()
        foreach(auto item, altItems)
        {
            if(!altItemVal.contains(facCode))
            {
                tmpAltItemRep = item;

                int modbusAddr = item.modbusAddr.toInt();
                int modbusCh = item.channel.toInt();
                double modbusData = 0;

                modbusData = qListChannel[modbusAddr - 1][modbusCh].toDouble()/100;

                // 가동상태 때만 사용(통신불량이 아니고, 자료상태가 기준값 미만(미가동)이 아니거나, 점검중이 아닐 때)
                if(!(modbusData == -99.99))
                {
                    double regularization = 0;
                    if(item.outUse)
                    {
                        double refVal = (item.outMax - item.outMin) / (item.max - item.min);
                        regularization = refVal * (modbusData - item.min);
                        regularization = round(regularization*100)/100;;
                    }

                    if(!(regularization < item.stdMin) && !(item.maintenance == dwtype::E_STATUS_MAINTENANCE))
                        altItemVal[facCode] = modbusData;
                }

                if(item.itemCode == altRepCode)
                    altRepModbusData = modbusData;
            }
            else
                break;
        }
        
        if(!altItemVal.contains(facCode))
        {
            // 모든 값이 비정상일 때 item 교대전류 b항목(가장높은우선순위)을 우선순위로 저장
            tmpAltItemRep = altItems[altRepCode];
            altItemVal[facCode] = altRepModbusData;
        }

        tmpAltItemRep.itemCode = "A";
        tmpAltItemRep.itemDesc = "전류(대표)";
        if(tmpAltItemRep.facType == 0)
            tmpAltItemRep.rep = true;
        
        items.append(tmpAltItemRep);
        CONFIG->setItemInfoAltRep(tmpAltItemRep);

        itemMapIter++;
    }

    ItemSettingModel::getInstance()->setSyncCreate5Sec(true);

    foreach(auto itemInfo, items)
    {
        st_5sec secData;
        secData.datetime = curDateTime;
        secData.stackCode = itemInfo.stack;
        secData.facCode = QString("%1%2").arg(itemInfo.facCode).arg(itemInfo.facNumber);
        secData.itemCode = itemInfo.itemCode;
        secData.analogValue = 0;
        secData.normalValue = 0;
        secData.abnormalValue = 0;
        secData.inputType = itemInfo.commType;
        secData.isRepresentant = itemInfo.rep;
        secData.repFacCode = itemInfo.repFacCode;

        if(itemInfo.facNumber2 != "")
        {
            int index = itemInfo.facNumber2.indexOf("-");
            if (index != -1)
            {
                QString itemFacCode = itemInfo.facNumber2.left(index);
                QString itemFacNumber = itemInfo.facNumber2.mid(index + 1);

                if(itemFacCode == "E")
                    secData.facNumber.append("배출 ");
                if(itemFacCode == "P")
                    secData.facNumber.append("방지 ");
                if(itemFacCode == "F")
                    secData.facNumber.append("송풍 ");

                secData.facNumber.append(itemFacNumber);
            }
        }

        secData.facDesc = itemInfo.facDesc;

        int channel = itemInfo.channel.toInt();
        double tmpVal = 0;

        if((secData.itemCode == "P") && (m_bPowerMeterMode))
        {
            uint32_t powerValue = GVAR->GetPowerMeterValue();
            uint16_t powerValueGiga = GVAR->GetPowerMeterValueGiga();
            double gigaValue = powerValueGiga * 1000000000;

            uint32_t f;
            f = (powerValue & 0xFFFF0000) >> 16;
            f |= (powerValue & 0x0000FFFF) << 16;
            float floating = 0;
            memcpy(&floating, &f, 4);
            tmpVal = (gigaValue + floating) / 1000;
            tmpVal = static_cast<double>(round(tmpVal * 10)/10);
            secData.analogValue = tmpVal;
            secData.normalValue = secData.analogValue;
            secData.dataStatus = dwtype::E_STATUS_NORMAL;
            secData.operationStatus = dwtype::E_OPER_STATUS_YES;
            secData.preventionStatus = dwtype::E_PREV_STATUS_NONE;

            modbusSendData[4] = powerValueGiga;
            modbusSendData[5] = (powerValue & 0xFFFF0000) >> 16;
            modbusSendData[6] = (powerValue & 0x0000FFFF);
        }
        else
        {
            switch (secData.inputType) {
            case dwtype::E_COMM_TYPE_ANALOG:
                tmpVal = AnalogIn[channel-1];
                break;
            case dwtype::E_COMM_MODBUS:
            {
                int nModAddr = itemInfo.modbusAddr.toInt()-1;
                tmpVal = qListChannel[nModAddr][channel].toDouble()/100;
                break;
            }
            case dwtype::E_COMM_TYPE_RTD:
                tmpVal = GVAR->GetRtdTemperature();
                break;
            case dwtype::E_COMM_TYPE_TC:
                break;
            }

            //  대표 교대전류이면 미리 생성한 값을 사용
            if(itemInfo.drvMode == E_DRIVE_MODE_ALTER && itemInfo.itemCode == "A")
                tmpVal = altItemVal[secData.facCode];

            //   20mA이상 상한에서는 최대 범위값을 표시하고 계측기 자료상태는 정상처리한다.
            // RTD, TC 의 경우 최대값 처리 하지 않는다.
            if(((itemInfo.itemCode == "T") || (itemInfo.itemCode == "t"))
                    && ((secData.inputType == dwtype::E_COMM_TYPE_RTD)
                        || ((secData.inputType == dwtype::E_COMM_MODBUS) && (channel == 8))))
            {
                secData.analogValue = round(tmpVal*100)/100;
            }
            else
            {
                if(secData.inputType == dwtype::E_COMM_TYPE_ANALOG)
                {
                    if(tmpVal >= E_MAIN_BOARD_ANALOG_MAX_VALUE)
                        tmpVal = E_MAIN_BOARD_ANALOG_MAX_VALUE;
                    else if(tmpVal <= 1.0)
                        tmpVal = 0;
                }
                else if(secData.inputType == dwtype::E_COMM_MODBUS)
                {
                    if(tmpVal >= E_SLAVE_BOARD_MODBUS_MAX_VALUE)
                        tmpVal = E_SLAVE_BOARD_MODBUS_MAX_VALUE;
//                    else if(tmpVal <= 0.0)
//                        tmpVal = 0;
                }

                if(tmpVal != 0)
                    secData.analogValue = round(tmpVal*100)/100;
                else
                    secData.analogValue = 0;
            }

            if(((itemInfo.itemCode == "T") || (itemInfo.itemCode == "t"))
                    && ((secData.inputType == dwtype::E_COMM_TYPE_RTD)))
            {
                secData.normalValue = secData.analogValue;
            }
            else
            {
                if(tmpVal != -99.99)
                {
                    double refVal = (itemInfo.outMax - itemInfo.outMin) / (itemInfo.max - itemInfo.min);
                    secData.normalValue = refVal * (tmpVal - itemInfo.min);
                    secData.normalValue = round(secData.normalValue*100)/100;

                    if(itemInfo.outMin < 0)
                    {
                        if(secData.normalValue < (itemInfo.outMin*-1))
                            secData.normalValue += itemInfo.outMin;
                        else
                            secData.normalValue += itemInfo.outMin;
                    }
                }
                else
                {
                    secData.normalValue = 0;
                }
            }

            if((secData.normalValue < 0) && !((itemInfo.itemCode == "T") || (itemInfo.itemCode == "t")))
                secData.normalValue = 0;

            //  ※ 계측기 오차를 감안하여 3.9mA이하부터 비정상범위(실측값으로 표시)로 측정하고
            if(secData.inputType == dwtype::E_COMM_TYPE_ANALOG)
            {
#if FEATURE_KECO_AUTHENTICATION_MODE
                if(secData.analogValue > 3.9)
                {
                    secData.dataStatus = dwtype::E_STATUS_NORMAL;
                    secData.operationStatus = dwtype::E_OPER_STATUS_YES;
                }
                else
                {
                    secData.dataStatus = dwtype::E_STATUS_ABNORMAL;
                    secData.operationStatus = dwtype::E_OPER_STATUS_NO;
                }
#else
                // 현장에서 발생되는 Analog 비정상 상태 제거함.
                secData.dataStatus = dwtype::E_STATUS_NORMAL;
                secData.operationStatus = dwtype::E_OPER_STATUS_YES;
#endif
                if(secData.analogValue < 1)
                    secData.dataStatus = dwtype::E_STATUS_COMM_ERR;
            }
            else if(secData.inputType == dwtype::E_COMM_MODBUS)
            {
                secData.dataStatus = dwtype::E_STATUS_NORMAL;
                secData.operationStatus = dwtype::E_OPER_STATUS_YES;

                if(secData.analogValue == -99.99)
//                    if(secData.analogValue <= 1.0)
                {
                    secData.dataStatus = dwtype::E_STATUS_COMM_ERR;
                    secData.operationStatus = dwtype::E_OPER_STATUS_NO;
                    secData.analogValue = 0;
                }
            }

            if(secData.normalValue < itemInfo.stdMin)
                 secData.operationStatus = dwtype::E_OPER_STATUS_NO;


            if(itemInfo.maintenance == dwtype::E_STATUS_MAINTENANCE)
                secData.dataStatus = itemInfo.maintenance;

            secData.preventionStatus = dwtype::E_PREV_STATUS_NONE;

            if(m_bPowerMeterMode || m_bModbusTcpMode)
            {
                if((secData.inputType == dwtype::E_COMM_TYPE_RTD)
                        || (secData.inputType == dwtype::E_COMM_TYPE_TC))
                    modbusSendData[itemInfo.modbusSendAddr] = secData.normalValue * 100;
                else
                    modbusSendData[itemInfo.modbusSendAddr] = secData.analogValue * 100;
            }
        }

        m_list5SecData.push_back(secData);
    }

    checkDischargePendingStatus();
    checkPreventionPendingStatus();
    checkAbnormalStatus();

    if(m_bPowerMeterMode || m_bModbusTcpMode)
        GVAR->SetModbusSendData(modbusSendData);
}

void CollectThread::insert5secData()
{
    QStringList qryList;
    foreach(auto secData, m_list5SecData)
    {
        qryList.append(QString("INSERT INTO UI_5SEC_%1 (_datetime, _stack, _facCode, _itemCode"
                               ", _analogValue, _value, _dataStatus, _operStatus"
                               ", _prevenStatus)"
                               " VALUES ('%2', '%3', '%4', '%5'"
                               ", %6, %7, %8, %9"
                               ", %10)")
                       .arg(secData.datetime.left(8)).
                       arg(secData.datetime).arg(secData.stackCode).arg(secData.facCode).arg(secData.itemCode)
                       .arg(secData.analogValue).arg(secData.normalValue).arg(secData.dataStatus).arg(secData.operationStatus)
                       .arg(secData.preventionStatus));
    }

    if(qryList.length() > 0)
        m_dbMngr->executeQuery(qryList);
}

void CollectThread::setUiDataToModel()
{
    QList<st_5sec> tmp = m_list5SecData;
    OverallModel::getInstance()->setItemValue(tmp);
}

void CollectThread::checkAbnormalStatus()
{
    QList<st_5sec> list5SecData = m_list5SecData;
    QList<stPreventionPending> lstPreventionPending = m_lstPreventionPending;

    for(int i=0; i<lstPreventionPending.size(); i++)
    {
        stPreventionPending tmpPending = lstPreventionPending.at(i);

        for(int i=0; i<list5SecData.length(); i++)
        {
            if(list5SecData[i].isRepresentant)
            {
                QString preventionUniqueCode = QString("%1%2%3").arg(list5SecData[i].stackCode).arg(list5SecData[i].repFacCode).arg(list5SecData[i].itemCode);
                if(tmpPending.sPreventionUniqueCode == preventionUniqueCode)
                {
#ifndef FEATURE_KECO_AUTHENTICATION_MODE
                    QString dischargeUniqueCode = QString("%1%2%3").arg(list5SecData[i].stackCode).arg(list5SecData[i].facCode).arg(list5SecData[i].itemCode);

                    // 배출시설 가동/미가동 전환중이면 정상 자료
                    if ((m_mapDischargeTurnOnCnt[dischargeUniqueCode])
                        || ((m_mapDischargeTurnOffCnt[dischargeUniqueCode])))
                    {
                        list5SecData[i].preventionStatus = dwtype::E_PREV_STATUS_NORMAL;

                        continue;
                    }

                    if((list5SecData[i].dataStatus == dwtype::E_STATUS_NORMAL)
                        && (list5SecData[i].operationStatus == dwtype::E_OPER_STATUS_YES)
                        && (list5SecData[i].preventionStatus != dwtype::E_PREV_STATUS_ABNORMAL_DISCHARGE)
                        && (list5SecData[i].preventionStatus != dwtype::E_PREV_STATUS_ABNORMAL_PREVENTION)
                        && (!m_mapPreventTurnOffCnt[preventionUniqueCode]))
                    {
                        if(tmpPending.nDataStatus == dwtype::E_STATUS_NORMAL
                            && tmpPending.nOperationStatus == dwtype::E_OPER_STATUS_NO)
                        {
                            list5SecData[i].preventionStatus = dwtype::E_PREV_STATUS_ABNORMAL;
                        }
                    }
#else
                    if((list5SecData[i].dataStatus == dwtype::E_STATUS_NORMAL)
                        && (list5SecData[i].operationStatus == dwtype::E_OPER_STATUS_YES)
                        && (list5SecData[i].preventionStatus != dwtype::E_PREV_STATUS_ABNORMAL_DISCHARGE)
                        && (list5SecData[i].preventionStatus != dwtype::E_PREV_STATUS_ABNORMAL_PREVENTION)
                    {
                        if(tmpPending.nDataStatus == dwtype::E_STATUS_NORMAL
                            && tmpPending.nOperationStatus == dwtype::E_OPER_STATUS_NO)
                        {
                            list5SecData[i].preventionStatus = dwtype::E_PREV_STATUS_ABNORMAL;
                        }
                    }
#endif
                }
            }
        }
    }

    m_list5SecData = list5SecData;
}

void CollectThread::checkDischargePendingStatus()
{
    QList<st_5sec> list5SecData = m_list5SecData;
    QList<stDischargePending> lstDischargePending = m_lstDischargePending;

    // 배출시설의 유예 상태 확인을 위한 배출시설 기준 순회
    for(int i=0; i<list5SecData.length(); i++)
    {
        st_5sec data = list5SecData.at(i);

        if(!data.isRepresentant)
            continue;
        
        QString dischargeUniqueCode = QString("%1%2%3").arg(data.stackCode).arg(data.facCode).arg(data.itemCode);

        stDischargePending *tmpPending = nullptr;
        for(int j=0; j<lstDischargePending.size(); j++)
        {
            tmpPending = &lstDischargePending[j];

            if (dischargeUniqueCode == tmpPending->sDischargeUniqueCode)
            {
#ifndef FEATURE_KECO_AUTHENTICATION_MODE
                // 한번씩 측정값이 요동칠 때 가동유예 트리거 발동 방지를 위한 Count
                int *turnOnCnt = &m_mapDischargeTurnOnCnt[dischargeUniqueCode];
                int *turnOffCnt = &m_mapDischargeTurnOffCnt[dischargeUniqueCode];

                // 배출시설이 켜졌을 때
                if(data.operationStatus == dwtype::E_OPER_STATUS_YES
                    && tmpPending->cDischargeStatus == E_STATUS_TURN_OFF)
                {
                    if(!m_bIsPoweredOff)
                    {
                        *turnOnCnt += 1;

                        if ( *turnOnCnt >= E_INPUT_DELAY_CNT)
                        {
                            tmpPending->qFinishDateTime = CONFIG->getDisWaitTime(data.stackCode);
                            tmpPending->cDischargeStatus = E_STATUS_AFTER_TURN_ON;
                            *turnOnCnt = 0;
                        }
                    }
                    else
                    {
                        m_bIsPoweredOff = false;
                        *turnOnCnt = 0;
                        tmpPending->cDischargeStatus = E_STATUS_TURN_ON;
                    }

                    *turnOffCnt = 0;
                }
                // 배출시설이 꺼졌을 때
                else if((data.operationStatus == dwtype::E_OPER_STATUS_NO)
                        && ((tmpPending->cDischargeStatus == E_STATUS_TURN_ON)
                        || (tmpPending->cDischargeStatus == E_STATUS_AFTER_TURN_ON)))
                {
                    *turnOffCnt += 1;

                    if (*turnOffCnt >= E_INPUT_DELAY_CNT)
                    {
                        tmpPending->cDischargeStatus = E_STATUS_TURN_OFF;
                        tmpPending->qFinishDateTime = QDateTime();
                        *turnOffCnt = 0;
                    }

                    m_bIsPoweredOff = false;
                    *turnOnCnt = 0;
                }
                else
                {
                    m_bIsPoweredOff = false;
                    *turnOnCnt = 0;
                    *turnOffCnt = 0;
                }
#else
                // 배출시설이 켜졌을 때
                if(data.operationStatus == dwtype::E_OPER_STATUS_YES
                    && tmpPending->cDischargeStatus == E_STATUS_TURN_OFF)
                {
                    tmpPending->qFinishDateTime = CONFIG->getDisWaitTime(data.stackCode);
                    tmpPending->cDischargeStatus = E_STATUS_AFTER_TURN_ON;
                }
                // 배출시설이 꺼졌을 때
                else if((data.operationStatus == dwtype::E_OPER_STATUS_NO)
                        && ((tmpPending->cDischargeStatus == E_STATUS_TURN_ON)
                        || (tmpPending->cDischargeStatus == E_STATUS_AFTER_TURN_ON)))
                {
                    tmpPending->cDischargeStatus = E_STATUS_TURN_OFF;
                    tmpPending->qFinishDateTime = QDateTime();
                }
#endif

                if(list5SecData[i].preventionStatus == dwtype::E_PREV_STATUS_NONE)
                    list5SecData[i].preventionStatus = dwtype::E_PREV_STATUS_NORMAL;

                // 가동유예 상태일 때
                if(QDateTime::currentDateTime().toSecsSinceEpoch() < tmpPending->qFinishDateTime.toSecsSinceEpoch()
                    && tmpPending->cDischargeStatus == E_STATUS_AFTER_TURN_ON)
                {
                    list5SecData[i].preventionStatus = dwtype::E_PREV_STATUS_ABNORMAL_DISCHARGE;
                }
#ifndef FEATURE_KECO_AUTHENTICATION_MODE
                // 가동유예 아닐 때 + 가동/미가동 전환중이 아닐 때
                else if (!*turnOnCnt && !*turnOffCnt)
#else
                // 가동유예 아닐 때
                else
#endif
                {
                    if(data.operationStatus == dwtype::E_OPER_STATUS_YES)
                        tmpPending->cDischargeStatus = E_STATUS_TURN_ON;

                    if(data.operationStatus == dwtype::E_OPER_STATUS_NO)
                        tmpPending->cDischargeStatus = E_STATUS_TURN_OFF;
                    
                    tmpPending->qFinishDateTime = QDateTime();
                }

                break;
            }
        }
    }

    m_list5SecData = list5SecData;
    m_lstDischargePending = lstDischargePending;
}

void CollectThread::checkPreventionPendingStatus()
{
    QList<st_5sec> list5SecData = m_list5SecData;
    QList<stPreventionPending> lstPreventionPending = m_lstPreventionPending;

    // 방지시설의 유예 상태 확인을 위한 방지시설 기준 순회
    for(int i=0; i<lstPreventionPending.size(); i++)
    {
        stPreventionPending *tmpPending = &lstPreventionPending[i];

        for(int j=0; j<list5SecData.length(); j++)
        {
            st_5sec data = list5SecData.at(j);

            if(data.isRepresentant)
                continue;

            QString preventionUniqueCode = QString("%1%2%3").arg(data.stackCode).arg(data.facCode).arg(data.itemCode);
            if(preventionUniqueCode == tmpPending->sPreventionUniqueCode)
            {
#ifndef FEATURE_KECO_AUTHENTICATION_MODE
                // 한번씩 기준 미만 값이 들어올 때 중지유예 트리거 발동 방지를 위한 Count
                int *turnOffCnt = &m_mapPreventTurnOffCnt[preventionUniqueCode];
                
                // 방지시설이 켜졌을 때
                if((data.operationStatus == dwtype::E_OPER_STATUS_YES)
                        && ((tmpPending->cPreventionStatus == E_STATUS_TURN_OFF)
                        || (tmpPending->cPreventionStatus == E_STATUS_AFTER_TURN_OFF)))
                {
                    tmpPending->cPreventionStatus = E_STATUS_TURN_ON;
                    tmpPending->qFinishDateTime = QDateTime();
                    *turnOffCnt = 0;
                }
                // 방지시설이 꺼졌을 때
                else if((data.operationStatus == dwtype::E_OPER_STATUS_NO)
                        && (tmpPending->cPreventionStatus == E_STATUS_TURN_ON))
                {
                    *turnOffCnt += 1;
                    if (*turnOffCnt >= E_INPUT_DELAY_CNT)
                    {
                        tmpPending->qFinishDateTime = CONFIG->getPrevWaitTime(data.stackCode);
                        tmpPending->cPreventionStatus = E_STATUS_AFTER_TURN_OFF;
                        *turnOffCnt = 0;
                    }
                }
                else
                    *turnOffCnt = 0;
#else
                // 방지시설이 켜졌을 때
                if((data.operationStatus == dwtype::E_OPER_STATUS_YES)
                        && ((tmpPending->cPreventionStatus == E_STATUS_TURN_OFF)
                        || (tmpPending->cPreventionStatus == E_STATUS_AFTER_TURN_OFF)))
                {
                    tmpPending->cPreventionStatus = E_STATUS_TURN_ON;
                    tmpPending->qFinishDateTime = QDateTime();
                }
                // 방지시설이 꺼졌을 때
                else if((data.operationStatus == dwtype::E_OPER_STATUS_NO)
                        && (tmpPending->cPreventionStatus == E_STATUS_TURN_ON))
                {
                    tmpPending->qFinishDateTime = CONFIG->getPrevWaitTime(data.stackCode);
                    tmpPending->cPreventionStatus = E_STATUS_AFTER_TURN_OFF;
                }
#endif
                if(tmpPending->cPreventionStatus == E_STATUS_AFTER_TURN_OFF)
                {
                    // 중지유예 상태일 때
                    if(QDateTime::currentDateTime().toSecsSinceEpoch() < tmpPending->qFinishDateTime.toSecsSinceEpoch())
                    {
                        for(int k=0; k<list5SecData.length(); k++)
                        {
                            st_5sec dischargeData = list5SecData.at(k);
                            if(dischargeData.isRepresentant)
                            {
                                QString relateiveUniqueCode = QString("%1%2%3").arg(dischargeData.stackCode).arg(dischargeData.repFacCode).arg(dischargeData.itemCode);
                                if(relateiveUniqueCode == preventionUniqueCode
                                    && dischargeData.operationStatus != dwtype::E_OPER_STATUS_NO
                                    && dischargeData.preventionStatus != dwtype::E_PREV_STATUS_ABNORMAL_DISCHARGE)
                                {
                                    list5SecData[k].preventionStatus = dwtype::E_PREV_STATUS_ABNORMAL_PREVENTION;
                                }
                            }
                        }
                    }
                    // 중지유예가 끝났을 때
                    else
                    {
                        if(data.operationStatus == dwtype::E_OPER_STATUS_YES)
                            tmpPending->cPreventionStatus = E_STATUS_TURN_ON;
                        else if(data.operationStatus == dwtype::E_OPER_STATUS_NO)
                            tmpPending->cPreventionStatus = E_STATUS_TURN_OFF;

                        tmpPending->qFinishDateTime = QDateTime();
                    }
                    
                }
                else
                    tmpPending->qFinishDateTime = QDateTime();

                tmpPending->nDataStatus = data.dataStatus;
                tmpPending->nOperationStatus = data.operationStatus;

                break;
            }
        }
    }

    m_list5SecData = list5SecData;
    m_lstPreventionPending = lstPreventionPending;
}

void CollectThread::checkPowerFlicker()
{
    QDateTime endDatetime = QDateTime::currentDateTime();
    QDateTime beginDatetime = endDatetime.addSecs(-1500);
    quint64 endDt = endDatetime.toMSecsSinceEpoch() / 1000;
    endDt -= endDt % 300;
    endDatetime = QDateTime::fromSecsSinceEpoch(endDt);

    QList<st_stack_info> stackInfo = CONFIG->getStackInfo();
    if(stackInfo.length() > 0)
    {
        QString stackCode = stackInfo[0].stackCode;
        QString qry;
        qry.append(QString("SELECT COUNT(*) FROM (SELECT _datetime FROM UI_5MIN"
                            " WHERE _datetime >= %1 AND _datetime < %2 AND _stack='%3'"
                            " GROUP BY _datetime) AS grouped")
                            .arg(beginDatetime.toString("yyyyMMddhhmm"))
                            .arg(endDatetime.toString("yyyyMMddhhmm"))
                            .arg(stackCode));

        MYSQL_RES* res = m_dbMngr->executeSelectQuery(qry);
        if (res != nullptr)
        {
            MYSQL_ROW row;
            while( (row=mysql_fetch_row(res)) != nullptr)
            {
                QString missedCnt = row[0];
                int missedCount = missedCnt.toInt();

                if(missedCount != 0 && missedCount < 5)
                    m_bIsPoweredOff = true;
            }
            mysql_free_result(res);
        }
    }
}

void CollectThread::resetPendingTime(QDateTime prevDt)
{
    QDateTime curDt = QDateTime::currentDateTime();
    qint64 diffSecs = 0;

    for(int i=0; i<m_lstDischargePending.size(); i++)
    {
        diffSecs = prevDt.secsTo(m_lstDischargePending.at(i).qFinishDateTime);

        if (diffSecs > 0)
            m_lstDischargePending[i].qFinishDateTime = curDt.addSecs(diffSecs);
        else
            m_lstDischargePending[i].qFinishDateTime = QDateTime();
    }

    for(int i=0; i<m_lstPreventionPending.size(); i++)
    {
        diffSecs = prevDt.secsTo(m_lstPreventionPending.at(i).qFinishDateTime);

        if (diffSecs > 0)
            m_lstPreventionPending[i].qFinishDateTime = curDt.addSecs(diffSecs);
        else
            m_lstDischargePending[i].qFinishDateTime = QDateTime();
    }
}
