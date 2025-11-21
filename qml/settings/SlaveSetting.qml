import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "slaveSetting"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("Slave Board 설정")

    property string  prevPage
    property var min
    property var max

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        min = analogInputModel.min
        max = analogInputModel.max
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    Connections{
        target: analogInputModel
        onCurIndexChanged:
        {
            min = analogInputModel.min
            max = analogInputModel.max
            for(var i=0;i<8;i++)
            {
                repeater_range_min.itemAt(i).innerTxt = min[i].toFixed(2)
                repeater_range_max.itemAt(i).innerTxt = max[i].toFixed(2)
            }
        }
    }

    PopupKeyboard {
        id: popupKeyboard
        visible: false
    }

    property int fontSize: 17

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

        ButtonComponent{
            x:703
            y:14
            width:38
            height:38
            z:3
        }

//        /////////////////////////////////////////////////
        Row {
            x: 106
            y: 72
            spacing: 10
            Repeater {
                model: ["PORT", "MIN(mA)", "MAX(mA)", "VALUE"]
                Label {
                    width: 139
                    height: 31
                    text: modelData
                    background: Rectangle { color: "#002E4C" }
                    font.pixelSize: fontSize
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }
        }

        /////////////////////////////////////////////////
        Column {
            x: 106
            y: 111
            spacing: 5
            Repeater {
                model: 8
                Label {
                    width: 139
                    height: 31
                    text: index + 1
                    background: Rectangle { color: "#002E4C" }
                    font.pixelSize: fontSize
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }
        }

        Column {
            x: 255
            y: 111
            spacing: 5
            Repeater {
                id: repeater_range_min
                model: 8
                TextFieldComponent {
                    id: range_min
                    width: 139
                    height: 31
                    innerTxt: min[index].toFixed(2)
                    font.pixelSize: fontSize
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                    
                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_id = range_min
                        popupKeyboard.context_txt = qsTr("") //range_min.innerTxt
                        popupKeyboard.item_id = 0
                        popupKeyboard.item_sub_id = index
                    }
//                    onTextChanged:
//                    {
//                        analogInputModel.setMin(index, range_min.innerTxt)
//                    }
                }
            }
        }

        Column {
            x: 404
            y: 111
            spacing: 5
            Repeater {
                id: repeater_range_max
                model: 8
                TextFieldComponent {
                    id: range_max
                    width: 139
                    height: 31
                    innerTxt: max[index].toFixed(2)
                    font.pixelSize: fontSize
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_id = range_max
                        popupKeyboard.context_txt = qsTr("") //range_max.innerTxt
                        popupKeyboard.item_id = 1
                        popupKeyboard.item_sub_id = index
                    }
//                    onTextChanged:
//                    {
//                        analogInputModel.setMax(index, range_max.innerTxt)
//                    }
                }
            }
        }

        Column {
            x: 553
            y: 111
            spacing: 5
            Repeater {
                id: repeater_output_value
                model: 8
                TextFieldComponent {
                    id: output_value
                    width: 139
                    height: 31
                    innerTxt: analogInputModel.value[index].toFixed(2)
                    color: "#FFFFFF"
                    font.pixelSize: fontSize
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter

                    onClicked: {
                        focus = false
                    }
                }
            }
        }


        // ------------------------------------------------------------

        Image {
            id: imgLeftArrow
            x: 36
            y: 167
            visible: (analogInputModel.curIndex === 0)?false:true
            z: 5
            source: "qrc:/img/arrow_left.png"

            property bool isCanceled: false

            MouseArea {
                x: -20
                y: -40
                width: 80
                height: 80
                anchors.rightMargin: -15
                anchors.leftMargin: -26
                anchors.fill: parent
                anchors.topMargin: -39
                anchors.bottomMargin: -52

                onPressed: {
                    imgLeftArrow.isCanceled = false
                    parent.source = "qrc:/img/arrow_left_clicked.png"
                }
                onReleased: {
                    if(!imgLeftArrow.isCanceled)
                        analogInputModel.goToPrevAddr()
                    parent.source = "qrc:/img/arrow_left.png"
                }
                onExited: {
                    imgLeftArrow.isCanceled = true
                }
            }
        }

        Image {
            id: imgRightArrow
            x: 722
            y: 167
            anchors.right: parent.right
            anchors.rightMargin: 70
            anchors.verticalCenter: parent.verticalCenter
            visible: (analogInputModel.curIndex === 4)?false:true
            z: 5
            source: "qrc:/img/arrow_right.png"

            property bool isCanceled: false

            MouseArea {
                x: -10
                y: -40
                width: 80
                height: 80
                anchors.leftMargin: -14
                anchors.fill: parent
                anchors.topMargin: -43
                anchors.bottomMargin: -42
                anchors.rightMargin: -32

                onPressed: {
                    imgRightArrow.isCanceled = false
                    parent.source = "qrc:/img/arrow_right_clicked.png"
                }
                onReleased: {
                    if(!imgRightArrow.isCanceled)
                        analogInputModel.goToNextAddr()
                    parent.source = "qrc:/img/arrow_right.png"
                }
                onExited: {
                    imgRightArrow.isCanceled = true
                }
            }
        }

        Label {
            x: 106
            y : 412
            width: 139
            height: 31
            text: qsTr("MODBUS CHANNEL")
            background: Rectangle { color: "#002E4C" }
            font.pixelSize: 14
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            color: "#FFFFFF"
        }

        Label {
            id : modbusChannel
            x: 255
            y: 412
            width: 138
            height: 31
            color: "#FFFFFF"
            text: (analogInputModel.curIndex === 0)?"LOCAL":analogInputModel.curIndex
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: fontSize
            background: Rectangle {
                color: "#7C7C7C"
            }
        }

        ButtonComponent {
            id: rangeMin
            x: 405
            y: 412
            width: 138
            height: 31
            title: {
                if(analogInputModel.inputType === 0)
                    qsTr("4~20 mA")
                else if(analogInputModel.inputType === 1)
                    qsTr("0~100 mA")
                else
                    qsTr("4~20 mA")
            }
            btnEnable: (modbusChannel.text === "LOCAL")?false:true
            anchors.rightMargin: 0
            anchors.leftMargin: 650
            fontSize: 25
            onBtnClicked:
            {
                if(analogInputModel.inputType === 0)
                    analogInputModel.inputType = 1
                else if(analogInputModel.inputType === 1)
                    analogInputModel.inputType = 0
                else
                    analogInputModel.inputType = 0
            }
        }

        ButtonComponent {
            id : btnSave
            x: 592
            y: 407
            width: 100
            height: 40
            title: qsTr("저장")
            anchors.rightMargin: 0
            anchors.leftMargin: 650
            fontSize: 25
            onBtnClicked:
            {
                analogInputModel.saveData();
            }
        }
    } // end of rectangle (body frame)

    Connections {
        target: popupKeyboard
        onPopupKeyboardClosed: {
            var inputValue
            switch (id)
            {
            case 0:
                inputValue = parseFloat(repeater_range_min.itemAt(sub_id).innerTxt)
                analogInputModel.setMin(sub_id, inputValue.toFixed(2))
                repeater_range_min.itemAt(sub_id).innerTxt = inputValue.toFixed(2)  // format to 2 decimal places
                break;
            case 1:
                inputValue = parseFloat(repeater_range_max.itemAt(sub_id).innerTxt)
                analogInputModel.setMax(sub_id, inputValue.toFixed(2))
                repeater_range_max.itemAt(sub_id).innerTxt = inputValue.toFixed(2)  // format to 2 decimal places
                break;
            }
        }
    }
}


