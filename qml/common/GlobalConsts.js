.pragma library
var screenWidth  = 800;
var screenHeight = 480;

var headerHeight = 28;
var footerHeight = 38;

// var bottom_DateTime_y = 453
var bottom_DateTime_y = 0

var titleframeHeight    = 50
var titleframeColor    = "#000000"
var bodyframeColor     = "#000000"

var buttonDefaultColor = "#d6d6d6"
var buttonPressedColor = "#00FFFF"

var colorDarkGray      = "#FFB0B0B0"
var colorLightGray     = "#FFD0D0D0"

var bgColor = "#000000"
var titleColor = "#FFFFFF"
var fontColor = "#FFFFFF"
var borderColor = "#FFFFFF"

var itemNormalStatus = "#444444"
var itemAbnormalStatus = "#F79D2D"

var SCREEN_PASSWORD = "qrc:/qml/CheckPassword.qml"

var SCREEN_MAIN_SCREE = "qrc:/qml/MainScreen.qml"
var SCREEN_MAIN_MENU =  "qrc:/qml/MainMenu.qml"
var SCREEN_MENU_DETAIL =  "qrc:/qml/MenuDetail.qml"

var SCREEN_SETTING_SYSTEM  =    "qrc:/qml/settings/SystemSetting.qml"
var SCREEN_SETTING_STACK   =    "qrc:/qml/settings/StackSetting.qml"
var SCREEN_SETTING_VPN =        "qrc:/qml/settings/VpnSetting.qml"
var SCREEN_SETTING_DCS =        "qrc:/qml/settings/DcsSetting.qml"
var SCREEN_SETTING_ITEM =       "qrc:/qml/settings/ItemSetting.qml"
var SCREEN_SETTING_ITEM_ADD =   "qrc:/qml/settings/ItemAddScreen.qml"
var SCREEN_SETTING_SYSTEMTIME =   "qrc:/qml/settings/SystemTime.qml"
var SCREEN_SETTINGS_AUTOSET  =  "qrc:/qml/settings/AutoSetting.qml"
var SCREEN_SETTINGS_MODBUS_TCP  =  "qrc:/qml/settings/ModbusTCPSetting.qml"
var SCREEN_SETTINGS_MONITORING  =  "qrc:/qml/settings/MonitorSetting.qml"
var SCREEN_SETTINGS_MODBUS_SLAVE  =  "qrc:/qml/settings/ModbusSlaveSetting.qml"
var SCREEN_SETTINGS_MODBUS_ITEM  =  "qrc:/qml/settings/ModbusItemSetting.qml"

var SCREEN_SETTING_ANALOG =     "qrc:/qml/settings/AnalogSetting.qml"
var SCREEN_SETTING_SN =         "qrc:/qml/settings/SerialNumber.qml"

var SCREEN_MONITOR_OVERALL_MULTI =    "qrc:/qml/monitor/MonitorOverall.qml"
var SCREEN_MONITOR_SEARCH =       "qrc:/qml/monitor/MonitorSearch.qml"
var SCREEN_MONITOR_30MIN =       "qrc:/qml/monitor/Monitor30Min.qml"
var SCREEN_MONITOR_5MIN =       "qrc:/qml/monitor/Monitor5Min.qml"
var SCREEN_MONITOR_5SEC =       "qrc:/qml/monitor/Monitor5Sec.qml"
var SCREEN_MONITOR_COMM =       "qrc:/qml/monitor/MonitorComm.qml"
var SCREEN_MONITOR_COMM_HISTORY =       "qrc:/qml/monitor/MonitorCommHistory.qml"
var SCREEN_MONITOR_SLAVE =       "qrc:/qml/monitor/MonitorCommSlave.qml"
var SCREEN_MONITOR_HISTORY =    "qrc:/qml/monitor/MonitorHistory.qml"
var SCREEN_MONITOR_INFO =       "qrc:/qml/monitor/MonitorInfo.qml"
var SCREEN_MONITOR_USB =       "qrc:/qml/monitor/MonitorUsb.qml"
var SCREEN_MONITOR_DATA_BAKCUP =       "qrc:/qml/monitor/MonitorInfo.qml"
var SCREEN_MONITOR_SYSTEM_LOG  =  "qrc:/qml/monitor/MonitorSystemLog.qml"
var SCREEN_MONITOR_SYSTEM_HISTORY_LOG  =  "qrc:/qml/monitor/MonitorSystemHistoryLog.qml"

// hidden menu
var SCREEN_HIDDEN_MENU =        "qrc:/qml/hidden/HiddenMenu.qml"
var SCREEN_HIDDEN_INIT =        "qrc:/qml/hidden/HiddenInitMenu.qml"
var SCREEN_HIDDEN_COMM =        "qrc:/qml/hidden/HiddenCommMenu.qml"
var SCREEN_HIDDEN_CAPTURE =     "qrc:/qml/hidden/HiddenCaptureMenu.qml"
var SCREEN_HIDDEN_UPDATE =      "qrc:/qml/hidden/HiddenUpdateMenu.qml"
var SCREEN_HIDDEN_PROGRAM =      "qrc:/qml/hidden/HiddenProgramMenu.qml"
var SCREEN_HIDDEN_DEBUGGING =      "qrc:/qml/hidden/HiddenDebuggingMenu.qml"
var SCREEN_HIDDEN_DATA_MONITORING =      "qrc:/qml/hidden/HiddenDataMonitoringMenu.qml"
var SCREEN_HIDDEN_ANALOG_SETTING =      "qrc:/qml/hidden/HiddenAnalogSettingMenu.qml"
var SCREEN_HIDDEN_POWER_METER =      "qrc:/qml/hidden/HiddenPowerMeterMenu.qml"
var SCREEN_HIDDEN_EXHIBITION =      "qrc:/qml/hidden/HiddenExhibitionMenu.qml"
var SCREEN_HIDDEN_SLAVE_TYPE =      "qrc:/qml/hidden/HiddenSlaveTypeMenu.qml"
var SCREEN_HIDDEN_MONITORING =      "qrc:/qml/hidden/HiddenMonitoring.qml"

// factory
var SCREEN_FACTORY_SYSTEMTIME = "qrc:/qml/factory/FactorySystemTime.qml"
var SCREEN_FACTORY_ANALOG_SETTING = "qrc:/qml/factory/FactoryAnalogSetting.qml"
var SCREEN_FACTORY_ANALOG_SETTING_SLAVE = "qrc:/qml/factory/FactoryAnalogSettingSlave.qml"
var SCREEN_FACTORY_MAIN_DIAGRAM = "qrc:/qml/factory/FactoryMainDiagram.qml"
var SCREEN_FACTORY_SLAVE_DIAGRAM = "qrc:/qml/factory/FactorySlaveDiagram.qml"
