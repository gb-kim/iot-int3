import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "itemAddScreen"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("항목 추가")

    property string  prevPage
    property var curFocus

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        curFocus = 0
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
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
        ListElement { numBtnText: "C" }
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

    TitleFrame {
        subject: title
        backBtn: true
    }


    Rectangle {
        id: bodyFrame
        x: 0
        y: 70
        width: 800
        height: 410
        color: GConsts.bodyframeColor
        z:2

        // --------------------------------------------------------------

        TextFieldComponent {
            id: txtItemDesc
            y: 8
            width: 310
            height: 55
            anchors.horizontalCenterOffset: -131
            anchors.horizontalCenter: parent.horizontalCenter
            font.pixelSize: 25

//            echoMode: TextInput.Password
            placeholderText: txtItemDesc.innerTxt=="" ? "항목 이름" : ""

            background: Rectangle {
                color: curFocus == 0 ? "#FFBB00" : txtItemDesc.isSelected ? "#002E4C" : "#EAEAEA"
            }

            onClicked: {
                curFocus = 0
            }
        }

        TextFieldComponent {
            id: txtItemCode
            x: -5
            y: 8
            width: 234
            height: 55
            anchors.horizontalCenter: parent.horizontalCenter
            placeholderText: txtItemCode.innerTxt=="" ? "항목 코드" : ""
            anchors.horizontalCenterOffset: 164
            font.pixelSize: 25
            background: Rectangle {
                color: curFocus != 0 ? "#FFBB00" : txtItemCode.isSelected ? "#002E4C" : "#EAEAEA"
            }
            
            onClicked: {
                curFocus = 1
            }
        }
        // --------------------------------------------------------------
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
                                if(curFocus === 0)
                                {
                                    if (txtItemDesc.txtLen < 5) {
                                        txtItemDesc.innerTxt = txtItemDesc.innerTxt + text
                                    }
                                }
                                else
                                {
                                    if (txtItemCode.txtLen < 1) {
                                        txtItemCode.innerTxt = txtItemCode.innerTxt + text
                                    }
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
                if(curFocus === 0)
                    txtItemDesc.innerTxt = txtItemDesc.innerTxt.substring(0, txtItemDesc.txtLen - 1)
                else
                    txtItemCode.innerTxt = txtItemCode.innerTxt.substring(0, txtItemCode.txtLen - 1)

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
                if(curFocus === 0)
                    txtItemDesc.innerTxt = qsTr("")
                else
                    txtItemCode.innerTxt = qsTr("")
            }
        }

        ButtonComponent {
            id: btnSave
            x: 554
            y: 330
            width: 120
            height: 40
            title: qsTr("추가")
            fontSize: 20
            onBtnClicked: {
                if((txtItemDesc.innerTxt != "") && (txtItemCode.innerTxt != ""))
                {
                    itemSettingModel.appendItemCode(txtItemDesc.innerTxt, txtItemCode.innerTxt);
                    stack.StackView.view.pop()
                }
            }
        }
    }
}
