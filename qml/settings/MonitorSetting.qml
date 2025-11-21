import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../"
Page {
    id: stack
    objectName: "MonitorSetting"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("MONITOR 설정")

    property string  prevPage

    property var vpnServerIp: ""
    property var vpnServerPort: ""

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)

        networkSettingModel.loadNetData();

        vpnServerIp = networkSettingModel.dcsServerIp
        vpnServerPort = networkSettingModel.dcsServerPort
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    PopupKeyboard{
        id: popupKeyboard
        visible: false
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
            id: contentFrame
            anchors.top: titleFrame.bottom
            anchors.topMargin: 20
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width - 20
            height: 220

            Rectangle {
                id: rectTitle
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.topMargin: 5
                width: parent.width
                height: 35

                Label {
                    id : lblLocalTitle
                    width: 385
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "Local (IoT)"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                    background: Rectangle
                    {
                        color:"#002E4C"
                    }
                }

                Label {
                    id : lblVpnServerTitle
                    width: 385
                    height: parent.height
                    anchors.right: parent.right
                    color: "#FFFFFF"
                    text: "Monitoring Server"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                    background: Rectangle {
                        color: "#002E4C"
                    }
                }
            }

            Rectangle {
                id: rectIp
                anchors.left: parent.left
                anchors.top: rectTitle.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 35

                Label {
                    id: lblLocalIp
                    width: 150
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
                    property string actualText: networkSettingModel.local2Ip

                    id: txtLocalIp
                    width: 225
                    height: parent.height
                    anchors.left: lblLocalIp.right
                    anchors.leftMargin: 10
                    innerTxt: actualText
                    color: "#002E4C"
                    verticalAlignment: Text.AlignVCenter

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 15
                        popupKeyboard.context_id = txtLocalIp
                        popupKeyboard.checkContext = true
                    }

                    onTextChanged: {
                        if (txtLocalIp.contextTxt === popupKeyboard.context_txt) {
                            networkSettingModel.local2Ip = txtLocalIp.contextTxt
                            txtLocalIp.innerTxt = actualText
                        }
                    }
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                }

                Label {
                    id: lblVpnServerIp
                    width: 150
                    height: parent.height
                    anchors.left: txtLocalIp.right
                    anchors.leftMargin: 10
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
                    // property string actualText: vpnServerIp
                    property string actualText: networkSettingModel.dcsServerIp

                    id: txtVpnServerIp
                    width: 225
                    height: parent.height
                    anchors.left: lblVpnServerIp.right
                    anchors.leftMargin: 10
                    innerTxt: actualText
                    verticalAlignment: Text.AlignVCenter
                    color: "#002E4C"

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 15
                        popupKeyboard.context_id = txtVpnServerIp
                        popupKeyboard.checkContext = true
                    }
                    
                    onTextChanged: {
                        if (txtVpnServerIp.contextTxt === popupKeyboard.context_txt) {
                            networkSettingModel.dcsServerIp = txtVpnServerIp.contextTxt
                            txtVpnServerIp.innerTxt = actualText
                        }
                    }
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                }
            }


            Rectangle {
                id: rectPort
                anchors.left: parent.left
                anchors.top: rectIp.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 35

                Label {
                    id: lblLocalPort
                    width: 150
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
                    property string actualText: networkSettingModel.local2Port

                    id: txtLocalPort
                    width: 225
                    height: parent.height
                    anchors.left: lblLocalPort.right
                    anchors.leftMargin: 10
                    color: "#002E4C"
                    innerTxt: actualText
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 8
                        popupKeyboard.context_id = txtLocalPort
                        popupKeyboard.checkContext = true
                    }

                    onTextChanged: {
                        if (txtLocalPort.contextTxt === popupKeyboard.context_txt) {
                            networkSettingModel.local2Port = txtLocalPort.contextTxt
                            txtLocalPort.innerTxt = actualText
                        }
                    }
                    font.pixelSize: 20
                }

                Label {
                    id: lblVpnServerPort
                    width: 150
                    height: parent.height
                    anchors.left: txtLocalPort.right
                    anchors.leftMargin: 10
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
                    // property string actualText: vpnServerPort
                    property string actualText: networkSettingModel.dcsServerPort

                    id: txtVpnServerPort
                    width: 225
                    height: parent.height
                    anchors.left: lblVpnServerPort.right
                    anchors.leftMargin: 10
                    innerTxt: actualText
                    color: "#002E4C"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 5
                        popupKeyboard.context_id = txtVpnServerPort
                        popupKeyboard.checkContext = true
                    }

                    onTextChanged: {
                        if (txtVpnServerPort.contextTxt === popupKeyboard.context_txt) {
                            networkSettingModel.dcsServerPort = txtVpnServerPort.contextTxt
                            txtVpnServerPort.innerTxt = actualText
                        }
                    }
                    font.pixelSize: 20
                }
            }

            Rectangle {
                id: rectNetmask
                anchors.left: parent.left
                anchors.top: rectPort.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 35

                Label {
                    id: lblLocalNetmask
                    width: 150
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
                    property string actualText: networkSettingModel.local2Mask

                    id: txtLocalNetmask
                    width: 225
                    height: parent.height
                    anchors.left: lblLocalNetmask.right
                    anchors.leftMargin: 10
                    innerTxt: actualText
                    color: "#002E4C"
                    verticalAlignment: Text.AlignVCenter

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 15
                        popupKeyboard.context_id = txtLocalNetmask
                        popupKeyboard.checkContext = true
                    }

                    onTextChanged: {
                        if (txtLocalNetmask.contextTxt === popupKeyboard.context_txt) {
                            networkSettingModel.local2Mask = txtLocalNetmask.contextTxt
                            txtLocalNetmask.innerTxt = actualText
                        }
                    }
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Rectangle {
                id: rectGateway
                anchors.left: parent.left
                anchors.top: rectNetmask.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 35

                Label {
                    id: lblLocalGateway
                    width: 150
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
                    property string actualText: networkSettingModel.local2Gateway

                    id: txtLocalGateway
                    width: 225
                    height: parent.height
                    anchors.left: lblLocalGateway.right
                    anchors.leftMargin: 10
                    innerTxt: actualText
                    color: "#002E4C"
                    verticalAlignment: Text.AlignVCenter

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 15
                        popupKeyboard.context_id = txtLocalGateway
                        popupKeyboard.checkContext = true
                    }
                    
                    onTextChanged: {
                        if (txtLocalGateway.contextTxt === popupKeyboard.context_txt) {
                            networkSettingModel.local2Gateway = txtLocalGateway.contextTxt
                            txtLocalGateway.innerTxt = actualText
                        }
                    }
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Rectangle {
                id: rectBtn
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: contentFrame.bottom
                anchors.topMargin: 30
                width: 340
                height: 40

                ButtonComponent {
                    id : btnShow
                    width: 160
                    height: parent.height
                    anchors.left: parent.left
                    title: qsTr("초기화")
                    btnNormalColor: "#EAEAEA"
                    normalTxtColor: "#002E4C"
                    btnPressedColor: "#002E4C"
                    pressedTxtColor: "#FFFFFF"
                    fontSize: 25
                    onBtnClicked:
                    {                        
                        txtLocalIp.innerTxt = ""
                        txtLocalPort.innerTxt = ""
                        txtLocalNetmask.innerTxt = ""
                        txtLocalGateway.innerTxt = ""
                        txtVpnServerIp.innerTxt = ""
                        txtVpnServerPort.innerTxt = ""
                    }
                }

                ButtonComponent {
                    id : btnSave
                    width: 160
                    height: parent.height
                    anchors.right: parent.right
                    title: qsTr("저장 후 재실행")
                    btnNormalColor: "#EAEAEA"
                    normalTxtColor: "#002E4C"
                    btnPressedColor: "#002E4C"
                    pressedTxtColor: "#FFFFFF"
                    fontSize: 25
                    onBtnClicked:
                    {
                        networkSettingModel.saveData()
                    }
                }
            }
        }
    }

    footer: Footer{}
}


