import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "common/GlobalConsts.js" as GConsts
import "./common"

Page {
    id: stack
    objectName: "mainMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("메뉴")

    property string  prevPage
    property var isPressed: false

    property var settingList

    Component.onCompleted: {
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        if(commonModel.scanUSB())
        {
            settingList = autoSettingModel.getSettingList()
            if(settingList.length !== 0)
                autoSetting.visible = true
        }
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    header: Header{}

    Rectangle{
        x:0
        y:0
        width: 800
        height: 480
        color: "#FFFFFF"
        z:3

        TitleFrame {
            subject: title
            backBtn: true
//            backBtnLink : GConsts.SCREEN_MONITOR_OVERALL_MULTI
        }
        // ----------------------------------------------------------------------------------

        ButtonComponent{
            id: realTimeView
            x:10
            y:99
            width:191
            height:79
            title : qsTr("실시간")
            fontSize: 25
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_MONITOR_OVERALL_MULTI)
        }

        ButtonComponent {
            x: 207
            y: 99
            width: 191
            height: 79
            title: qsTr("명령 수신 내역")
            fontSize: 25
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_MONITOR_HISTORY)
        }

        ButtonComponent {
            x: 404
            y: 99
            width: 191
            height: 79
            title: qsTr("통신 이력")
            fontSize: 25
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_MONITOR_COMM)
        }

        ButtonComponent{
            x:601
            y:99
            width:191
            height:79
            title : qsTr("자료 조회")
            fontSize: 25
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_MONITOR_30MIN)
        }
        // ----------------------------------------------------------------------------------_
        ButtonComponent{
            id: systemSetting
            x:10
            y:193
            width:191
            height:79
            btnNormalColor: "#275F82"
            btnPressedColor: "#A4CDDD"
            title : qsTr("시스템설정")
            fontSize: 25
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_SETTING_SYSTEM)
        }

        ButtonComponent {
            id: stackSetting
            x: 207
            y: 193
            width: 191
            height: 79
            btnNormalColor: "#275F82"
            btnPressedColor: "#A4CDDD"
            fontSize: 25
            title: qsTr("굴뚝 설정")
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_SETTING_STACK)
        }

        ButtonComponent{
            id: itemSetting
            x:601
            y:193
            width:191
            height:79
            btnNormalColor: "#275F82"
            btnPressedColor: "#A4CDDD"
            title : qsTr("항목 설정")
            fontSize: 25
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_SETTING_ITEM)
        }

        ButtonComponent {
            id: timeSetting
            x: 10
            y: 285
            width: 191
            height: 79
            title: qsTr("시간 설정")
            fontSize: 25
            btnNormalColor: "#275F82"
            btnPressedColor: "#A4CDDD"
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_SETTING_SYSTEMTIME)
        }

        ButtonComponent{
            id: vpnSetting
            x:207
            y:285
            width:191
            height:79
            btnNormalColor: "#275F82"
            btnPressedColor: "#A4CDDD"
            title : qsTr("VPN 설정")
            fontSize: 25
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_SETTING_VPN)
        }

        ButtonComponent{
            x:10
            y:370
            width:191
            height:79
            btnNormalColor: "#275F82"
            btnPressedColor: "#A4CDDD"
            title : qsTr("DCS 설정")
            fontSize: 25
            visible: false
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_SETTING_DCS)
        }

        ButtonComponent{
            id: analogSetting
            x:601
            y:285
            width:191
            height:79
            btnNormalColor: "#275F82"
            btnPressedColor: "#A4CDDD"
            title : qsTr("아날로그 설정")
            fontSize: 25
            visible: true
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_SETTING_ANALOG)
        }

        ButtonComponent{
            id: gwInfo
            x:404
            y:285
            width:191
            height:79
            btnNormalColor: "#275F82"
            btnPressedColor: "#A4CDDD"
            title : qsTr("GW 정보")
            fontSize: 25
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_MONITOR_INFO)
        }

        ButtonComponent {
            id: modbusSetting
            x: 404
            y: 193
            width: 191
            height: 79
            btnNormalColor: "#275F82"
            btnPressedColor: "#A4CDDD"
            fontSize: 25
            title: qsTr("MODBUS 설정")
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_SETTINGS_MODBUS_SLAVE)
        }

        ButtonComponent {
            id : terminate
            x: 10
            y: 370
            width: 191
            height: 79
            title: qsTr("시스템 종료")
            fontSize: 20
            onBtnClicked:
            {
                hiddenInitModel.terminate()
            }
        }

        ButtonComponent {
            id : malfunc
            x: 207
            y: 370
            width: 191
            height: 79
            title: qsTr("시스템 로그")
            fontSize: 20
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_MONITOR_SYSTEM_LOG)
        }

        ButtonComponent {
            id : autoSetting
            x: 601
            y: 368
            width: 191
            height: 79
            title: qsTr("자동 설정 적용")
            fontSize: 20
            visible: false
            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_SETTINGS_AUTOSET)
        }

        MouseArea{
            x:567
            y:8
            z:10
            width:176
            height:70
            onPressed: {
                isPressed = true
                hTimer.restart()
            }
            onReleased:{ isPressed = false }

            Timer{
                id: hTimer
                repeat: false
                running: true
                interval: 3000
                onTriggered: {
                    if(isPressed)
                        stack.StackView.view.push(GConsts.SCREEN_HIDDEN_MENU)
                }
            }
        }
    }
}

