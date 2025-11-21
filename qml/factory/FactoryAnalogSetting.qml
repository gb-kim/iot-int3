import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "factoryAnalogSettingXGate"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("FACTORY - 아날로그 - XGATE")

    property string  prevPage
    property var min
    property var max

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        analogInputModel.curIndex = 0
        console.log("[onCompleted] page:", commonModel.pageName)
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
        }

        Rectangle{
            x:46
            y:71
            width: 708
            height: 262
            color: "#439644"

            // -------- ch 1 ---------
            Rectangle{
                x:306
                y:197
                width: 52
                height: 52
                color: (analogInputModel.value[0].toFixed(2) >= 4.00)?"#0000ff":"#ff0000"
                Text {
                    width: 52
                    height: 52
                    color: "#FFFFFF"
                    text: analogInputModel.value[0].toFixed(2)
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:306
                y:166
                width: 52
                height: 25
                color: "#FFFFFF"
                text : "CH1"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ch 2 ---------
            Rectangle {
                x: 364
                y: 197
                width: 52
                height: 52
                color: (analogInputModel.value[1].toFixed(2) >= 4.00)?"#0000ff":"#ff0000"
                Text {
                    width: 52
                    height: 52
                    color: "#FFFFFF"
                    text: analogInputModel.value[1].toFixed(2)
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:364
                y:166
                width: 52
                height: 25
                color: "#FFFFFF"
                text : "CH2"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ch 3 ---------
            Rectangle {
                x: 422
                y: 197
                width: 52
                height: 52
                color: (analogInputModel.value[2].toFixed(2) >= 4.00)?"#0000ff":"#ff0000"
                Text {
                    width: 52
                    height: 52
                    color: "#FFFFFF"
                    text: analogInputModel.value[2].toFixed(2)
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:422
                y:166
                width: 52
                height: 25
                color: "#FFFFFF"
                text : "CH3"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ch 4 ---------
            Rectangle {
                x: 480
                y: 197
                width: 52
                height: 52
                color: (analogInputModel.value[3].toFixed(2) >= 4.00)?"#0000ff":"#ff0000"
                Text {
                    width: 52
                    height: 52
                    color: "#FFFFFF"
                    text: analogInputModel.value[3].toFixed(2)
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:480
                y:166
                width: 52
                height: 25
                color: "#FFFFFF"
                text : "CH4"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ch 5 ---------
            Rectangle {
                x: 538
                y: 197
                width: 52
                height: 52
                color: (analogInputModel.value[4].toFixed(2) >= 4.00)?"#0000ff":"#ff0000"
                Text {
                    width: 52
                    height: 52
                    color: "#FFFFFF"
                    text: analogInputModel.value[4].toFixed(2)
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:538
                y:166
                width: 52
                height: 25
                color: "#FFFFFF"
                text : "CH5"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ch 6 ---------
            Rectangle {
                x: 596
                y: 197
                width: 52
                height: 52
                color: (analogInputModel.value[5].toFixed(2) >= 4.00)?"#0000ff":"#ff0000"
                Text {
                    width: 52
                    height: 52
                    color: "#FFFFFF"
                    text: analogInputModel.value[5].toFixed(2)
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:596
                y:166
                width: 52
                height: 25
                color: "#FFFFFF"
                text : "CH6"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ch 7 ---------
            Rectangle {
                x: 648
                y: 139
                width: 52
                height: 52
                color: (analogInputModel.value[6].toFixed(2) >= 4.00)?"#0000ff":"#ff0000"
                Text {
                    width: 52
                    height: 52
                    color: "#FFFFFF"
                    text: analogInputModel.value[6].toFixed(2)
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:596
                y:139
                width: 52
                height: 25
                color: "#FFFFFF"
                text : "CH7"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }
            // -------- ch 8 ---------
            Rectangle {
                x: 648
                y: 81
                width: 52
                height: 52
                color: (analogInputModel.value[7].toFixed(2) >= 4.00)?"#0000ff":"#ff0000"
                Text {
                    width: 52
                    height: 52
                    color: "#FFFFFF"
                    text: analogInputModel.value[7].toFixed(2)
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:596
                y:81
                width: 52
                height: 25
                color: "#FFFFFF"
                text : "CH8"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            ButtonComponent {
                x: 0
                y: 307
                width: 100
                height: 40
                title: qsTr("이전")
                fontSize: 20
                onBtnClicked:
                {
                    stack.StackView.view.pop()
                }
            }

            ButtonComponent {
                x: 608
                y: 307
                width: 100
                height: 40
                title: qsTr("다음")
                fontSize: 20
                onBtnClicked:
                {
                    factorySettingModel.confirmAnalog(0, 1)
                    stack.StackView.view.push(GConsts.SCREEN_FACTORY_ANALOG_SETTING_SLAVE)
                }
            }

            Label {
                x: 34
                y: 35
                width: 440
                height: 98
                color: "#FFFFFF"
                text: "XGATE - MAIN Analog Input"
                font.bold: true
                verticalAlignment: Text.AlignVCenter
                styleColor: "#FFFFFF"
                font.pointSize: 26
                horizontalAlignment: Text.AlignHCenter
            }
        }
    } // end of rectangle (body frame)
}


