import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../settings/popup"

Page {
    id: stack
    objectName: "HiddenMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("관리자 메뉴")

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    ConfirmPopup {
        id: confirmPopup

        onSigIsOk: {
            switch (confirmPopup.identifier)
            {
            case 0: // Slave Type MODBUS 115200
                hiddenInitModel.setSlaveBoardType(0);
                break;
            case 1: // Slave Type MODBUS 9600
                hiddenInitModel.setSlaveBoardType(1);
                break;
            case 2: // Slave Type Signal 9600
                hiddenInitModel.setSlaveBoardType(2);
                break;
            case 3: // 설정 전체 초기화(IOT DB 초기화)
                hiddenInitModel.initData("ALL");
                break;
            case 4: // 설정 관련 DB 테이블 초기화
                hiddenInitModel.initData("SETTING");
                break;
            case 5: // 아이템 관련 DB 테이블 초기화
                hiddenInitModel.initData("DATA");
                break;
            case 6: // 로그 저장(기능 구현 안됨)
                hiddenInitModel.initData("SAVE");
                break;
            case 7: // 로그 삭제(기능 구현 안됨)
                hiddenInitModel.initData("DELETE");
                break;
            case 8: // 아이템 관련 DB 테이블 초기화(5번과 같음)
                hiddenInitModel.initData("DATA");
                break;
            case 9: // 아날로그 Offset 설정
                hiddenInitModel.setAnalogInputOffset();
                stack.StackView.view.replace(stackView.get(0), GConsts.SCREEN_MENU_DETAIL, {viewType: 1}, StackView.PopTransition)
                break;
            case 10: // 아날로그 Offset 초기화
                hiddenInitModel.initAnalogInputOffset();
                break;
            case 11: // Power Meter 사용
                hiddenInitModel.changePowermeterStatus(true);
                break;
            case 12: // Power Meter 미사용
                hiddenInitModel.changePowermeterStatus(false);
                break;
            case 13: // Factory 업데이트
                hiddenInitModel.factoryUpdateStatus()
                break;
            }
        }
    }

    
    header: Header{}

    BodyFrame {
        z:3

        TitleFrame {
            id: titleFrame
            subject: title
        }

        Rectangle {
            id: listViewScrollBar
            width: 1
            height: 280
            anchors.top: titleFrame.bottom
            anchors.topMargin: 25
            anchors.right: parent.right
            anchors.rightMargin: 52
            color: "#525252"
        }

        Flickable {
            id: listView
            width: parent.width - 60
            height: 300
            contentHeight: 650
            anchors.top: titleFrame.bottom
            anchors.topMargin: 20
            anchors.horizontalCenter: parent.horizontalCenter
            clip: true
            interactive: true

            Column {
                id: colLayout
                width: parent.width
                spacing: 10

                Rectangle {
                    id: rectRow1
                    width: parent.width - 50
                    height: 50
     
                    Rectangle {
                        id: rectSlaveType
                        width: 265
                        height: parent.height
                        anchors.left : parent.left
                        anchors.top: parent.top

                        Label {
                            id: lblSlaveType
                            width: parent.width
                            height: parent.height
                            anchors.left: parent.left
                            color: "#FFFFFF"
                            text: "Slave Type 설정"
                            background: Rectangle {
                                color: "#002E4C"
                            }
                            font.pixelSize: 20
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    ButtonComponent{
                        id: btnModbus115200
                        width: 130
                        height: parent.height
                        anchors.left: rectSlaveType.right
                        anchors.leftMargin: 15
                        title : qsTr("MODBUS\n115200")
                        btnNormalColor: (hiddenInitModel.getSlaveBoardType()===0)?"#002E4C":"#EAEAEA"
                        normalTxtColor: (hiddenInitModel.getSlaveBoardType()===0)? "#FFFFFF" : "#002E4C"
                        btnPressedColor: (hiddenInitModel.getSlaveBoardType()===0)? "#A4CDDD" : "#002E4C"
                        pressedTxtColor: (hiddenInitModel.getSlaveBoardType()===0)? "#002E4C" : "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 0
                            confirmPopup.what = qsTr("BaudRate를 115200으로")
                            confirmPopup.how = qsTr("변경")
                            confirmPopup.open()
                        }
                    }

                    ButtonComponent{
                        id: btnModbus9600
                        width: 130
                        height: parent.height
                        anchors.left: btnModbus115200.right
                        anchors.leftMargin: 10
                        title : qsTr("MODBUS\n9600")
                        btnNormalColor: (hiddenInitModel.getSlaveBoardType()===1)?"#002E4C":"#EAEAEA"
                        normalTxtColor: (hiddenInitModel.getSlaveBoardType()===1)? "#FFFFFF" : "#002E4C"
                        btnPressedColor: (hiddenInitModel.getSlaveBoardType()===1)? "#A4CDDD" : "#002E4C"
                        pressedTxtColor: (hiddenInitModel.getSlaveBoardType()===1)? "#002E4C" : "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 1
                            confirmPopup.what = qsTr("BaudRate를 9600으로")
                            confirmPopup.how = qsTr("변경")
                            confirmPopup.open()
                        }
                    }

                    ButtonComponent {
                        id: btnSignal9600
                        width: 130
                        height: parent.height
                        anchors.left: btnModbus9600.right
                        anchors.leftMargin: 10
                        fontSize: 20
                        title: qsTr("SIGNAL\n9600")
                        btnNormalColor: (hiddenInitModel.getSlaveBoardType()===2)?"#002E4C":"#EAEAEA"
                        normalTxtColor: (hiddenInitModel.getSlaveBoardType()===2)? "#FFFFFF" : "#002E4C"
                        btnPressedColor: (hiddenInitModel.getSlaveBoardType()===2)? "#A4CDDD" : "#002E4C"
                        pressedTxtColor: (hiddenInitModel.getSlaveBoardType()===2)? "#002E4C" : "#FFFFFF"
                        onBtnClicked: {
                            confirmPopup.identifier = 2
                            confirmPopup.what = qsTr("Signal 9600으로")
                            confirmPopup.how = qsTr("변경")
                            confirmPopup.open()
                        }
                    }
                }

                Rectangle {
                    id: rectRow2
                    width: parent.width - 50
                    height: 50

                    Rectangle {
                        id: rectInitSetting
                        width: 265
                        height: parent.height
                        anchors.left : parent.left
                        anchors.top: parent.top
                        Label {
                            id: lblInitSetting
                            width: parent.width
                            height: parent.height
                            anchors.left: parent.left
                            color: "#FFFFFF"
                            text: "초기화 설정"
                            background: Rectangle {
                                color: "#002E4C"
                            }
                            font.pixelSize: 20
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    ButtonComponent{
                        id: btnInitAll
                        width: 130
                        height: parent.height
                        anchors.left: rectInitSetting.right
                        anchors.leftMargin: 15
                        title : qsTr("전체\n초기화")
                        btnNormalColor: "#EAEAEA"
                        normalTxtColor: "#002E4C"
                        btnPressedColor: "#002E4C"
                        pressedTxtColor: "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 3
                            confirmPopup.what = qsTr("IOT DB를 전체")
                            confirmPopup.how = qsTr("초기화")
                            confirmPopup.open()
                        }
                    }

                    ButtonComponent{
                        id: btnInitSetting
                        width: 130
                        height: parent.height
                        anchors.left: btnInitAll.right
                        anchors.leftMargin: 10
                        title : qsTr("설정\n초기화")
                        btnNormalColor: "#EAEAEA"
                        normalTxtColor: "#002E4C"
                        btnPressedColor: "#002E4C"
                        pressedTxtColor: "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 4
                            confirmPopup.what = qsTr("설정 DB 테이블을")
                            confirmPopup.how = qsTr("초기화")
                            confirmPopup.open()
                        }
                    }

                    ButtonComponent{
                        id: btnInitData
                        width: 130
                        height: parent.height
                        anchors.left: btnInitSetting.right
                        anchors.leftMargin: 10
                        title : qsTr("저장 데이터\n초기화")
                        btnNormalColor: "#EAEAEA"
                        normalTxtColor: "#002E4C"
                        btnPressedColor: "#002E4C"
                        pressedTxtColor: "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 5
                            confirmPopup.what = qsTr("저장자료 DB 테이블을")
                            confirmPopup.how = qsTr("초기화")
                            confirmPopup.open()
                        }
                    }
                }

                Rectangle {
                    id: rectRow3
                    width: parent.width - 50
                    height: 50

                    Rectangle {
                        id: rectSaveLog
                        width: 265
                        height: parent.height
                        anchors.left : parent.left
                        anchors.top: parent.top
                        Label {
                            id: lblSaveLog
                            width: parent.width
                            height: parent.height
                            anchors.left: parent.left
                            color: "#FFFFFF"
                            text: "로그 저장"
                            background: Rectangle {
                                color: "#002E4C"
                            }
                            font.pixelSize: 20
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    ButtonComponent{
                        id: btnLogSave
                        width: 130
                        height: parent.height
                        anchors.left: rectSaveLog.right
                        anchors.leftMargin: 15
                        title : qsTr("저장")
                        btnNormalColor: "#EAEAEA"
                        normalTxtColor: "#002E4C"
                        btnPressedColor: "#002E4C"
                        pressedTxtColor: "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 6
                            confirmPopup.what = qsTr("로그를")
                            confirmPopup.how = qsTr("저장")
                            confirmPopup.open()
                        }
                    }

                    ButtonComponent{
                        id: btnLogDelete
                        width: 130
                        height: parent.height
                        anchors.left: btnLogSave.right
                        anchors.leftMargin: 10
                        title : qsTr("삭제")
                        btnNormalColor: "#EAEAEA"
                        normalTxtColor: "#002E4C"
                        btnPressedColor: "#002E4C"
                        pressedTxtColor: "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 7
                            confirmPopup.what = qsTr("로그를")
                            confirmPopup.how = qsTr("삭제")
                            confirmPopup.open()
                        }
                    }

                    ButtonComponent{
                        id: btnLogInit
                        width: 130
                        height: parent.height
                        anchors.left: btnLogDelete.right
                        anchors.leftMargin: 10
                        title : qsTr("저장 데이터\n초기화")
                        btnNormalColor: "#EAEAEA"
                        normalTxtColor: "#002E4C"
                        btnPressedColor: "#002E4C"
                        pressedTxtColor: "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 8
                            confirmPopup.what = qsTr("저장자료 DB 테이블을")
                            confirmPopup.how = qsTr("초기화")
                            confirmPopup.open()
                        }
                    }
                }

                Rectangle {
                    id: rectRow4
                    width: parent.width - 50
                    height: 50

                    Rectangle {
                        id: rectAnalogSetting
                        width: 265
                        height: parent.height
                        anchors.left : parent.left
                        anchors.top: parent.top
                        Label {
                            id: lblAnalogSetting
                            width: parent.width
                            height: parent.height
                            anchors.left: parent.left
                            color: "#FFFFFF"
                            text: "아날로그 설정"
                            background: Rectangle {
                                color: "#002E4C"
                            }
                            font.pixelSize: 20
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    ButtonComponent{
                        id: btnOffset
                        width: 200
                        height: parent.height
                        anchors.left: rectAnalogSetting.right
                        anchors.leftMargin: 15
                        title : qsTr("Offset 설정")
                        btnNormalColor: "#EAEAEA"
                        normalTxtColor: "#002E4C"
                        btnPressedColor: "#002E4C"
                        pressedTxtColor: "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 9
                            confirmPopup.what = qsTr("Offset 설정을")
                            confirmPopup.how = qsTr("진행")
                            confirmPopup.open()
                        }
                    }

                    ButtonComponent{
                        id: btnOffsetInit
                        width: 200
                        height: parent.height
                        anchors.left: btnOffset.right
                        anchors.leftMargin: 10
                        title : qsTr("Offset 초기화")
                        btnNormalColor: "#EAEAEA"
                        normalTxtColor: "#002E4C"
                        btnPressedColor: "#002E4C"
                        pressedTxtColor: "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 10
                            confirmPopup.what = qsTr("Offset 초기화를")
                            confirmPopup.how = qsTr("진행")
                            confirmPopup.open()
                        }
                    }
                }

                Rectangle {
                    id: rectRow5
                    width: parent.width - 50
                    height: 50

                    Rectangle {
                        id: rectPowerMeterSetting
                        width: 265
                        height: parent.height
                        anchors.left : parent.left
                        anchors.top: parent.top
                        Label {
                            id: lblPowerMeterSetting
                            width: parent.width
                            height: parent.height
                            anchors.left: parent.left
                            color: "#FFFFFF"
                            text: "Power Meter 설정"
                            background: Rectangle {
                                color: "#002E4C"
                            }
                            font.pixelSize: 20
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    ButtonComponent{
                        id: btnPowerMeterEnable
                        width: 200
                        height: parent.height
                        anchors.left: rectPowerMeterSetting.right
                        anchors.leftMargin: 15
                        title : qsTr("사용")
                        // enabled: !hiddenInitModel.powermeterStatus()
                        btnNormalColor: (hiddenInitModel.powermeterStatus())? "#002E4C" : "#EAEAEA"
                        normalTxtColor: (hiddenInitModel.powermeterStatus())? "#FFFFFF" : "#002E4C"
                        btnPressedColor: (hiddenInitModel.powermeterStatus())? "#A4CDDD" : "#002E4C"
                        pressedTxtColor: (hiddenInitModel.powermeterStatus())? "#002E4C" : "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 11
                            confirmPopup.what = qsTr("Power Meter를")
                            confirmPopup.how = qsTr("활성화")
                            confirmPopup.open()
                        }
                    }

                    ButtonComponent{
                        id: btnPowerMeterDisable
                        width: 200
                        height: parent.height
                        anchors.left: btnPowerMeterEnable.right
                        anchors.leftMargin: 10
                        title : qsTr("미사용")
                        // enabled: hiddenInitModel.powermeterStatus()
                        btnNormalColor: (!hiddenInitModel.powermeterStatus())? "#002E4C" : "#EAEAEA"
                        normalTxtColor: (!hiddenInitModel.powermeterStatus())? "#FFFFFF" : "#002E4C"
                        btnPressedColor: (!hiddenInitModel.powermeterStatus())? "#A4CDDD" : "#002E4C"
                        pressedTxtColor: (!hiddenInitModel.powermeterStatus())? "#002E4C" : "#FFFFFF"
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 12
                            confirmPopup.what = qsTr("Power Meter를")
                            confirmPopup.how = qsTr("비활성화")
                            confirmPopup.open()
                        }
                    }
                }

                Rectangle {
                    id: rectRow6
                    width: parent.width - 50
                    height: 50

                    ButtonComponent{
                        id: btnVersionUpdate
                        width: parent.width
                        height: parent.height
                        anchors.left: parent.left
                        title : qsTr("업데이트")
                        fontSize: 20
                        onBtnClicked: {
                            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_HIDDEN_UPDATE)
                        }
                    }
                }

                Rectangle {
                    id: rectRow7
                    width: parent.width - 50
                    height: 50

                    ButtonComponent{
                        id: btnMonitoringData
                        width: parent.width
                        height: parent.height
                        anchors.left: parent.left
                        title : qsTr("입력 데이터 확인")
                        fontSize: 20
                        onBtnClicked: {
                            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_HIDDEN_DATA_MONITORING)
                        }
                    }
                }

                Rectangle {
                    id: rectRow8
                    width: parent.width - 50
                    height: 50

                    ButtonComponent{
                        id: btnCaptureScreen
                        width: parent.width
                        height: parent.height
                        anchors.left: parent.left
                        title : qsTr("화면 캡쳐")
                        fontSize: 20
                        onBtnClicked: {
                            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_HIDDEN_CAPTURE)
                        }
                    }
                }

                Rectangle {
                    id: rectRow9
                    width: parent.width - 50
                    height: 50

                    ButtonComponent{
                        id: btnExhibition
                        width: parent.width
                        height: parent.height
                        anchors.left: parent.left
                        title : qsTr("전시회 모드")
                        fontSize: 20
                        onBtnClicked: {
                            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_HIDDEN_EXHIBITION)
                        }
                    }
                }

                Rectangle {
                    id: rectRow10
                    width: parent.width - 50
                    height: 50

                    ButtonComponent{
                        id: btnDebugging
                        // width:564
                        width: parent.width
                        // height:50
                        height: parent.height
                        anchors.left: parent.left
                        title : qsTr("Debugging")
                        visible: false  // <------------
                        fontSize: 20
                        onBtnClicked: {
                            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_HIDDEN_DEBUGGING)
                        }
                    }
                }

                Rectangle {
                    id: rectRow11
                    width: parent.width - 50
                    height: 50

                    ButtonComponent{
                        id: btnFactoryUpdate
                        width: parent.width
                        height: parent.height
                        anchors.left: parent.left
                        title : qsTr("Factory Update")
                        visible: hiddenInitModel.loadFactoryVersion()
                        fontSize: 20
                        onBtnClicked: {
                            confirmPopup.identifier = 13
                            confirmPopup.what = qsTr("Factory 업데이트를")
                            confirmPopup.how = qsTr("진행")
                            confirmPopup.open()
                        }
                    }
                }
            }

            ScrollBar.vertical: ScrollBar {
                anchors.right: parent.right
                anchors.rightMargin: 7
                width: 30
                z: 2

                background: Rectangle {
                    color: "transparent"
                }

                contentItem: Item
                {
                    Rectangle {
                        id: scrollHandle
                        anchors.horizontalCenter: parent.horizontalCenter
                        y: listView.contentY / (listView.contentHeight - listView.height) * (parent.height - (height - 28))
                        x: -16
                        width: 30
                        height: 42
                        color: "transparent"

                        Image {
                            source: "qrc:/img/indicator_current.png"
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                    }
                }
            }
        }
    }

    footer: Footer{}
}
