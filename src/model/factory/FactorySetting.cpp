#include "FactorySetting.h"
#include "ConfigMngr.h"
#include "AnalogInputModel.h"
#include "GlobalVariable.h"

FactorySetting::FactorySetting(QObject *parent) : QObject(parent)
{
    m_bFactoryStatus = ConfigMngr::getInstance()->getEtcValue("FACTORY CHECK").toInt();

    m_nSlaveId = 0;
    m_nCurSlaveType = 0;
    readItemInfo();
}

FactorySetting* FactorySetting::getInstance()
{
    static FactorySetting  obj;
    return &obj;
}

void FactorySetting::confirmAnalog(int type, int succ)
{
//    qDebug() << Q_FUNC_INFO << __LINE__ << type << succ;
    ConfigMngr::getInstance()->setDbBlock();
    QStringList qryList;
    saveConfirmInfo(type);
    switch (type) {
    case E_MAIN_BOARD_AI:
        if(succ)
        {
            ConfigMngr::getInstance()->setEtcInfoToJson("FACTORY CHECK", "1");
        }
#if !FEATURE_DESKTOP
        system("sync");
        sleep(2);
        system("reboot");
#else
        exit(1);
#endif
        break;
    }
}

void FactorySetting::reboot()
{
    ConfigMngr::getInstance()->setDbBlock();
    ConfigMngr::getInstance()->setEtcInfoToJson("FACTORY CHECK", "1");

    sleep(2);
#if !FEATURE_DESKTOP
    system("reboot");
#else
    exit(1);
#endif
}

bool FactorySetting::isValidSlaveId(int slaveId)
{
    if (m_listValidSlaveId.contains(slaveId))
        return true;

    return false;
}

int FactorySetting::getValidIdTotalCnt()
{
    return m_listValidSlaveId.size();
}

void FactorySetting::readItemInfo()
{
    m_sListitemMax.clear();
    m_sListItemCode.clear();
    m_listValidSlaveId.clear();
    m_bHasItems = false;
    if(m_nSlaveId == 0)
    {
        for(int i=0;i<8;i++)
        {
            m_sListItemCode.append("");
            m_sListitemMax.append("");
        }
    }
    else
    {
        for(int i=0;i<dwtype::SLAVE_CH_MAX;i++)
        {
            m_sListItemCode.append("");
            m_sListitemMax.append("");
        }
    }

    QList<st_item_info> itemInfo = ConfigMngr::getInstance()->getItemInfo();

    foreach (auto item, itemInfo)
    {
        int modbusAddr = item.modbusAddr.toInt();
        if (item.commType == dwtype::E_COMM_MODBUS && !m_listValidSlaveId.contains(modbusAddr))
            m_listValidSlaveId.append(modbusAddr);

        if(m_nSlaveId == 0)
        {
            if(item.commType == dwtype::E_COMM_TYPE_ANALOG)
            {
                int id = item.channel.toInt()-1;
                m_sListItemCode[id] = QString("%1").arg(item.itemCode);
                m_sListitemMax[id] = QString("%1").arg(item.outMax);
                m_bHasItems = true;
            }
        }
        else
        {
            if((item.commType == dwtype::E_COMM_MODBUS)
                    && (m_nSlaveId == modbusAddr))
            {
                int id = item.channel.toInt();
                m_sListItemCode[id] = QString("%1").arg(item.itemCode);
                m_sListitemMax[id] = QString("%1").arg(item.outMax);
                m_bHasItems = true;
            }
        }
    }
//    qDebug() << Q_FUNC_INFO << __LINE__ << m_nSlaveId;
//    qDebug() << Q_FUNC_INFO << __LINE__ << m_sListItemCode;
//    qDebug() << Q_FUNC_INFO << __LINE__ << m_sListitemMax;
    emit hasItemChanged();
    emit listItemCodeChanged();
    emit listItemManChanged();
}

bool FactorySetting::getFacStatus()
{
//    qDebug() << Q_FUNC_INFO << __LINE__ << m_bFactoryStatus;
    return m_bFactoryStatus;
}

void FactorySetting::saveConfirmInfo(int id)
{
    QString path = QString("/app/log/slave_%1").arg(id);
    QFile* file = new QFile(path);
    if(file->open(QIODevice::ReadWrite))
    {
        QString dt = QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.z");
        QTextStream out(file);
        out << dt << "\n";
        if(id == 0)
        {
            QList<double> ai = AnalogInputModel::getInstance()->getValue();
            for(int i=0;i<ai.length();i++)
            {
                out << i << " : " << ai.at(i) << "\n";
            }
        }
        else
        {
            // QMap<int, QVariant> qMap = GVAR->getModbusData(id);
            // for(int i=0;i<qMap.size();i++)
            // {
            //     out << i << " : " << qMap[i].toDouble() << "\n";
            // }
            QList<QVariant> qList = GVAR->getModbusData(id);
            for(int i=0;i<qList.size();i++)
            {
                out << i << " : " << qList[i].toDouble() << "\n";
            }
        }
    }
    file->close();
}

int FactorySetting::getSlaveId()
{
    return m_nSlaveId;
}

int FactorySetting::getSlaveType()
{
    m_nCurSlaveType = CONFIG->getSlaveType(QString::number(m_nSlaveId)).toInt();

    return m_nCurSlaveType;
}

bool FactorySetting::getHasItem()
{
    return m_bHasItems;
}

void FactorySetting::setSlaveId(int idx)
{
//    if(idx > 4)
//    {
//#if FEATURE_BOARD_ONLY
//        system("reboot");
//#else
//        exit(0);
//#endif
//    }

    m_nSlaveId = idx;
    readItemInfo();

    emit slaveIdChanged();
    emit slaveTypeChanged();
}

void FactorySetting::setSlaveType(int type)
{
    m_nCurSlaveType = type;
    emit slaveTypeChanged();
}

QStringList FactorySetting::getListItemCode()
{
    return m_sListItemCode;
}

QStringList FactorySetting::getListItemMax()
{
    return m_sListitemMax;
}
