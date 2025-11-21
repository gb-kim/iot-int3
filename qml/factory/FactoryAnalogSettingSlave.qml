import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "factoryAnalogSettingSlave"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight

    title : qsTr("FACTORY - 아날로그 - SLAVE")

    property string  prevPage
    property var min
    property var max

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        analogInputModel.curIndex = 1
        console.log("[onCompleted] page:", commonModel.pageName)
//        ct0.text = analogInputModel.value[0].toFixed(2)
//        ct1.text = analogInputModel.value[1].toFixed(2)
//        ct2.text = analogInputModel.value[2].toFixed(2)
//        ct3.text = analogInputModel.value[3].toFixed(2)
//        ct4.text = analogInputModel.value[4].toFixed(2)
//        ct5.text = analogInputModel.value[5].toFixed(2)
//        ct6.text = analogInputModel.value[6].toFixed(2)
//        ct7.text = analogInputModel.value[7].toFixed(2)
//        ch8.text = analogInputModel.slaveCh8.toFixed(2)
//        ch9.text = analogInputModel.slaveCh9.toFixed(2)
    }

    Timer{
        repeat: true
        interval: 500
        running: true
        onTriggered:
        {
            ct0.text = analogInputModel.value[0].toFixed(2)
            ct1.text = analogInputModel.value[1].toFixed(2)
            ct2.text = analogInputModel.value[2].toFixed(2)
            ct3.text = analogInputModel.value[3].toFixed(2)
            ct4.text = analogInputModel.value[4].toFixed(2)
            ct5.text = analogInputModel.value[5].toFixed(2)
            ct6.text = analogInputModel.value[6].toFixed(2)
            ct7.text = analogInputModel.value[7].toFixed(2)
            ch8.text = analogInputModel.slaveCh8.toFixed(2)
            ch9.text = analogInputModel.slaveCh9.toFixed(2)
        }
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
            subject: qsTr("FACTORY - 아날로그 - SLAVE ") + analogInputModel.curIndex
            backBtn: true
        }

        Rectangle{
            x:46
            y:71
            width: 708
            height: 262
            color: "#439644"

            // -------- ct-0 ---------
            Rectangle{
                x:8
                y:184
                width: 70
                height: 70
                color: (analogInputModel.value[0].toFixed(2) >= 1.1)?"#0000ff":"#ff0000"
                Text {
                    id: ct0
                    width: parent.width
                    height: parent.height
                    color: "#FFFFFF"
                    text: "0.00"
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:8
                y:153
                width: 70
                height: 25
                color: "#FFFFFF"
                text : "CT-0"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ct-1 ---------
            Rectangle {
                x: 97
                y: 184
                width: 70
                height: 70
                color: (analogInputModel.value[1].toFixed(2) >= 1.1)?"#0000ff":"#ff0000"
                Text {
                    id: ct1
                    width: parent.width
                    height: parent.height
                    color: "#FFFFFF"
                    text: "0.00"
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:97
                y:153
                width: 70
                height: 25
                color: "#FFFFFF"
                text : "CT-1"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ct-2 ---------
            Rectangle {
                x: 184
                y: 184
                width: 70
                height: 70
                color: (analogInputModel.value[2].toFixed(2) >= 1.1)?"#0000ff":"#ff0000"
                Text {
                    id: ct2
                    width: parent.width
                    height: parent.height
                    color: "#FFFFFF"
                    text: "0.00"
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:184
                y:153
                width: 70
                height: 25
                color: "#FFFFFF"
                text : "CT-2"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ct-3 ---------
            Rectangle {
                x: 269
                y: 184
                width: 70
                height: 70
                color: (analogInputModel.value[3].toFixed(2) >= 1.1)?"#0000ff":"#ff0000"
                Text {
                    id: ct3
                    width: parent.width
                    height: parent.height
                    color: "#FFFFFF"
                    text: "0.00"
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:269
                y:153
                width: 70
                height: 25
                color: "#FFFFFF"
                text : "CT-3"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ct-4 ---------
            Rectangle {
                x: 355
                y: 184
                width: 70
                height: 70
                color: (analogInputModel.value[4].toFixed(2) >= 1.1)?"#0000ff":"#ff0000"
                Text {
                    id: ct4
                    width: parent.width
                    height: parent.height
                    color: "#FFFFFF"
                    text: "0.00"
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:355
                y:153
                width: 70
                height: 25
                color: "#FFFFFF"
                text : "CT-4"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ct-6 ---------
            Rectangle {
                x: 446
                y: 184
                width: 70
                height: 70
                color: (analogInputModel.value[5].toFixed(2) >= 1.1)?"#0000ff":"#ff0000"
                Text {
                    id: ct5
                    width: parent.width
                    height: parent.height
                    color: "#FFFFFF"
                    text: "0.00"
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:446
                y:153
                width: 70
                height: 25
                color: "#FFFFFF"
                text : "CT-5"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ct-6 ---------
            Rectangle {
                x: 538
                y: 184
                width: 70
                height: 70
                color: (analogInputModel.value[6].toFixed(2) >= 1.1)?"#0000ff":"#ff0000"
                Text {
                    id: ct6
                    width: parent.width
                    height: parent.height
                    color: "#FFFFFF"
                    text: "0.00"
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:538
                y:153
                width: 70
                height: 25
                color: "#FFFFFF"
                text : "CT-6"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }
            // -------- ct-7 ---------
            Rectangle {
                x: 630
                y: 184
                width: 70
                height: 70
                color: (analogInputModel.value[7].toFixed(2) >= 1.1)?"#0000ff":"#ff0000"
                Text {
                    id: ct7
                    width: parent.width
                    height: parent.height
                    color: "#FFFFFF"
                    text: "0.00"
                    font.pointSize: 16
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Label{
                x:630
                y:153
                width: 70
                height: 25
                color: "#FFFFFF"
                text : "CT-7"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ch 8 (4~20mA) ---------
            Rectangle {
                x: 630
                y: 35
                width: 70
                height: 70
                color: (analogInputModel.slaveCh8.toFixed(2) >= 3.5)?"#0000ff":"#ff0000"
                Text {
                    id: ch8
                    width: parent.width
                    height: parent.height
                    color: "#FFFFFF"
                    text: "0.00"
                    font.pointSize: 16
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }

            Label{
                x:115
                y:58
                width: 52
                height: 25
                color: "#FFFFFF"
                text : "J3 RTD(mA)"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ch 9 (4~20mA) ---------
            Rectangle {
                x: 8
                y: 35
                width: 70
                height: 70
                color: (analogInputModel.slaveCh9.toFixed(2) >= 3.5)?"#0000ff":"#ff0000"
                Text {
                    id: ch9
                    width: parent.width
                    height: parent.height
                    color: "#FFFFFF"
                    text: "0.00"
                    font.pointSize: 16
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }

            Label{
                x:556
                y:58
                width: 52
                height: 25
                color: "#FFFFFF"
                text : "J2 CT(mA)"
                font.pointSize: 16
                styleColor: "#FFFFFF"
                horizontalAlignment: Text.AlignHCenter
            }

            // -------- ----------------- ---------

            Label {
                x: 134
                y: 35
                width: 440
                height: 98
                color: "#FFFFFF"
                text: "XGATE - SLAVE " + analogInputModel.curIndex
                font.bold: true
                verticalAlignment: Text.AlignVCenter
                styleColor: "#FFFFFF"
                font.pointSize: 26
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
                    if(analogInputModel.curIndex === 1)
                    {
                        analogInputModel.curIndex = 0
                        stack.StackView.view.pop()
                    }
                    else
                        analogInputModel.curIndex = analogInputModel.curIndex - 1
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
                    factorySettingModel.confirmAnalog(analogInputModel.curIndex, 1)
                    analogInputModel.clearAnalogInputData()

                    if(analogInputModel.curIndex !== 4)
                        analogInputModel.curIndex = analogInputModel.curIndex + 1
                }
            }
        }
    } // end of rectangle (body frame)
}


