import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common"
import "../common/GlobalConsts.js" as GConsts
import "../"

Page {
    id: stack
    objectName: "serialNumber"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("Serial Number")

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName

        textField.innerTxt = systemSettingModel.gwModel
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
    }

    TitleFrame {
        subject: title
        backBtn: true
    }

    ListModel {
        id: keypadBtnList
        ListElement { numBtnText: "0" }
        ListElement { numBtnText: "1" }
        ListElement { numBtnText: "2" }
        ListElement { numBtnText: "3" }
        ListElement { numBtnText: "4" }
        ListElement { numBtnText: "5" }
        ListElement { numBtnText: "6" }
        ListElement { numBtnText: "7" }
        ListElement { numBtnText: "8" }
        ListElement { numBtnText: "9" }
        ListElement { numBtnText: "A" }
        ListElement { numBtnText: "B" }
        ListElement { numBtnText: "D" }
        ListElement { numBtnText: "E" }
        ListElement { numBtnText: "F" }
        ListElement { numBtnText: "G" }
        ListElement { numBtnText: "H" }
        ListElement { numBtnText: "I" }
        ListElement { numBtnText: "J" }
        ListElement { numBtnText: "K" }
        ListElement { numBtnText: "L" }
        ListElement { numBtnText: "M" }
        ListElement { numBtnText: "N" }
        ListElement { numBtnText: "O" }
        ListElement { numBtnText: "P" }
        ListElement { numBtnText: "Q" }
        ListElement { numBtnText: "R" }
        ListElement { numBtnText: "S" }
        ListElement { numBtnText: "T" }
        ListElement { numBtnText: "U" }
        ListElement { numBtnText: "V" }
        ListElement { numBtnText: "W" }
        ListElement { numBtnText: "X" }
        ListElement { numBtnText: "Y" }
        ListElement { numBtnText: "Z" }
        ListElement { numBtnText: "-" }
        ListElement { numBtnText: "#" }
    }

    Rectangle {
        id: bodyFrame
        x: 0
        y: 70
        width: 800
        height: 410
        color: GConsts.bodyframeColor
        z:2


        TextFieldComponent {
            id: textField
            y: 10
            width: 400
            height: 55
            anchors.horizontalCenterOffset: 0
            anchors.horizontalCenter: parent.horizontalCenter
            font.pixelSize: 25

            //echoMode: TextInput.Password
            placeholderText: "Serial Number"

            onClicked: {
                focus = false
            }
        }

        Rectangle {
            x: 10
            y: 90
            width: 700
            height: 250
            color: "transparent"
            anchors.verticalCenter: parent.verticalCenter
            anchors.horizontalCenter: parent.horizontalCenter

            Grid {
                x: 0
                y: 0
                width: 568
                height: 235
                anchors.horizontalCenter: parent.horizontalCenter
                rows: 4; columns: 10; spacing: 2
                Repeater {
                    id: repeater_keypad
                    model: keypadBtnList
                    Rectangle {
                        width: 55; height: 55
                        Button {
                            text: numBtnText
                            font.pixelSize: 20
                            anchors.fill: parent

                            onClicked: {
                                if (textField.txtLen < 25) {
                                    textField.innerTxt = textField.innerTxt + text
                                }
                            }
                        }
                    }
                }
            }
        } // end of rectangle

        ButtonComponent {
            id: btnBackspace
            x: 105
            y: 330
            width: 120
            height: 40
            title: qsTr("Backspace")
            fontSize: 20
            onBtnClicked: {
                textField.innerTxt = textField.innerTxt.substring(0, textField.txtLen - 1)
            }
        }

        ButtonComponent {
            id: btnClear
            x: 230
            y: 330
            width: 120
            height: 40
            title: qsTr("Clear")
            fontSize: 20
            onBtnClicked: {
                textField.innerTxt = qsTr("")
            }
        }

        ButtonComponent {
            id: btnSave
            x: 554
            y: 330
            width: 120
            height: 40
            title: qsTr("Save")
            fontSize: 20
            onBtnClicked: {
                systemSettingModel.gwModel = textField.innerTxt
                stack.StackView.view.pop()
            }
        }
    } // end of rectangle (body frame)
}
