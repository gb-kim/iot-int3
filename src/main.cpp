#include <QtWidgets/QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDebug>
#include <QThread>

#include <unistd.h>
#include "dw_features.h"
#include "GlobalVariable.h"
#include "ServerObject.h"
#include "ClientObject.h"

#include "ConfigMngr.h"

// thread
#include "IFaceSingleton.h"
#include "DBCheckThread.h"
#include "SendThread.h"
#include "WorkerThread.h"
#include "CollectThread.h"
#include "AnalogInputThread.h"
#include "AnalogInputType2Thread.h"
#include "RtdThread.h"
#include "TcThread.h"
#include "ModbusRtuRecieveThread.h"
#include "ModbusRtuMasterThread.h"
#include "ModbusTcpSlaveThread.h"
#include "ModbusPowerMeterThread.h"
#include "WatchDogThread.h"
#include "UsbDetectThread.h"

// util
#include "FileUtil.h"
#include "LogUtil.h"
#include "StrUtil.h"
#include "MiscUtil.h"
//#include "CfgMgr.h"

// model
#include <QFontDatabase>
#include "CommonModel.h"
#include "CaptureModel.h"
#include "SystemSettingModel.h"
#include "StackSettingModel.h"
#include "ItemSettingModel.h"
#include "NetworkSettingModel.h"
#include "AnalogInputModel.h"
#include "OverallModel.h"
#include "SearchDataModel.h"
#include "MonitorHistoryModel.h"
#include "MonitorCommModel.h"
#include "SystemTimeModel.h"
#include "DataBackupModel.h"
#include "AutoSettingModel.h"
#include "ModbusSettingModel.h"
#include "MonitorSystemLogModel.h"

// hidden model
#include "HiddenInitModel.h"

// factory model
#include "FactorySetting.h"

// object
#include "MissedDataObject.h"

#ifdef FEATURE_NEW_BOARD_INT_3
    #define RS484_CH1 "/dev/ttyS4"
    #define RS484_CH2 "/dev/ttyS6"
#else
    #define RS484_CH1 "/dev/ttyO1"
    #define RS484_CH2 "/dev/ttyO2"
#endif

static void init_font(QGuiApplication *app)
{
//        qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.zzz") << Q_FUNC_INFO << __LINE__ << "start";
    const std::string  fontFilePath = app->applicationDirPath().toStdString() + "/NanumGothicCoding.ttf";//"/SpoqaHanSansNeo-Medium.otf";

    if (dutil::IsFileExist(fontFilePath))
    {
        int id = QFontDatabase::addApplicationFont(fontFilePath.c_str());
        QString family = QFontDatabase::applicationFontFamilies(id).at(0);
        app->setFont(QFont(family));
    }
//        qDebug() << QDateTime::currentDateTime().toString("yyyy/MM/dd hh:mm:ss.zzz") << Q_FUNC_INFO << __LINE__ << "end";
}

static void init_qml_context(QQmlContext *ctx)
{
    // global
    ctx->setContextProperty("programVersion", PROGRAM_VERSION);
    ctx->setContextProperty("modelName", PROGRAM_NAME);
    ctx->setContextProperty("programRevision", PROGRAM_REVISION);

    // main

    ctx->setContextProperty("commonModel", CommonModel::getInstance());
    ctx->setContextProperty("captureModel", CaptureModel::getInstance());
    ctx->setContextProperty("systemSettingModel", SystemSettingModel::getInstance());
    ctx->setContextProperty("stackSettingModel", StackSettingModel::getInstance());
    ctx->setContextProperty("itemSettingModel", ItemSettingModel::getInstance());
    ctx->setContextProperty("networkSettingModel", NetworkSettingModel::getInstance());    
    ctx->setContextProperty("analogInputModel", AnalogInputModel::getInstance());
    ctx->setContextProperty("overallModel", OverallModel::getInstance());
    ctx->setContextProperty("searchDataModel", SearchDataModel::getInstance());
    ctx->setContextProperty("historyModel", MonitorHistoryModel::getInstance());
    ctx->setContextProperty("monitorCommModel", MonitorCommModel::getInstance());
    ctx->setContextProperty("systemTimeModel", SystemTimeModel::getInstance());
    ctx->setContextProperty("dataBackupModel", DataBackupModel::getInstance());
    ctx->setContextProperty("autoSettingModel", AutoSettingModel::getInstance());
    ctx->setContextProperty("modbusSettingModel", ModbusSettingModel::getInstance());
    ctx->setContextProperty("monitorSystemLogModel", MonitorSystemLogModel::getInstance());

    // hidden
    ctx->setContextProperty("hiddenInitModel", HiddenInitModel::getInstance());

    // Factory
    ctx->setContextProperty("factorySettingModel", FactorySetting::getInstance());

    return;
}

void init_config_file()
{
    CONFIG->checkConfigFile(JSON_CFG_FILE_PATH);
    CONFIG->checkConfigFile(JSON_STACK_CFG_FILE_PATH);
    CONFIG->checkConfigFile(JSON_ITEM_CFG_FILE_PATH);
    CONFIG->checkConfigFile(JSON_AI_CFG_FILE_PATH);
    CONFIG->checkConfigFile(JSON_TEMP_ETC_CFG_FILE_PATH);
}

