import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "common/GlobalConsts.js" as GConsts
import "./common"
import "./settings/popup"

Page {
    id: stack
    objectName: "menuDetail"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("내역")

    property var isCanceled: false
    property int viewType: 0  // 0: History, 1: Setting, 2: Power

    property var settingList

    Component.onCompleted: {
        if( viewType === 1)
        {
            if (commonModel.scanUSB())
            {
                settingList = autoSettingModel.getSettingList()
                if(settingList.length !== 0)
                {
                    repeaterSetting.itemAt(8).opacity = 100    // 설정파일 저장
                    repeaterSetting.itemAt(8).enabled = true   // 설정파일 저장
                    repeaterSetting.itemAt(9).opacity = 100   // 굴뚝 방식 설정
                    repeaterSetting.itemAt(9).enabled = true   // 굴뚝 방식 설정
                    repeaterSetting.itemAt(11).opacity = 100    // GW 재설정
                    repeaterSetting.itemAt(11).enabled = true  // GW 재설정

//                    repeaterSetting.itemAt(8).visible = true  // 설정파일 저장
//                    repeaterSetting.itemAt(9).visible = true  // 굴뚝 방식 설정
//                    repeaterSetting.itemAt(11).visible = true  // GW 재설정
                }
            }

            if(commonModel.checkUsbDongle())
            {
                repeaterSetting.itemAt(10).opacity = 100
                repeaterSetting.itemAt(10).enabled = true
            }

        }


        switch(viewType)
        {
        case 0:
            objectName = "menuHistory"
            title = qsTr("내역")
            break;
        case 1:
            objectName = "menuSetting"
            title = qsTr("설정")
            break;
        case 2:
            objectName = "menuPower"
            title = qsTr("전원")
            break;
        }

        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
    }

    // USB 새로고침을 안해도 띄우도록 하여 현장 혼란 방지
    Timer{
        id : usbCheckTimer
        interval: 2000
        repeat: true
        running: {viewType === 1 ? true : false}
        onTriggered:
        {
            if( commonModel.scanUSB() )
            {
                settingList = autoSettingModel.getSettingList()
                if(settingList.length !== 0)
                {
                    repeaterSetting.itemAt(8).opacity = 100    // 설정파일 저장
                    repeaterSetting.itemAt(8).enabled = true   // 설정파일 저장
                    repeaterSetting.itemAt(9).opacity = 100   // 굴뚝 방식 설정
                    repeaterSetting.itemAt(9).enabled = true   // 굴뚝 방식 설정
                    repeaterSetting.itemAt(11).opacity = 100    // GW 재설정
                    repeaterSetting.itemAt(11).enabled = true  // GW 재설정
                }
            }
            else
            {
                repeaterSetting.itemAt(8).opacity = 0       // 설정파일 저장
                repeaterSetting.itemAt(8).enabled = false   // 설정파일 저장
                repeaterSetting.itemAt(9).opacity = 0       // 굴뚝 방식 설정
                repeaterSetting.itemAt(9).enabled = false   // 굴뚝 방식 설정
                repeaterSetting.itemAt(11).opacity = 0      // GW 재설정
                repeaterSetting.itemAt(11).enabled = false  // GW 재설정
            }

            if(commonModel.checkUsbDongle())
            {
                repeaterSetting.itemAt(10).opacity = 100
                repeaterSetting.itemAt(10).enabled = true
            }
            else
            {
                repeaterSetting.itemAt(10).opacity = 0
                repeaterSetting.itemAt(10).enabled = false
            }
        }
    }

    HistoryDetailPopup{
        id:historyDetailPopup
    }

    ConfirmPopup {
        id: confirmPopup

        onSigIsOk: {
            switch (confirmPopup.identifier)
            {
            case 0: // 시스템 종료
                historyDetailPopup.context = qsTr("종료중...")
                historyDetailPopup.touchEnabled = false
                historyDetailPopup.open()

                hiddenInitModel.terminate()
                break;
            case 1: // 설정파일 저장
                autoSettingModel.exportSettingData()
                break;
            }
        }
    }

    header: Header{}

    BodyFrame {
        id: historyFrame
        visible: stack.viewType===0 ? true : false 

        TitleFrame {
            id: titleFrameHistory
            subject: title
            backBtn: false
        }

        Grid {
            id : contentHistory
            rows: 3
            columns: 4
            spacing: 15
            rowSpacing : 15
            width: parent.width - 20
            height: parent.height
            anchors.top: titleFrameHistory.bottom
            anchors.topMargin: 5
            anchors.horizontalCenter: parent.horizontalCenter

            Repeater
            {
                model: [
                    "../../img/history_realtime.png",
                    "../../img/history_cmd.png",
                    "../../img/history_comm.png",
                    "../../img/history_data.png",
                    "../../img/power_systemlog.png"
                ]

                Image {
                    source: modelData
                    property string curSource: modelData

                    MouseArea{
                        width: parent.width
                        height: parent.height

                        onPressed: {
                            stack.isCanceled = false

                            switch (index)
                            {
                            case 0:
                                parent.source = "../../img/history_realtime_clicked.png"
                                break;
                            case 1:
                                parent.source = "../../img/history_cmd_clicked.png"
                                break;
                            case 2:
                                parent.source = "../../img/history_comm_clicked.png"
                                break;
                            case 3:
                                parent.source = "../../img/history_data_clicked.png"
                                break;
                            case 4:
                                parent.source = "../../img/power_systemlog_clicked.png"
                                break;
                            }
                        }
                        onReleased: {
                            if(!stack.isCanceled)
                            {

                                switch (index)
                                {
                                case 0:
                                    parent.source = "../../img/history_realtime.png"
                                    stack.StackView.view.replace(null, GConsts.SCREEN_MONITOR_OVERALL_MULTI)
                                    break;
                                case 1:
                                    parent.source = "../../img/history_cmd.png"
                                    stack.StackView.view.push(GConsts.SCREEN_MONITOR_HISTORY)
                                    break;
                                case 2:
                                    parent.source = "../../img/history_comm.png"
                                    stack.StackView.view.push(GConsts.SCREEN_MONITOR_COMM)
                                    break;
                                case 3:
                                    parent.source = "../../img/history_data.png"
                                    stack.StackView.view.push(GConsts.SCREEN_MONITOR_30MIN)
                                    break;
                                case 4:
                                    parent.source = "../../img/power_systemlog.png"
                                    stack.StackView.view.push(GConsts.SCREEN_MONITOR_SYSTEM_LOG)
                                    break;
                                }
                            } else
                            {
                                parent.source = curSource
                            }
                        }
                        onExited: {
                            stack.isCanceled = true
                        }
                    }
                }
            }
        }
    }

    BodyFrame{
        id: settingFrame
        visible: stack.viewType===1 ? true : false

        TitleFrame {
            id: titleFrameSetting
            subject: title
            backBtn: false
        }

        Grid {
            id : contentSetting
            rows: 3
            columns: 4
            spacing: 15
            rowSpacing : 15
            width: parent.width - 20
            height: parent.height
            anchors.top: titleFrameSetting.bottom
            anchors.topMargin: 5
            anchors.horizontalCenter: parent.horizontalCenter

            Repeater
            {
                id: repeaterSetting
                model: [
                    "../../img/setting_system.png",
                    "../../img/setting_stack.png",
                    "../../img/setting_modbus.png",
                    "../../img/setting_item.png",
                    "../../img/setting_analog.png",
                    "../../img/setting_vpn.png",
                    "../../img/setting_time.png",
                    "../../img/setting_gwinfo.png",
                    "../../img/setting_saveconfig.png",
                    "../../img/setting_stacktype.png",
                    "../../img/setting_monitoring.png",
                    "../../img/setting_auto.png"
                ]

                Image {
                    source: modelData
                    property string curSource: modelData
                    visible: true
                    width: {
                            implicitWidth
                    }
                    height: {
                            implicitHeight
                    }
                    opacity: {
                        if(index === 8 || index === 9 || index === 10 || index === 11)
                            0
                        else
                            100
                    }

                    MouseArea{
                        width: parent.width
                        height: parent.height
                        
                        onPressed: {
                            stack.isCanceled = false

                            switch (index)
                            {
                            case 0:
                                parent.source = "../../img/setting_system_clicked.png"
                                break;
                            case 1:
                                parent.source = "../../img/setting_stack_clicked.png"
                                break;
                            case 2:
                                parent.source = "../../img/setting_modbus_clicked.png"
                                break;
                            case 3:
                                parent.source = "../../img/setting_item_clicked.png"
                                break;
                            case 4:
                                parent.source = "../../img/setting_analog_clicked.png"
                                break;
                            case 5:
                                parent.source = "../../img/setting_vpn_clicked.png"
                                break;
                            case 6:
                                parent.source = "../../img/setting_time_clicked.png"
                                break;
                            case 7:
                                parent.source = "../../img/setting_gwinfo_clicked.png"
                                break;
                            case 8:
                                parent.source = "../../img/setting_saveconfig_clicked.png"
                                break;
                            case 9:
                                parent.source = "../../img/setting_stacktype_clicked.png"
                                break;
                            case 10:
                                parent.source = "../../img/setting_monitoring_clicked.png"
                                break;
                            case 11:
                                parent.source = "../../img/setting_auto_clicked.png"
                                break;
                            }
                        }
                        onReleased: {
                            if(!stack.isCanceled)
                            {
                                switch (index)
                                {
                                case 0:
                                    parent.source = "../../img/setting_system.png"
                                    stack.StackView.view.push(GConsts.SCREEN_SETTING_SYSTEM)
                                    break;
                                case 1:
                                    parent.source = "../../img/setting_stack.png"
                                    stack.StackView.view.push(GConsts.SCREEN_SETTING_STACK)
                                    break;
                                case 2:
                                    parent.source = "../../img/setting_modbus.png"
                                    stack.StackView.view.push(GConsts.SCREEN_SETTINGS_MODBUS_SLAVE)
                                    break;
                                case 3:
                                    parent.source = "../../img/setting_item.png"
                                    stack.StackView.view.push(GConsts.SCREEN_SETTING_ITEM)
                                    break;
                                case 4:
                                    parent.source = "../../img/setting_analog.png"
                                    stack.StackView.view.push(GConsts.SCREEN_SETTING_ANALOG)
                                    break;
                                case 5:
                                    parent.source = "../../img/setting_vpn.png"
                                    stack.StackView.view.push(GConsts.SCREEN_SETTING_VPN)
                                    break;
                                case 6:
                                    parent.source = "../../img/setting_time.png"
                                    stack.StackView.view.push(GConsts.SCREEN_SETTING_SYSTEMTIME)
                                    break;
                                case 7:
                                    parent.source = "../../img/setting_gwinfo.png"
                                    stack.StackView.view.push(GConsts.SCREEN_MONITOR_INFO)
                                    break;
                                case 8:
                                    parent.source = "../../img/setting_saveconfig.png"
                                    confirmPopup.identifier = 1
                                    confirmPopup.what = qsTr("설정 파일을")
                                    confirmPopup.how = qsTr("저장")
                                    confirmPopup.open()
                                    break;
                                case 9:
                                    parent.source = "../../img/setting_stacktype.png"
                                    stack.StackView.view.push(GConsts.SCREEN_HIDDEN_PROGRAM)
                                    break;
                                case 10:
                                    parent.source = "../../img/setting_monitoring.png"
                                    stack.StackView.view.push(GConsts.SCREEN_HIDDEN_MONITORING)
                                    break;
                                case 11:
                                    parent.source = "../../img/setting_auto.png"
                                    stack.StackView.view.push(GConsts.SCREEN_SETTINGS_AUTOSET)
                                    break;
                                }
                            } else
                            {
                                parent.source = curSource
                            }
                        }
                        onExited: {
                            stack.isCanceled = true
                        }
                    }
                }
            }
        }
    }

    BodyFrame{
        id: powerFrame
        visible: stack.viewType===2 ? true : false

        TitleFrame {
            id: titleFramePower
            subject: title
            backBtn: false
        }

        Grid {
            id : contentPower
            rows: 1
            columns: 2
            spacing: 15
            rowSpacing : 15
            width: implicitWidth
            height: implicitHeight
            anchors.centerIn: parent

            Repeater
            {
                model: [
                    "../../img/power_power.png"
                ]

                Image {
                    source: modelData
                    property string curSource: modelData

                    MouseArea{
                        width: parent.width
                        height: parent.height
                        
                        onPressed: {
                            stack.isCanceled = false

                            switch (index)
                            {
                            case 0:
                                parent.source = "../../img/power_power_clicked.png"
                                break;
                            }
                        }
                        onReleased: {
                            if(!stack.isCanceled)
                            {
                                switch (index)
                                {
                                case 0:
                                    parent.source = curSource
                                    confirmPopup.identifier = 0
                                    confirmPopup.what = qsTr("시스템을")
                                    confirmPopup.how = qsTr("종료")
                                    confirmPopup.open()
                                }
                            }
                            else
                            {
                                parent.source = curSource
                            }
                        }
                        onExited: {
                            stack.isCanceled = true
                        }
                    }
                }
            }
        }
    }
    
    footer: Footer{
        curSource: {
            switch(viewType)
            {
            case 0:
                "qrc:/img/menu_history.png"
                break;
            case 1:
                "qrc:/img/menu_setting.png"
                break;
            case 2:
                "qrc:/img/menu_power.png"
                break;
            }
        }
    }
}
