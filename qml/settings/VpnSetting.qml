import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../"
Page {
    id: stack
    objectName: "vpnSetting"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("VPN 설정")

    property string  prevPage

    property var passwordPopupType: 0

    property var vpnServerIp: ""
    property var vpnServerPort: ""

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)

        networkSettingModel.loadNetData();

        vpnServerIp = networkSettingModel.vpnServerIp
        vpnServerPort = networkSettingModel.vpnServerPort
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    CheckPassword{
        id : checkPassword
        visible: false
        z:5
        onSigPasswordOk: {
            if(passwordPopupType === 0)
            {
                networkSettingModel.saveData()

                txtLocalIp.innerTxt = txtLocalIp.fakeText
                txtLocalPort.innerTxt = txtLocalPort.fakeText
                txtLocalNetmask.innerTxt = txtLocalNetmask.fakeText
                txtLocalGateway.innerTxt = txtLocalGateway.fakeText
                txtVpnServerIp.innerTxt = txtVpnServerIp.fakeText
                txtVpnServerPort.innerTxt = txtVpnServerPort.fakeText

                txtLocalIp.echoMode = TextInput.Password
                txtLocalPort.echoMode = TextInput.Password
                txtLocalGateway.echoMode = TextInput.Password
                txtLocalNetmask.echoMode = TextInput.Password
                txtVpnServerIp.echoMode = TextInput.Password
                txtVpnServerPort.echoMode = TextInput.Password

                historyDetailPopup.context = qsTr("적용중...")
                historyDetailPopup.touchEnabled = false
                historyDetailPopup.open()
            }
            else
            {
                txtLocalIp.innerTxt = txtLocalIp.actualText
                txtLocalPort.innerTxt = txtLocalPort.actualText
                txtLocalNetmask.innerTxt = txtLocalNetmask.actualText
                txtLocalGateway.innerTxt = txtLocalGateway.actualText
                txtVpnServerIp.innerTxt = txtVpnServerIp.actualText
                txtVpnServerPort.innerTxt = txtVpnServerPort.actualText

                txtLocalIp.echoMode = TextInput.Normal
                txtLocalPort.echoMode = TextInput.Normal
                txtLocalGateway.echoMode = TextInput.Normal
                txtLocalNetmask.echoMode = TextInput.Normal
                txtVpnServerIp.echoMode = TextInput.Normal
                txtVpnServerPort.echoMode = TextInput.Normal

            }
        }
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
                    text: "VPN Server"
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
                    property string actualText: networkSettingModel.localIp
                    property string fakeText: "***********"

                    id: txtLocalIp
                    width: 225
                    height: parent.height
                    anchors.left: lblLocalIp.right
                    anchors.leftMargin: 10
                    innerTxt: fakeText
                    color: "#002E4C"
                    echoMode: TextInput.Password
                    passwordCharacter: "*"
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
                            networkSettingModel.localIp = txtLocalIp.contextTxt
                            if (passwordPopupType === 0)
                                txtLocalIp.innerTxt = fakeText
                            else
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
                    property string actualText: networkSettingModel.vpnServerIp
                    property string fakeText: "***********"

                    id: txtVpnServerIp
                    width: 225
                    height: parent.height
                    anchors.left: lblVpnServerIp.right
                    anchors.leftMargin: 10
                    innerTxt: fakeText
                    echoMode: TextInput.Password
                    passwordCharacter: "*"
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
                            networkSettingModel.vpnServerIp = txtVpnServerIp.contextTxt
                            if (passwordPopupType === 0)
                                txtVpnServerIp.innerTxt = fakeText
                            else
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
                    property string actualText: networkSettingModel.localPort
                    property string fakeText: "***********"

                    id: txtLocalPort
                    width: 225
                    height: parent.height
                    anchors.left: lblLocalPort.right
                    anchors.leftMargin: 10
                    color: "#002E4C"
                    innerTxt: fakeText
                    horizontalAlignment: Text.AlignHCenter
                    echoMode: TextInput.Password
                    passwordCharacter: "*"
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
                            networkSettingModel.localPort = txtLocalPort.contextTxt
                            if (passwordPopupType === 0)
                                txtLocalPort.innerTxt = fakeText
                            else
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
                    property string actualText: networkSettingModel.vpnServerPort
                    property string fakeText: "***********"

                    id: txtVpnServerPort
                    width: 225
                    height: parent.height
                    anchors.left: lblVpnServerPort.right
                    anchors.leftMargin: 10
                    innerTxt: fakeText
                    color: "#002E4C"
                    echoMode: TextInput.Password
                    passwordCharacter: "*"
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
                            networkSettingModel.vpnServerPort = txtVpnServerPort.contextTxt
                            if (passwordPopupType === 0)
                                txtVpnServerPort.innerTxt = fakeText
                            else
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
                    property string actualText: networkSettingModel.localMask
                    property string fakeText: "***********"

                    id: txtLocalNetmask
                    width: 225
                    height: parent.height
                    anchors.left: lblLocalNetmask.right
                    anchors.leftMargin: 10
                    innerTxt: fakeText
                    echoMode: TextInput.Password
                    passwordCharacter: "*"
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
                            networkSettingModel.localMask = txtLocalNetmask.contextTxt
                            if (passwordPopupType === 0)
                                txtLocalNetmask.innerTxt = fakeText
                            else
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
                    property string actualText: networkSettingModel.localGateway
                    property string fakeText: "***********"

                    id: txtLocalGateway
                    width: 225
                    height: parent.height
                    anchors.left: lblLocalGateway.right
                    anchors.leftMargin: 10
                    innerTxt: fakeText
                    echoMode: TextInput.Password
                    passwordCharacter: "*"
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
                            networkSettingModel.localGateway = txtLocalGateway.contextTxt
                            if (passwordPopupType === 0)
                                txtLocalGateway.innerTxt = fakeText
                            else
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
                    title: qsTr("IP 확인")
                    btnNormalColor: "#EAEAEA"
                    normalTxtColor: "#002E4C"
                    btnPressedColor: "#002E4C"
                    pressedTxtColor: "#FFFFFF"
                    fontSize: 25
                    onBtnClicked:
                    {
                        passwordPopupType = 1
                        checkPassword.open()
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
                        passwordPopupType = 0
                        checkPassword.open()
                    }
                }
            }
        }
    }

    footer: Footer{}
}

/*##^##
Designer {
    D{i:9;anchors_height:31;anchors_width:218;anchors_x:171;anchors_y:177}
}
##^##*/
