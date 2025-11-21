import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../settings/popup"

Page {
    id: stack
    objectName: "analogSetting"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : isMainBoard ? qsTr("아날로그 설정") : qsTr("슬레이브 설정")

    property string  prevPage
    property var ofst: analogInputModel.offset
    property int fontSize: 20
    property int slaveType: analogInputModel.slaveType

    property bool is10Port: (slaveType === 0)
    property bool isMainBoard: (analogInputModel.curIndex === 0)

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        analogInputModel.loadConfig()
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
        analogInputModel.resetIndex()
    }

    Connections{
        target: analogInputModel
        onCurIndexChanged:
        {
            if (isMainBoard)
            {
                for(var i=0;i<8;i++)
                {
                    repeaterData1.itemAt(i).ofstTxt = ofst[i].toFixed(2)
                }
            }
            else
            {
                for(var i=0;i<8;i++)
                {
                    repeaterData1.itemAt(i).ofstTxt = ofst[i].toFixed(2)
                    if(is10Port === false)
                        repeaterData2.itemAt(i).ofstTxt = ofst[i+8].toFixed(2)
                }
            }
        }
    }

    PopupKeyboard {
        id: popupKeyboard
        visible: false
    }

    ConfirmPopup {
        id: confirmPopup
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
            anchors.horizontalCenter: parent.horizontalCenter
            width: 550
            height: 275
            
            Rectangle {
                id: rectTitle
                width: parent.width
                height: 23
                anchors.top: parent.top
                anchors.left: parent.left

                Row {
                    id: rowTitle
                    width: parent.width
                    height: parent.height
                    spacing: 10
                    Repeater {
                        model: {
                            if (isMainBoard)
                                ["Port", "Value", "Offset"]
                            else
                            {
                                if (is10Port)
                                    ["Port", "Value", "Offset"]
                                else
                                    ["Port", "Value", "Offset", "Port", "Value", "Offset"]
                            }
                        }
                        Label {
                            width: {
                                if (isMainBoard)
                                    index==0 ? 110 : 210
                                else
                                {
                                    if (is10Port)
                                        index==0 ? 110 : 210
                                    else
                                        modelData=="Port" ? 72 : 89
                                }
                            }
                            height: parent.height
                            text: modelData
                            background: Rectangle { color: "#002E4C" }
                            font.pixelSize: fontSize
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            color: "#FFFFFF"
                        }
                    }
                }
            }

            Column {
                id: columnData1
                width: !is10Port ? 270 : parent.width  // isMainBoard ? parent.width : is10Port ? 270 : parent.width
                height: parent.height
                anchors.top: rectTitle.bottom
                anchors.topMargin: 5
                anchors.left: parent.left
                spacing: 5

                Repeater {
                    id: repeaterData1
                    model: isMainBoard ? 8 : is10Port ? 10 : 8

                    delegate: Item{
                        width: parent.width
                        height: isMainBoard ? 30 : is10Port ? 23 : 30
                        property var portNum: {
                            if (isMainBoard)
                                index + 1
                            else
                            {
                                if (!slaveType) index  // CT-8, AI-2
                                else index + 1  // (CT-8, AI-8), (CT-12, AI-4), (AI-16)
                            }
                        }
                        property var portTxt: {
                            // (Main: AI-8), (AI-16)
                            if (isMainBoard || slaveType == 3)
                                "AI-" + portNum.toString()
                            else
                            {
                                if (index < 8)
                                    "CT-" + portNum.toString()
                                else if (index == 8)
                                    "Rtd(mA)-" + portNum.toString()
                                else if (index == 9)
                                    "CT(mA)-" + portNum.toString()
                            }
                        }

                        property var ofstTxt: (ofst[index]===undefined) ? 0.00 : ofst[index].toFixed(2)

                        property var valueTxt: {
                            if (isMainBoard)
                                analogInputModel.value[index].toFixed(2)
                            else
                                analogInputModel.modbusValue[index].toFixed(2)
                        }

                        Rectangle {
                            width: (isMainBoard|is10Port) ? 110 : 72
                            height: parent.height
                            anchors.left: parent.left
                            color: getLblColor(index)

                            Label {
                                width: parent.width
                                height: parent.height
                                text: repeaterData1.itemAt(index).portTxt
                                font.pointSize: 18
                                verticalAlignment: Text.AlignVCenter
                                horizontalAlignment: Text.AlignHCenter
                                color: "#FFFFFF"
                            }
                        }

                        Rectangle {
                            x: (isMainBoard|is10Port) ? 120 : 82
                            width: (isMainBoard|is10Port) ? 210 : 89
                            height: parent.height
                            color: "#EAEAEA"

                            Label {
                                width: parent.width
                                height: parent.height
                                text: repeaterData1.itemAt(index).valueTxt
                                font.pointSize: 20
                                verticalAlignment: Text.AlignVCenter
                                horizontalAlignment: Text.AlignHCenter
                                color: "#002E4C"
                            }
                        }

                        TextFieldComponent {
                            x: (isMainBoard|is10Port) ? 340 : 181
                            width: (isMainBoard|is10Port) ? 210 : 89
                            height: parent.height
                            innerTxt: repeaterData1.itemAt(index).ofstTxt
//                            visible: (isMainBoard|is10Port) ? true : false

                            onClicked: {
                                popupKeyboard.open()
                                popupKeyboard.isAnalogSetting = true
                                popupKeyboard.analogSettingContext = parent
                                popupKeyboard.context_id = this
                                popupKeyboard.context_txt = qsTr("")
                                popupKeyboard.item_id = 1
                                popupKeyboard.item_sub_id = index
                                popupKeyboard.type = 2
                            }
                        }

                    }
                }
            }

            Column {
                id: columnData2
                width: 270
                height: parent.height
                anchors.top: rectTitle.bottom
                anchors.topMargin: 5
                anchors.left: columnData1.right
                anchors.leftMargin: 10
                visible: (isMainBoard|is10Port) ? false : true
                spacing: 5

                Repeater {
                    id: repeaterData2
                    model: 8

                    delegate: Item {
                        width: parent.width
                        height: 30

                        property var realIndex: index + 8
                        property var portNum: {
                            switch (slaveType)
                            {
                            case 2:  // (CT-12, AI-4)
                                if (index < 4)
                                    index + 9
                                else
                                    index - 3
                                break;
                            case 3:  // (AI-16)
                                index + 9
                                break;
                            default:  // (CT-8, AI-8), (CT-8, AI-2)
                                index + 1
                                break;
                            }
                        }
                        property var portTxt: {
                            switch (slaveType)
                            {
                            case 2:  // CT-12, AI-4
                                if (index < 4)
                                    "CT-" + portNum.toString()
                                else
                                    "AI-" + portNum.toString()
                                break;
                            default:  // (CT-8, AI-8), (CT-8, AI-2), (AI-16)
                                "AI-" + portNum.toString()
                                break;
                            }
                        }

                        property var valueTxt: analogInputModel.modbusValue[realIndex].toFixed(2)

                        property var ofstTxt: (ofst[index]===undefined) ? 0.00 : ofst[index].toFixed(2)

                        Rectangle {
                            width: 72
                            height: parent.height
                            anchors.left: parent.left
                            color: getLblColor(realIndex)

                            Label {
                                width: parent.width
                                height: parent.height
                                text: repeaterData2.itemAt(index).portTxt
                                font.pointSize: 20
                                verticalAlignment: Text.AlignVCenter
                                horizontalAlignment: Text.AlignHCenter
                                color: "#FFFFFF"
                            }
                        }

                        Rectangle {
                            x: 82
                            width: 89
                            height: parent.height
                            color: "#EAEAEA"

                            Label {
                                width: parent.width
                                height: parent.height
                                text: repeaterData2.itemAt(index).valueTxt
                                font.pointSize: 20
                                verticalAlignment: Text.AlignVCenter
                                horizontalAlignment: Text.AlignHCenter
                                color: "#002E4C"
                            }
                        }

                        TextFieldComponent {
                            x: 181
                            width: 89
                            height: parent.height
                            innerTxt: repeaterData2.itemAt(index).ofstTxt
//                            visible: (isMainBoard|is10Port) ? true : false

                            onClicked: {
                                popupKeyboard.open()
                                popupKeyboard.isAnalogSetting = true
                                popupKeyboard.analogSettingContext = parent
                                popupKeyboard.context_id = this
                                popupKeyboard.context_txt = qsTr("")
                                popupKeyboard.item_id = 1
                                popupKeyboard.item_sub_id = index
                                popupKeyboard.type = 2
                            }
                        }
                    }
                }
            }

            Rectangle {
                id: rectModbus
                width: parent.width
                height: 23
                anchors.top: columnData1.bottom
                anchors.topMargin: 5
                anchors.left: parent.left

                Label {
                    id: lblModbus
                    width: isMainBoard ? 250 : 120
                    height: parent.height
                    anchors.left: parent.left
                    text: qsTr("MODBUS Addr")
                    background: Rectangle { color: "#002E4C" }
                    font.pixelSize: fontSize
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }

                Label {
                    id : modbusChannel
                    width: isMainBoard ? 290 : is10Port ? 130 : 140
                    height: parent.height
                    anchors.left: lblModbus.right
                    anchors.leftMargin: 10
                    color: "#002E4C"
                    text: isMainBoard ? "MAIN" : analogInputModel.curIndex
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: fontSize
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                }

                Label {
                    id: lblSlaveType
                    width: 120
                    height: parent.height
                    anchors.left: modbusChannel.right
                    anchors.leftMargin: 10
                    visible: isMainBoard ? false : true
                    text: qsTr("Type")
                    background: Rectangle { color: "#002E4C" }
                    font.pixelSize: fontSize
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }

                Rectangle{
                    id: btnRangeType
                    width: is10Port ? 150 : 140
                    height: parent.height
                    anchors.left: lblSlaveType.right
                    anchors.leftMargin: 10
                    visible: isMainBoard ? false : true
                    color: isSelected ? "#002E4C" : "#EAEAEA"

                    property bool isSelected: false
                    property bool isCanceled: false

                    Label {
                        id: lblRangeType
                        anchors.fill: parent
                        text: {
                            switch (slaveType)
                            {
                            case 0:  // CT-8, AI-2
                                qsTr("CT-8 / AI-2")
                                break;
                            case 1:  // CT-8, AI-8
                                qsTr("CT-8 / AI-8")
                                break;
                            case 2:  // CT-12, AI-4
                                qsTr("CT-12 / AI-4")
                                break;
                            case 3:  // AI-16
                                qsTr("AI-16")
                                break;
                            }
                        }

                        font.pointSize: 20
                        color: btnRangeType.isSelected ? "#FFFFFF" : "#002E4C"
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                    }

                    MouseArea
                    {
                        anchors.fill: parent

                        onPressed: {
                            btnRangeType.isCanceled = false
                            btnRangeType.isSelected = true
                        }

                        onReleased: {
                            btnRangeType.isSelected = false
                        }

                        onExited: {
                            btnRangeType.isCanceled = true
                        }

                        onClicked: {
                            if (!btnRangeType.isCanceled)
                            {
                                analogInputModel.slaveType = (analogInputModel.slaveType + 1) % 4  // slave type total count: 4
                            }
                        }
                    }
                }
            }
        }

        // ------------------------------------------------------------
        Image {
            id: imgLeftArrow
            anchors.left: parent.left
            anchors.leftMargin: 70
            anchors.verticalCenter: parent.verticalCenter
            visible: isMainBoard ? false : true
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
            anchors.right: parent.right
            anchors.rightMargin: 70
            anchors.verticalCenter: parent.verticalCenter
            visible: (analogInputModel.curIndex === 10)?false:true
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

        // ------------------------------------------------------------
        ButtonComponent {
            id : btnSave
            width: 80
            height: 75
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 27
            anchors.left: contentFrame.right
            anchors.leftMargin: 15
            title: qsTr("설정\n저장")//isMainBoard ? qsTr("설정\n저장") : qsTr("Type\n저장")
            btnNormalColor: "#EAEAEA"
            normalTxtColor: "#002E4C"
            btnPressedColor: "#002E4C"
            pressedTxtColor: "#FFFFFF"
            fontSize: 20
            onBtnClicked:
            {
//                if (isMainBoard)
                setAnalogValue()
                
                analogInputModel.saveData();
                confirmPopup.isNotice = true
                confirmPopup.what = qsTr("설정이 저장되었습니다.")
                confirmPopup.open()
            }
        }
    } // end of rectangle (body frame)

    footer: Footer{}

