import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../"

Page {
    id: stack
    objectName: "dcsSetting"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("DCS 설정")

//    property int dcsIndex: networkSettingModel.dcsIndex
    property int dcsCount: 0
    property string  prevPage

    property var passwordPopupType: 0

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        dcsCount = networkSettingModel.getDcsCount()

        if(networkSettingModel.dcsServerIp == "")
            btnNextArrow.enabled = false
        else
            btnNextArrow.enabled = true
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    Connections{
        target: networkSettingModel
        onDcsIndexChanged:{
            txtDcsServerIp.text = networkSettingModel.dcsServerIp
            txtDcsServerPort.text = networkSettingModel.dcsServerPort

            if(networkSettingModel.dcsServerIp == "")
                btnNextArrow.enabled = false
            else
                btnNextArrow.enabled = true

            dcsCount = networkSettingModel.getDcsCount()
        }

        onDcsServerIpChanged:{
            if(networkSettingModel.dcsServerIp == "")
                btnNextArrow.enabled = false
            else
                btnNextArrow.enabled = true
        }
    }

    CheckPassword{
        id : checkPassword
        visible: false
        z:10
        onSigPasswordOk: {
            if(passwordPopupType === 0)
            {
                networkSettingModel.saveData()

                txtLocalIp.innerTxt = txtLocalIp.fakeText
                txtLocalPort.innerTxt = txtLocalPort.fakeText
                txtLocalMask.innerTxt = txtLocalMask.fakeText
                txtLocalGateway.innerTxt = txtLocalGateway.fakeText
                txtDcsServerIp.innerTxt = txtDcsServerIp.fakeText
                txtDcsServerPort.innerTxt = txtDcsServerPort.fakeText

                txtLocalIp.echoMode = TextInput.Password
                txtLocalPort.echoMode = TextInput.Password
                txtLocalGateway.echoMode = TextInput.Password
                txtLocalMask.echoMode = TextInput.Password
                txtDcsServerIp.echoMode = TextInput.Password
                txtDcsServerPort.echoMode = TextInput.Password
            }
            else
            {
                txtLocalIp.echoMode = TextInput.Normal
                txtLocalPort.echoMode = TextInput.Normal
                txtLocalgateway.echoMode = TextInput.Normal
                txtLocalMask.echoMode = TextInput.Normal
                txtDcsServerIp.echoMode = TextInput.Normal
                txtDcsServerPort.echoMode = TextInput.Normal
            }
        }
    }

    PopupKeyboard{
        id: popupKeyboard
        visible: false
    }

    header: Header{}

    Rectangle{
        x:0
        y:0
        width: 800
        height: 480
        color: "#000000"
        z:3

        TitleFrame {
            subject: title
            backBtn: true
        }

        Rectangle{
            x:8
            y:77
            width: 393
            height: 370
            color: "#000000"
            radius: 5
            border.width: 2
            border.color: "#FFFFFF"
            z:3

            Rectangle{
                x:0
                y:61
                width: 393
                height: 2
                color: "#000000"
                radius: 5
                border.width: 2
                border.color: "#FFFFFF"
                z:3
            }

            Label {
                x: 8
                y: 5
                width: 377
                height: 50
                color: "#FFFFFF"
                text: "LOCAL 2 (IOT)"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 25
            }

            Label {
                x: 8
                y: 79
                width: 129
                height: 50
                color: "#FFFFFF"
                text: "IP"
                font.pixelSize: 25
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#2f2f2f"
                }
            }

            TextFieldComponent {
                property string actualText: networkSettingModel.local2Ip
                property string fakeText: "***********"

                id: txtLocalIp
                x: 147
                y: 79
                width: 238
                height: 50
                innerTxt: fakeText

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
                        if (passwordPopupType === 0)
                            txtLocalIp.innerTxt = fakeText
                        else
                            txtLocalIp.innerTxt = actualText
                    }
                }
                font.pixelSize: 25
                horizontalAlignment: Text.AlignHCenter
            }

            Label {
                x: 8
                y: 135
                width: 129
                height: 51
                color: "#FFFFFF"
                text: "PORT"
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#2f2f2f"
                }
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 25
            }

            TextFieldComponent {
                property string actualText: networkSettingModel.local2Port
                property string fakeText: "***********"
                
                id: txtLocalPort
                x: 147
                y: 136
                width: 238
                height: 50
                innerTxt: fakeText
                horizontalAlignment: Text.AlignHCenter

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
                        if (passwordPopupType === 0)
                            txtLocalPort.innerTxt = fakeText
                        else
                            txtLocalPort.innerTxt = actualText
                    }
                }
                font.pixelSize: 25
            }

            Label {
                x: 8
                y: 192
                width: 129
                height: 50
                color: "#FFFFFF"
                text: "NETMASK"
                font.pixelSize: 25
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#2f2f2f"
                }
            }

            TextFieldComponent {
                property string actualText: networkSettingModel.local2Mask
                property string fakeText: "***********"

                id: txtLocalMask
                x: 147
                y: 192
                width: 238
                height: 50
                innerTxt: fakeText

                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 15
                    popupKeyboard.context_id = txtLocalMask
                    popupKeyboard.checkContext = true
                }

                onTextChanged: {
                    if (txtLocalNetmask.contextTxt === popupKeyboard.context_txt) {
                        networkSettingModel.local2Mask = txtLocalNetmask.contextTxt
                        if (passwordPopupType === 0)
                            txtLocalNetmask.innerTxt = fakeText
                        else
                            txtLocalNetmask.innerTxt = actualText
                    }
                }
                font.pixelSize: 25
                horizontalAlignment: Text.AlignHCenter
            }

            Label {
                x: 8
                y: 248
                width: 129
                height: 50
                color: "#FFFFFF"
                text: "GATEWAY"
                font.pixelSize: 25
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#2f2f2f"
                }
            }

            TextFieldComponent {
                property string actualText: networkSettingModel.local2Gateway
                property string fakeText: "***********"

                id: txtLocalgateway
                x: 147
                y: 248
                width: 238
                height: 50
                innerTxt: fakeText

                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 15
                    popupKeyboard.context_id = txtLocalgateway
                    popupKeyboard.checkContext = true
                }

                onTextChanged: {
                    if (txtLocalgateway.text === popupKeyboard.context_txt) {
                        networkSettingModel.local2Gateway = txtLocalGateway.contextTxt
                        if (passwordPopupType === 0)
                            txtLocalGateway.innerTxt = fakeText
                        else
                            txtLocalGateway.innerTxt = actualText
                    }
                }
                font.pixelSize: 25
                horizontalAlignment: Text.AlignHCenter
            }

        }

        // ------------------------------------------------------------

        Rectangle{
            x:407
            y:77
            width: 385
            height: 370
            color: "#000000"
            radius: 5
            border.width: 2
            border.color: "#FFFFFF"
            z:3

            Rectangle{
                x:0
                y:60
                width: 385
                height: 2
                color: "#000000"
                radius: 5
                border.width: 2
                border.color: "#FFFFFF"
                z:3
            }

            ButtonComponent {
                x: 8
                y: 4
                width: 50
                height: 50
                title: qsTr("<")
                anchors.rightMargin: 0
                anchors.leftMargin: 650
                fontSize: 25
                enabled: {
                    if(networkSettingModel.dcsIndex > 0)
                        true
                    else
                        false
                }

                onBtnClicked:
                {
//                    networkSettingModel.dcsIndex = networkSettingModel.dcsIndex - 1
                    networkSettingModel.goToPrevItem()
                    dcsCount = networkSettingModel.getDcsCount()
                }
            }

            Label {
                id: lblDscCount
                x: 64
                y: 4
                width: 257
                height: 50
                color: "#FFFFFF"
                text: "DCS SERVER" + " ( " + (networkSettingModel.dcsIndex+1) + " / " + dcsCount +" )"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 25
            }

            ButtonComponent {
                id : btnNextArrow
                x: 327
                y: 4
                width: 50
                height: 50
                title: qsTr(">")
                anchors.rightMargin: 0
                anchors.leftMargin: 650
                fontSize: 25

                onBtnClicked:
                {
//                    networkSettingModel.dcsIndex = networkSettingModel.dcsIndex + 1
                    networkSettingModel.goToNextItem()
                    dcsCount = networkSettingModel.getDcsCount()
                }
            }

            Label {
                x: 8
                y: 79
                width: 129
                height: 50
                color: "#FFFFFF"
                text: "IP"
                font.pixelSize: 25
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#2f2f2f"
                }
            }

            TextFieldComponent {
                property string actualText: networkSettingModel.dcsServerIp
                property string fakeText: "***********"

                id: txtDcsServerIp
                x: 143
                y: 79
                width: 234
                height: 50
                innerTxt: fakeText

                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 15
                    popupKeyboard.context_id = txtDcsServerIp
                    popupKeyboard.checkContext = true
                }

                onTextChanged: {
                    if (txtDcsServerIp.text === popupKeyboard.context_txt) {
                        networkSettingModel.dcsServerIp = dcsServerIp.contextTxt
                        if (passwordPopupType === 0)
                            dcsServerIp.innerTxt = fakeText
                        else
                            dcsServerIp.innerTxt = actualText
                    }
                }
                font.pixelSize: 25
                horizontalAlignment: Text.AlignHCenter
            }

            Label {
                x: 8
                y: 135
                width: 129
                height: 50
                color: "#FFFFFF"
                text: "PORT"
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#2f2f2f"
                }
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 25
            }

            TextFieldComponent {
                property string actualText: networkSettingModel.dcsServerPort
                property string fakeText: "***********"

                id: txtDcsServerPort
                x: 143
                y: 135
                width: 234
                height: 50
                innerTxt: fakeText
                horizontalAlignment: Text.AlignHCenter

                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 5
                    popupKeyboard.context_id = txtDcsServerPort
                    popupKeyboard.checkContext = true
                }

                onTextChanged: {
                    if (txtDcsServerPort.text === popupKeyboard.context_txt) {
                        networkSettingModel.dcsServerPort = txtdcsServerPort.contextTxt
                        if (passwordPopupType === 0)
                            txtdcsServerPort.innerTxt = fakeText
                        else
                            txtdcsServerPort.innerTxt = actualText
                    }
                }
                font.pixelSize: 25
            }

            ButtonComponent {
                id : btnDel
                x: 122
                y: 191
                width: 142
                height: 39
                title: qsTr("삭제")
                fontSize: 25
                onBtnClicked:
                {
                    networkSettingModel.deleteData();
                }
            }
        }

        // ------------------------------------------------------------
        ButtonComponent {
            id : btnShow
            x: 558
            y: 10
            width: 78
            height: 39
            title: qsTr("IP 확인")
            btnNormalColor: "#EAEAEA"
            normalTxtColor: "#002E4C"
            btnPressedColor: "#002E4C"
            pressedTxtColor: "#FFFFFF"
            anchors.rightMargin: 0
            anchors.leftMargin: 650
            fontSize: 25
            onBtnClicked:
            {
                passwordPopupType = 1
                checkPassword.open()
            }
        }

        ButtonComponent {
            id : btnSave
            x: 642
            y: 8
            width: 142
            height: 39
            title: qsTr("저장 후 재실행")
            btnNormalColor: "#EAEAEA"
            normalTxtColor: "#002E4C"
            btnPressedColor: "#002E4C"
            pressedTxtColor: "#FFFFFF"
            anchors.rightMargin: 0
            anchors.leftMargin: 650
            fontSize: 25
            onBtnClicked:
            {
                passwordPopupType = 0
                checkPassword.open()
            }
        }
    }
}
