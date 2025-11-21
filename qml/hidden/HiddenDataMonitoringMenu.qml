import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "hiddenDataMonitoringMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("입력 데이터 확인")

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

    PopupKeyboard {
        id: popupKeyboard
        visible: false
    }

    property int fontSize: 17

    header: Header{}

    BodyFrame {
        z:3

        TitleFrame {
            id: titleFrame
            subject: title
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
                    height: 25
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
            y: 105
            spacing: 5
            Repeater {
                model: 8
                Label {
                    width: 139
                    height: 25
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
            y: 105
            spacing: 5
            Repeater {
                id: repeater_range_min
                model: 8
                TextFieldComponent {
                    id: range_min
                    width: 139
                    height: 25
                    innerTxt: min[index].toFixed(2)
                    font.pixelSize: fontSize
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    
                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_id = range_min
                        popupKeyboard.context_txt = qsTr("") //range_min.text
                        popupKeyboard.item_id = 0
                        popupKeyboard.item_sub_id = index
                    }
                    // }
//                    onTextChanged:
//                    {
//                        analogInputModel.setMin(index, range_min.text)
//                    }
                }
            }
        }

        Column {
            x: 404
            y: 105
            spacing: 5
            Repeater {
                id: repeater_range_max
                model: 8
                TextFieldComponent {
                    id: range_max
                    width: 139
                    height: 25
                    innerTxt: max[index].toFixed(2)
                    font.pixelSize: fontSize
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_id = range_max
                        popupKeyboard.context_txt = qsTr("") //range_max.text
                        popupKeyboard.item_id = 1
                        popupKeyboard.item_sub_id = index
                    }
//                    onTextChanged:
//                    {
//                        analogInputModel.setMax(index, range_max.text)
//                    }
                }
            }
        }

        Column {
            x: 553
            y: 105
            spacing: 5
            Repeater {
                id: repeater_input_value
                model: 8
                TextFieldComponent {
                    id: input_value
                    width: 139
                    height: 25
                    innerTxt: analogInputModel.value[index].toFixed(2)

                    background: Rectangle{
                        color: analogInputModel.value[index] < 4.0 ? "#FF0000" : "#EAEAEA"
                    }
                    txtColor: analogInputModel.value[index] < 4.0 ? "#FFFFFF" : "#002E4C"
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
        Label {
            x: 106
            y: 345
            width: 139
            height: 25
            color: "#FFFFFF"
            text: "RTD"
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: fontSize
            background: Rectangle {
                color: "#002E4C"
            }
        }

        Label {
            x: 255
            y: 345
            width: 139
            height: 25
            text: analogInputModel.rdtValue
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: fontSize
            background: Rectangle {
                color:
                {
                    if(analogInputModel.rdtValue > 100 || analogInputModel.rdtValue < -50)
                        "#FF0000"
                    else
                        "#EAEAEA"
                }
            }
            color: {
                if(analogInputModel.rdtValue > 100 || analogInputModel.rdtValue < -50)
                    "#FFFFFF"
                else
                    "#002E4C"
            }
        }

        Label {
            x: 404
            y : 345
            width: 139
            height: 25
            text: qsTr("MODBUS")
            background: Rectangle { color: "#002E4C" }
            font.pixelSize: fontSize
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            color: "#FFFFFF"
        }

        Label {
            x: 553
            y: 345
            width: 139
            height: 25
            color: "#002E4C"
            text: analogInputModel.addr
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: fontSize
            background: Rectangle {
                color: "#EAEAEA"
            }
        }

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
            visible: (analogInputModel.curIndex === 3)?false:true
            z: 5
            source: "qrc:/img/arrow_right.png"

            property bool isCanceled: false

            MouseArea {
                x: -10
                y: -40
                width: 80
                height: 80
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
    } // end of rectangle (body frame)

    footer: Footer{}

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