//---------- Before
    // Connections {
    //     target: popupKeyboard
    //     onPopupKeyboardClosed: {
    //         var inputValue
    //         switch (id)
    //         {
    //         case 0:
    //             inputValue = parseFloat(listView.contentItem.children[sub_id].minTxt)
    //             analogInputModel.setMin(sub_id, inputValue.toFixed(2))
    //             listView.contentItem.children[sub_id].minTxt = inputValue.toFixed(2)  // format to 2 decimal places
    //             break;
    //         case 1:
    //             inputValue = parseFloat(listView.contentItem.children[sub_id].maxTxt)
    //             analogInputModel.setMax(sub_id, inputValue.toFixed(2))
    //             listView.contentItem.children[sub_id].maxTxt = inputValue.toFixed(2)  // format to 2 decimal places
    //             break;
    //         }
    //     }
    // }
//----------

    function setAnalogValue()
    {
        var cnt = 16
        if(isMainBoard)
            cnt = 8
        else if(is10Port)
            cnt = 10

        for(var i=0;i<cnt;i++)
        {
            if(is10Port|isMainBoard)
                analogInputModel.setOffset(i, repeaterData1.itemAt(i).ofstTxt)
            else
            {
                if(i < 8)
                    analogInputModel.setOffset(i, repeaterData1.itemAt(i).ofstTxt)
                else
                    analogInputModel.setOffset(i, repeaterData2.itemAt(i-8).ofstTxt)
            }
        }
    }

    function getLblColor(index)
    {
        // (Main: AI-8), (AI-16)
        if (isMainBoard || slaveType == 3)
            return "#002E4C"

        // (CT-8, AI-2), (CT-8, AI-8)
        if (slaveType < 2)
        {
            if (index < 8)
                return "#006A99"
            else
                return "#002E4C"
        }
        // (CT-12, AI-4)
        else
        {
            if (index < 12)
                return "#006A99"
            else
                return "#002E4C"
        }
    }
}


