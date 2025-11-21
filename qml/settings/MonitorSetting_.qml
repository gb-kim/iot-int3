import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../"
import "./popup"

Page {
    id: stack
    objectName: "MonitorSetting"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("MONITOR 설정")

    property string  prevPage
    property int btnType: 0

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)

        networkSettingModel.loadNetData()
        txtLocal2Ip.innerTxt = networkSettingModel.local2Ip
        txtLocal2Port.innerTxt = networkSettingModel.local2Port
        txtLocal2Mask.innerTxt = networkSettingModel.local2Mask
        txtLocal2Gateway.innerTxt = networkSettingModel.local2Gateway
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    PopupKeyboard{
        id: popupKeyboard
        visible: false
    }

    ConfirmPopup {
        id: confirmPopup
    }

    CheckPassword{
        id : checkPassword
        visible: false
        z:10
        onSigPasswordOk: {
            historyDetailPopup.context = qsTr("적용중...")
            historyDetailPopup.touchEnabled = false
            historyDetailPopup.open()

            switch(btnType)
            {
            case 0:
                networkSettingModel.saveData()
                break;
            case 1:
                networkSettingModel.initModbusData();
                break;
            }
        }
    }

    HistoryDetailPopup{
        id:historyDetailPopup
    }

    header: Header{}

    BodyFrame {
        z:3

        TitleFrame {
            id: titleFrame
            subject: title

            TitleButton{
                id: btnSlave
                width: 65
                anchors.left: parent.left
                anchors.leftMargin: 60
                lblText: "SLAVE"

                onClicked: {
                    stack.StackView.view.push(GConsts.SCREEN_SETTINGS_MODBUS_SLAVE)
                    isSelected = false
                }
            }

            TitleButton{
                id: btnMonitoring
                width: 135
                anchors.left: btnSlave.right
                anchors.leftMargin: 10
                lblText: "MONITORING"
                isSelected : true
            }
        }

        Rectangle {
            id: rectTitle
            anchors.top: titleFrame.bottom
            anchors.topMargin: 20
            anchors.horizontalCenter: parent.horizontalCenter
            width: 450
            height: 35

            Label {
                width: parent.width
                height: parent.height
                color: "#FFFFFF"
                text: "MONITOR Server"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 20
                background: Rectangle
                {
                    color: "#002E4C"
                }
            }
        }

        Rectangle {
            id: rectLocal2Ip
            anchors.top: rectTitle.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            width: 450
            height: 35

            Label {
                width: 225
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "IP"
                font.pixelSize: 20
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#002E4C"
                }
            }

            TextFieldComponent {
                id: txtLocal2Ip
                width: 225
                height: parent.height
                anchors.right: parent.right
                innerTxt: networkSettingModel.local2Ip
                color: "#002E4C"
                verticalAlignment: Text.AlignVCenter

                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 15
                    popupKeyboard.context_id = txtLocal2Ip
                    popupKeyboard.checkContext = true
                }

                onTextChanged: {
                    if (txtLocal2Ip.contextTxt === popupKeyboard.context_txt) {
                        networkSettingModel.local2Ip = txtLocal2Ip.contextTxt
                        txtLocal2Ip.innerTxt = txtLocal2Ip.contextTxt
                    }
                }
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
            }
        }
        
        Rectangle {
            id: rectLocal2Port
            anchors.top: rectLocal2Ip.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            width: 450
            height: 35

            Label {
                width: 225
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "Port"
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#002E4C"
                }
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 20
            }

            TextFieldComponent {
                id: txtLocal2Port
                width: 225
                height: parent.height
                anchors.right: parent.right
                color: "#002E4C"
                innerTxt: networkSettingModel.local2Port
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter

                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 8
                    popupKeyboard.context_id = txtLocal2Port
                    popupKeyboard.checkContext = true
                }

                onTextChanged: {
                    if (txtLocal2Port.contextTxt === popupKeyboard.context_txt) {
                        networkSettingModel.local2Port = txtLocal2Port.contextTxt
                        txtLocal2Port.innerTxt = txtLocal2Port.contextTxt
                    }
                }
                font.pixelSize: 20
            }
        }

        Rectangle {
            id: rectLocal2Mask
            anchors.top: rectLocal2Port.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            width: 450
            height: 35

            Label {
                width: 225
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "Netmask"
                font.pixelSize: 20
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#002E4C"
                }
            }

            TextFieldComponent {
                id: txtLocal2Mask
                width: 225
                height: parent.height
                anchors.right: parent.right
                innerTxt: networkSettingModel.local2Mask
                color: "#002E4C"
                verticalAlignment: Text.AlignVCenter

                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 15
                    popupKeyboard.context_id = txtLocal2Mask
                    popupKeyboard.checkContext = true
                }

                onTextChanged: {
                    if (txtLocal2Mask.contextTxt === popupKeyboard.context_txt) {
                        networkSettingModel.local2Mask = txtLocal2Mask.contextTxt
                        txtLocal2Mask.innerTxt = txtLocal2Mask.contextTxt
                    }
                }
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle {
            id: rectLocal2Gateway
            anchors.top: rectLocal2Mask.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            width: 450
            height: 35

            Label {
                width: 225
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "Gateway"
                font.pixelSize: 20
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#002E4C"
                }
            }

            TextFieldComponent {
                id: txtLocal2Gateway
                width: 225
                height: parent.height
                anchors.right: parent.right
                innerTxt: networkSettingModel.local2Gateway
                color: "#002E4C"
                verticalAlignment: Text.AlignVCenter

                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 15
                    popupKeyboard.context_id = txtLocal2Gateway
                    popupKeyboard.checkContext = true
                }
                
                onTextChanged: {
                    if (txtLocal2Gateway.contextTxt === popupKeyboard.context_txt) {
                        networkSettingModel.local2Gateway = txtLocal2Gateway.contextTxt
                        txtLocal2Gateway.innerTxt = txtLocal2Gateway.contextTxt
                    }
                }
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle {
            id: rectBtn
            anchors.top: rectLocal2Gateway.bottom
            anchors.topMargin: 30
            anchors.horizontalCenter: parent.horizontalCenter
            width: 375
            height: 40

            ButtonComponent {
                id: btnInit
                width: 180
                height: parent.height
                anchors.left: parent.left
                fontSize: 25
                title: qsTr("초기화")
                btnNormalColor: "#EAEAEA"
                normalTxtColor: "#002E4C"
                btnPressedColor: "#002E4C"
                pressedTxtColor: "#FFFFFF"
                onBtnClicked:
                {
//                    checkPassword.visible = true
                    networkSettingModel.initModbusServerIp()
                }
            }

            ButtonComponent {
                id : btnSave
                width: 180
                height: parent.height
                anchors.left: btnInit.right
                anchors.leftMargin: 15
                title: qsTr("저장 후 재실행")
                fontSize: 25
                btnNormalColor: "#EAEAEA"
                normalTxtColor: "#002E4C"
                btnPressedColor: "#002E4C"
                pressedTxtColor: "#FFFFFF"
                onBtnClicked:
                {
//                    checkPassword.visible = true
                    networkSettingModel.saveData()
                }
            }
        }
    }

    footer: Footer{}
}
