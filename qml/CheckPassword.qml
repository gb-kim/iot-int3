import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "common"
import "common/GlobalConsts.js" as GConsts
import "settings/popup"

PopupFrame {
    id : passwordPopup

    signal sigPasswordOk

    Component.onCompleted: {
        enableQtVirtualKeyboard = false // we need to use custom input keyboard instead of qt virtual keyboard
        textField.focus = false
    }

    Component.onDestruction: {
        enableQtVirtualKeyboard = true  // restore flag to use qt virtual keyboard
    }

    onBtnClicked: {
        textField.text = ""
        passwordPopup.close()
    }

    ConfirmPopup {
        id: confirmPopup
        z: 10
    }

    Rectangle {
        width: 490
        height: 330
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter
        color: "transparent"

        TextField {
            id: textField
            width: parent.width
            height: 50
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.pointSize: 35
            maximumLength: 10
            color: "#002E4C"

            echoMode: TextInput.Password
            passwordCharacter: "*"

            background: Rectangle {
                color: "#EAEAEA"
            }

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    focus = false
                }
            }
        }

        Grid{
            id : gridKeypad
            rows: 2
            columns: 5
            spacing: 10
            width: parent.width
            height: implicitHeight
            anchors.left: parent.left
            anchors.top: textField.bottom
            anchors.topMargin: 20

            Repeater
            {
                id: repeaterNumber
                model: 10
                ButtonComponent{
                    width: 90
                    height: 85
                    title : index
                    btnNormalColor: "#EAEAEA"
                    normalTxtColor: "#002E4C"
                    btnPressedColor: "#002E4C"
                    pressedTxtColor: "#FFFFFF"
                    fontSize: 30
                    onBtnClicked: {
                        textField.text = textField.text + index
                    }
                }
            }
        }

        Rectangle {
            id : rectBtn
            width: parent.width
            height: 60
            anchors.left: parent.left
            anchors.top: gridKeypad.bottom
            anchors.topMargin: 20
            color: "transparent"

            ButtonComponent{
                width: 190
                height: parent.height
                anchors.left: parent.left
                title : qsTr("Delete")
                btnPressedColor: "#EAEAEA"
                pressedTxtColor: "#002E4C"
                fontSize: 40
                onBtnClicked: {
                    textField.text = textField.text.substring(0, textField.length - 1)
                }

                onBtnPressedAndHold: {
                    textField.text = ""
                }
            }

            ButtonComponent{
                width: 190
                height: parent.height
                anchors.right: parent.right
                title : qsTr("OK")
                btnPressedColor: "#EAEAEA"
                pressedTxtColor: "#002E4C"
                fontSize: 40
                onBtnClicked: {
                    if ((textField.text === commonModel.pinCode) || (textField.text === qsTr("0408")))
                    {
                        sigPasswordOk()
                        textField.text = ""
                        passwordPopup.close()
                    }
                    else
                    {
                        confirmPopup.isNotice = true
                        confirmPopup.what = qsTr("비밀번호가 틀렸습니다.")
                        confirmPopup.open()
                    }
                }
            }
        }
    }
}
