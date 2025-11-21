import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../"

Page {
    id: stack
    objectName: "modbusSetting"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("MODBUS 설정")

    property string  prevPage

    property var itemName:["a","b","c"]
    property var itemAddr:["1","2","3"]

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    PopupKeyboard{
        id: popupKeyboard
        visible: false
    }

    CheckPassword{
        id : checkPassword
        visible: false
        z:10
        onSigPasswordOk: {
            networkSettingModel.saveData()
        }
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
        }
        // ------------------------------------------------------------

        Rectangle
        {
            x:18
            y:15
            width: 102
            height: 36
            color: "#7D7D7D"
            radius: 20
            border.width: 0

            Rectangle
            {
                x:2
                y:2
                width: 50
                height: 32
                color: "#7D7D7D"
                radius: 20
                border.width: 0

                Label {
                    x:0
                    y:0
                    width: 50
                    height: 34
                    color: "#FFFFFF"
                    text: qsTr("TCP")
                    font.pointSize: 10
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label {
                x:50
                y:2
                width: 50
                height: 32
                color: "#FFFFFF"
                text: qsTr("RTU")
                font.pointSize: 10
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
            MouseArea
            {
                anchors.fill: parent
                onClicked: {
                    stack.StackView.view.replace(GConsts.SCREEN_SETTINGS_MODBUS_SLAVE)
                }
            }
        }

        // ------------------------------------------------------------
        Label {
            x: 266
            y: 94
            width: 139
            height: 23
            text:  "항목"
            background: Rectangle { color: "#002E4C" }
//            font.pixelSize: fontSize
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            color: "#FFFFFF"
        }

        Label {
            x: 411
            y: 94
            width: 139
            height: 23
            text: "ADDR."
            background: Rectangle { color: "#002E4C" }
//            font.pixelSize: fontSize
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            color: "#FFFFFF"
        }
        // ------------------------------------------------------------
        ListView
        {
            id:listView
            x:0
            y: 123
            width: 800
            height: 271
            spacing: 8
            clip: true

            snapMode: ListView.SnapToItem
            model: 3//itemName.length
            delegate:
                Rectangle
                {
                    id: bgColor
                    x:0
                    y:0
                    width: 780
                    height: 37

                    Rectangle
                    {
                        x:266
                        y:0
                        width: 139
                        height: 37
                        color: {
                                "#7D7D7D"
                        }

                        Label {
                            id:txtName
                            x:0
                            y:0
                            width:139
                            height:37
                            color: "#FFFFFF"
                            text: itemName[index]
                            font.pixelSize: 25
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            background: Rectangle {
                                color: "#7D7D7D"
                            }
                        }
                    }

                    Rectangle
                    {
                        x:411
                        y:0
                        width: 139
                        height: 37
                        color: {
                                "#7D7D7D"
                        }

                        Label {
                            id: txtAddr
                            x: 0
                            y: 0
                            width: 139
                            height: 37
                            text: itemAddr[index]
                            font.pointSize: 20
                            color: "#FFFFFF"
                            elide: Text.ElideRight
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                popupKeyboard.open()
                                popupKeyboard.context_id = txtAddr
                                popupKeyboard.context_txt = qsTr("")
                                popupKeyboard.item_id = 1
                                popupKeyboard.item_sub_id = index
                            }
                        }
                    }
                }
        }

        // -----------------------------------------------------------

        ButtonComponent {
            id : btnSave
            x: 290
            y: 400
            width: 233
            height: 40
            title: qsTr("저장")
            anchors.rightMargin: 0
            anchors.leftMargin: 650
            fontSize: 20
            onBtnClicked:
            {
                checkPassword.visible = true
            }
        }
        // ------------------------------------------------------------
    }
}