static int dw_init_app()
{
    GVAR->SetAppStartTime(static_cast<uint32_t>(time(nullptr)));

    dutil::CreateDir(DW_LOG_FILE_DIR);

    LOG_DBG1("");
    LOG_DBG1("================================================");
    LOG_DBG1("===== %s START (pid: %d) =====\r", PROGRAM_NAME, getpid());
    LOG_DBG1("===== %s VERSION  : %s =====\r", PROGRAM_NAME, PROGRAM_VERSION);
    LOG_DBG1("===== %s REVISION : %s =====\r", PROGRAM_NAME, PROGRAM_REVISION);
    LOG_DBG1("===== %s PROTOCOL : %s =====\r", PROGRAM_NAME, PROGRAM_PROTOCOL_VERSION);
    LOG_DBG1("===== %s EXHIBITION : %d =====\r", PROGRAM_NAME, F_RUN_ON_EXHIBITION_MODE);
    qDebug("================================================");
    qDebug("===== %s START (pid: %d) =====\r", PROGRAM_NAME, getpid());
    qDebug("===== %s VERSION  : %s =====\r", PROGRAM_NAME, PROGRAM_VERSION);
    qDebug("===== %s REVISION : %s =====\r", PROGRAM_NAME, PROGRAM_REVISION);
    qDebug("===== %s PROTOCOL : %s =====\r", PROGRAM_NAME, PROGRAM_PROTOCOL_VERSION);
    qDebug("===== %s EXHIBITION : %d =====\r", PROGRAM_NAME, F_RUN_ON_EXHIBITION_MODE);
    DBMngr db;
    db.init();

    init_config_file();

    LOG_DBG1("===== %s MODEL : %s =====\r", PROGRAM_NAME, CONFIG->getSystemInfo().gwModel.toStdString().c_str());
    LOG_DBG1("===== %s RELEASE : %s =====\r", PROGRAM_NAME, RELEASE_DATE);
    qDebug("===== %s MODEL : %s =====\r", PROGRAM_NAME, CONFIG->getSystemInfo().gwModel.toStdString().c_str());
    qDebug("===== %s RELEASE : %s =====\r", PROGRAM_NAME, RELEASE_DATE);
    if(CONFIG->getEtcValue("POWER METER").toInt())
    {
        LOG_DBG1("===== %s Enable MODBUS power meter(GIMAC-1000) =====\r", PROGRAM_NAME);
        qDebug("===== %s Enable MODBUS power meter(GIMAC-1000) =====\r", PROGRAM_NAME);
    }
    if(CONFIG->getModbusTcpStatus())
    {
        LOG_DBG1("===== %s Enable MODBUS TCP Monitoring =====\r", PROGRAM_NAME);
        qDebug("===== %s Enable MODBUS TCP Monitoring =====\r", PROGRAM_NAME);
    }

    // 2. client & server service init
    CLIENT->init();
    SERVER->init();

    return 0;
}

static int dw_start_threads()
{
    IFaceSingleton::getInstance<DBCheckThread>()->startThread();

#ifndef FEATURE_NEW_BOARD_INT_3
    IFaceSingleton::getInstance<AnalogInputThread>()->startThread();
#else
    IFaceSingleton::getInstance<AnalogInputType2Thread>()->startThread();
#endif

    IFaceSingleton::getInstance<CollectThread>()->startThread();
    IFaceSingleton::getInstance<WorkerThread>()->startThread();
    IFaceSingleton::getInstance<SendThread>()->startThread();
//    IFaceSingleton::getInstance<NtpMinDataThread>()->startThread();
#ifdef FEATURE_BOARD_ONLY
//    IFaceSingleton::getInstance<RtdThread>()->startThread();
//    IFaceSingleton::getInstance<TcThread>()->startThread();
#endif

//    IFaceSingleton::getInstance<UsbKeyCheckThread>()->startThread();



    return 0;
}

int main(int argc, char *argv[])
{
    // initialize random number generator
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

//    crash test
//    *(int*)0 = 0;

    dw_init_app();
    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));

    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    //QGuiApplication app(argc, argv);
    QApplication app(argc, argv);

//    qDebug("main thread handle: %p", static_cast<void*>(app.thread()));

    QQmlApplicationEngine engine;
    QQmlContext *pRootCtx = engine.rootContext();


    init_font(&app);
    init_qml_context(pRootCtx);


    const QUrl url(QStringLiteral("qrc:/qml/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);

    // ------------ PThread
    dw_start_threads();

    // ------------ QThread
    UsbDetectThread usbDetectThread;
    usbDetectThread.start();

#if (!F_RUN_ON_WINDOWS)
    ModbusTcpSlaveThread modbusTcpSlaveThread;
    modbusTcpSlaveThread.start();

    ModbusRtuRecieveThread ModbusRtuRecieveThread[2];
    ModbusRtuMasterThread ModbusRtuMasterThread[2];
    ModbusPowerMeterThread mbPowerThread;

    ModbusRtuRecieveThread[0].setDevice(RS484_CH1, 1);
    ModbusRtuRecieveThread[1].setDevice(RS484_CH2, 2);
    ModbusRtuMasterThread[0].setDevice(RS484_CH1, 1);
    ModbusRtuMasterThread[1].setDevice(RS484_CH2, 2);
    mbPowerThread.setDevice(RS484_CH2);

    bool bUsePowerMeter = CONFIG->getEtcValue("POWER METER").toInt();
    int nProtocolType  = CONFIG->getEtcValue("PROTOCOL").toInt();

    if(nProtocolType == 0)  //  modbus
    {
        ModbusRtuMasterThread[0].start();
        if(bUsePowerMeter)
            mbPowerThread.start();
        else
            ModbusRtuMasterThread[1].start();
    }
    else    //  signal
    {
        ModbusRtuRecieveThread[0].start();
        if(bUsePowerMeter)
            mbPowerThread.start();
        else
            ModbusRtuRecieveThread[1].start();
    }
#endif

#ifdef FEATURE_NEW_BOARD_INT_3
    WatchDogThread watchDog;
    watchDog.start();
#endif


    MissedDataObject::createMissedObject();

    return app.exec();
}
