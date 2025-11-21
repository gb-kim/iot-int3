import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
        objectName: "factorySlaveDiagram"
        visible: true
        width : GConsts.screenWidth
        height: GConsts.screenHeight
        title : qsTr("FACTORY - Slave")

        property string  prevPage

        property var itemName: factorySettingModel.listItemCode
        property var itemRange: factorySettingModel.listItemMax

        property var isSucc: false
        property var isSkip: false

        property int slaveId: 1
        property int slaveType: factorySettingModel.slaveType  // 0: CT8AI2, 1: CT8AI8, 2: CT12AI4
        property int slaveMaxCnt: factorySettingModel.getValidIdTotalCnt()
        property int slaveCheckCnt: 0

        property int lblSize: 15
        property int valueSize: 20

        Component.onCompleted: {
            commonModel.pageName = objectName
            console.log("[onCompleted] page:", commonModel.pageName)

            slaveId = factorySettingModel.slaveId
            console.log(factorySettingModel.hasItem, slaveId)

            analogInputModel.setCurIndex(slaveId)

            if(!factorySettingModel.hasItem)
            {
                slaveId += 1
                factorySettingModel.slaveId = slaveId
            }
        }

        Component.onDestruction: {
            commonModel.pageName = prevPage
        }

        onSlaveIdChanged: {
            // factorySettingModel.slaveId으로 참조하면 변경사항 제대로 적용 안됨
            // console.log(factorySettingModel.hasItem, factorySettingModel.slaveId)
            console.log(factorySettingModel.hasItem, slaveId)
            analogInputModel.setCurIndex(slaveId)

            // if(factorySettingModel.slaveId > slaveMaxCnt)  // 생략된 ID 번호가 있을 때 오동작 ex)1, 2, 4, 6
            if(slaveCheckCnt >= slaveMaxCnt)
            {
                factoryDiagramPopup.open()
                checkTimer.stop()
            }
            else
            {
                // onSlaveIdChanged 이벤트는
                // factorySettingModel.slaveId에 특정값을 할당할 때 발생하는 Signal을 받아 호출된다
                // 그러나 QT 5.9버전에서는 이벤트 안에 CPU를 오래 점유(Block)하는 while문이 있으면
                // QML 엔진은 다음 이벤트(Signal)를 큐에 쌓을 수밖에 없고,
                // 오래된 QT 버전에서는 Signal-Slot은 재진입 방지가 없어서
                // while문의 slaveId += 1 까지만 진행이 되고
                // if (slaveCheckCnt >= slaveMaxCnt) 아래로는 실행이 되지 않는다
                // 원래 의도대로라면 isSkip 변수도 없어도 되고
                // slaveCheckCnt += 1 라인은 while문 뒤에 오는 구조여야 한다
                // 완전히 해소하려면 while문을 Timer로 구현해야 한다
                if (!isSkip)
                    slaveCheckCnt += 1
                else
                    isSkip = false

                slaveMaxCnt = factorySettingModel.getValidIdTotalCnt()

                while (!factorySettingModel.isValidSlaveId(slaveId))
                {
                    isSkip = true
                    slaveId += 1

                    if (slaveCheckCnt >= slaveMaxCnt)
                    {
                        factoryDiagramPopup.open()
                        checkTimer.stop()
                        break
                    }
                }

                factorySettingModel.slaveId = slaveId
            }
        }

        Timer{
            id:checkTimer
            running: true
            repeat: true
            interval: 1000

            onTriggered:
            {
                isSucc = true

                var portNum = !slaveType ? 10 : 16
                var ctMaxIndex = slaveType==2 ? 12 : 8

                for(var i=0;i<portNum;i++)
                {
                    if(itemName[i] !== "")
                    {
                        var connMinValue = 0.1
                        var connMaxValue = 100

                        if (i >= ctMaxIndex)
                        {
                            connMinValue = 3.5
                            connMaxValue = 24
                        }

                        if (analogInputModel.modbusValue[i].toFixed(2)<=connMinValue || analogInputModel.modbusValue[i].toFixed(2)>=connMaxValue)
                        {
                            isSucc = false
                            break
                        }
                    }
                }

                if(isSucc)
                {
                    if(slaveCheckCnt >= slaveMaxCnt)
                    {
                        factoryDiagramPopup.open()
                        stop()
                    }
                    else
                    {
                        slaveId += 1
                        factorySettingModel.slaveId = slaveId
                    }
                }
            }
        }

        FactoryDiagramPopup{
            id: factoryDiagramPopup
            visible: false
            z : 5
        }

        PopupKeyboard {
            id: popupKeyboard
            visible: false
        }

        Rectangle{
            x:0
            y:0
            width: 800
            height: 480
            color: "#FFFFFF"

            Image {
                id: image
                x: 0
                y: 0
                width: 800
                height: 480
                fillMode: Image.Stretch
                source: {
                    switch (slaveType)
                    {
                    case 0:
                        "qrc:/img/diagram_slave_ct8ai2.png"
                        break
                    case 1:
                        "qrc:/img/diagram_slave_ct8ai8.png"
                        break
                    case 2:
                        "qrc:/img/diagram_slave_ct12ai4.png"
                        break
                    case 3:
                        "qrc:/img/diagram_slave_ai16.png"
                        break
                    }
                }
            }
            // ---------------------------------------------------
            Rectangle{
                x: 420
                y: 24
                width: 30
                height: 22
                color: "transparent"
                Label{
                    id:lblSlaveId
                    anchors.fill: parent
                    text: factorySettingModel.slaveId
                    font.pointSize: 22
                    font.bold: true
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }



            // ---------------------------------------------------
            Label{
                id:lblItem1
                x: 130
                y: 75
                width: 70
                height: 20
                text: getItemName(0)
                font.pointSize: lblSize
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }

            Label{
                id:lblItemDesc1
                width: 70
                height: 20
                anchors.top: lblItem1.top
                anchors.left: lblItem1.right
                text: itemRange[0]
                font.pointSize: lblSize
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }

            Rectangle {
                id: rectItem1
                width:90
                height: 20
                anchors.top: lblItem1.top
                anchors.left: lblItemDesc1.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem1
                    text: lblItem1.text=="" ? "" : analogInputModel.modbusValue[0].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }

            // ---------------------------------------------------

            Label {
                id: lblItem2
                width: 70
                height: 20
                anchors.top: rectItem1.bottom
                anchors.topMargin: 30
                anchors.left: lblItem1.left
                text: getItemName(1)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc2
                width: 70
                height: 20
                anchors.top: lblItem2.top
                anchors.left: lblItem2.right
                text: itemRange[1]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem2
                width:90
                height: 20
                anchors.top: lblItem2.top
                anchors.left: lblItemDesc2.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem2
                    text: lblItem2.text=="" ? "" : analogInputModel.modbusValue[1].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }

            // ---------------------------------------------------
            Label {
                id: lblItem3
                width: 70
                height: 20
                anchors.top: lblItem2.bottom
                anchors.topMargin: 30
                anchors.left: lblItem2.left
                text: getItemName(2)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc3
                width: 70
                height: 20
                anchors.top: lblItem3.top
                anchors.left: lblItem3.right
                text: itemRange[2]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem3
                width:90
                height: 20
                anchors.top: lblItem3.top
                anchors.left: lblItemDesc3.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem3
                    text: lblItem3.text=="" ? "" : analogInputModel.modbusValue[2].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }
            // ---------------------------------------------------
            Label {
                id: lblItem4
                width: 70
                height: 20
                anchors.top: lblItem3.bottom
                anchors.topMargin: 30
                anchors.left: lblItem3.left
                text: getItemName(3)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc4
                width: 70
                height: 20
                anchors.top: lblItem4.top
                anchors.left: lblItem4.right
                text: itemRange[3]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem4
                width:90
                height: 20
                anchors.top: lblItem4.top
                anchors.left: lblItemDesc4.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem4
                    text: lblItem4.text=="" ? "" : analogInputModel.modbusValue[3].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }
            // ---------------------------------------------------

            Label {
                id: lblItem5
                width: 70
                height: 20
                anchors.top: lblItem4.bottom
                anchors.topMargin: 30
                anchors.left: lblItem4.left
                text: getItemName(4)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc5
                width: 70
                height: 20
                anchors.top: lblItem5.top
                anchors.left: lblItem5.right
                text: itemRange[4]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem5
                width:90
                height: 20
                anchors.top: lblItem5.top
                anchors.left: lblItemDesc5.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem5
                    text: lblItem5.text=="" ? "" : analogInputModel.modbusValue[4].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }
            // ---------------------------------------------------

            Label {
                id: lblItem6
                width: 70
                height: 20
                anchors.top: lblItem5.bottom
                anchors.topMargin: 30
                anchors.left: lblItem5.left
                text: getItemName(5)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc6
                width: 70
                height: 20
                anchors.top: lblItem6.top
                anchors.left: lblItem5.right
                text: itemRange[5]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem6
                width:90
                height: 20
                anchors.top: lblItem6.top
                anchors.left: lblItemDesc6.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem6
                    text: lblItem6.text=="" ? "" : analogInputModel.modbusValue[5].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }
            // ---------------------------------------------------
            Label {
                id: lblItem7
                width: 70
                height: 20
                anchors.top: lblItem6.bottom
                anchors.topMargin: 30
                anchors.left: lblItem6.left
                text: getItemName(6)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc7
                width: 70
                height: 20
                anchors.top: lblItem7.top
                anchors.left: lblItem7.right
                text: itemRange[6]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem7
                width:90
                height: 20
                anchors.top: lblItem7.top
                anchors.left: lblItemDesc7.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem7
                    text: lblItem7.text=="" ? "" : analogInputModel.modbusValue[6].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }

            // ---------------------------------------------------

            Label {
                id: lblItem8
                width: 70
                height: 20
                anchors.top: lblItem7.bottom
                anchors.topMargin: 30
                anchors.left: lblItem7.left
                text: getItemName(7)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc8
                width: 70
                height: 20
                anchors.top: lblItem8.top
                anchors.left: lblItem8.right
                text: itemRange[7]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem8
                width: 90
                height: 20
                anchors.top: lblItem8.top
                anchors.left: lblItemDesc8.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem8
                    text: lblItem8.text=="" ? "" : analogInputModel.modbusValue[7].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }
            // ---------------------------------------------------

            Label {
                id: lblItem9
                x: 525
                y: 75
                width: 70
                height: 20
                text: getItemName(8)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc9
                width: 70
                height: 20
                anchors.top: lblItem9.top
                anchors.left: lblItem9.right
                text: itemRange[8]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem9
                width: 90
                height: 20
                anchors.top: lblItem9.top
                anchors.left: lblItemDesc9.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem9
                    text: lblItem9.text=="" ? "" : analogInputModel.modbusValue[8].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }
            // ---------------------------------------------------

            Label {
                id: lblItem10
                width: 70
                height: 20
                anchors.top: lblItem9.bottom
                anchors.topMargin: 30
                anchors.left: lblItem9.left
                text: getItemName(9)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc10
                width: 70
                height: 20
                anchors.top: lblItem10.top
                anchors.left: lblItem10.right
                text: itemRange[9]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem10
                width: 90
                height: 20
                anchors.top: lblItem10.top
                anchors.left: lblItemDesc10.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem10
                    text: lblItem10.text=="" ? "" : analogInputModel.modbusValue[9].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }

            Label {
                id: lblItem11
                width: 70
                height: 20
                anchors.top: lblItem10.bottom
                anchors.topMargin: 30
                anchors.left: lblItem10.left
                text: getItemName(10)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc11
                width: 70
                height: 20
                anchors.top: lblItem11.top
                anchors.left: lblItem11.right
                text: itemRange[10]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem11
                width: 90
                height: 20
                anchors.top: lblItem11.top
                anchors.left: lblItemDesc11.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem11
                    text: lblItem11.text=="" ? "" : analogInputModel.modbusValue[9].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }

            Label {
                id: lblItem12
                width: 70
                height: 20
                anchors.top: lblItem11.bottom
                anchors.topMargin: 30
                anchors.left: lblItem11.left
                text: getItemName(11)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc12
                width: 70
                height: 20
                anchors.top: lblItem12.top
                anchors.left: lblItem12.right
                text: itemRange[11]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem12
                width: 90
                height: 20
                anchors.top: lblItem12.top
                anchors.left: lblItemDesc12.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem12
                    text: lblItem12.text=="" ? "" : analogInputModel.modbusValue[9].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }

            Label {
                id: lblItem13
                width: 70
                height: 20
                anchors.top: lblItem12.bottom
                anchors.topMargin: 30
                anchors.left: lblItem12.left
                text: getItemName(12)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc13
                width: 70
                height: 20
                anchors.top: lblItem13.top
                anchors.left: lblItem13.right
                text: itemRange[12]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem13
                width: 90
                height: 20
                anchors.top: lblItem13.top
                anchors.left: lblItemDesc13.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem13
                    text: lblItem13.text=="" ? "" : analogInputModel.modbusValue[9].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }

            Label {
                id: lblItem14
                width: 70
                height: 20
                anchors.top: lblItem13.bottom
                anchors.topMargin: 30
                anchors.left: lblItem13.left
                text: getItemName(13)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc14
                width: 70
                height: 20
                anchors.top: lblItem14.top
                anchors.left: lblItem14.right
                text: itemRange[13]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem14
                width: 90
                height: 20
                anchors.top: lblItem14.top
                anchors.left: lblItemDesc14.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem14
                    text: lblItem14.text=="" ? "" : analogInputModel.modbusValue[9].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }

            Label {
                id: lblItem15
                width: 70
                height: 20
                anchors.top: lblItem14.bottom
                anchors.topMargin: 30
                anchors.left: lblItem14.left
                text: getItemName(14)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc15
                width: 70
                height: 20
                anchors.top: lblItem15.top
                anchors.left: lblItem15.right
                text: itemRange[14]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem15
                width: 90
                height: 20
                anchors.top: lblItem15.top
                anchors.left: lblItemDesc15.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem15
                    text: lblItem15.text=="" ? "" : analogInputModel.modbusValue[9].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }

            Label {
                id: lblItem16
                width: 70
                height: 20
                anchors.top: lblItem15.bottom
                anchors.topMargin: 30
                anchors.left: lblItem15.left
                text: getItemName(15)
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Label {
                id: lblItemDesc16
                width: 70
                height: 20
                anchors.top: lblItem16.top
                anchors.left: lblItem16.right
                text: itemRange[15]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem16
                width: 90
                height: 20
                anchors.top: lblItem16.top
                anchors.left: lblItemDesc16.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem16
                    text: lblItem16.text=="" ? "" : analogInputModel.modbusValue[9].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }
            // ---------------------------------------------------
            MouseArea{
                anchors.fill: parent
                onClicked: {
                    if(isSucc)
                    {
                        slaveId += 1
                        factorySettingModel.slaveId = slaveId
                    }
                }
                onPressAndHold:
                {
                    slaveId += 1
                    factorySettingModel.slaveId = slaveId
                }
            }
        }
        function getItemName(idx)
        {
            var ret =""
            if(itemName[idx] === "A" || itemName[idx] === "a"
                || itemName[idx] === "b" || itemName[idx] === "c"
                || itemName[idx] === "e" || itemName[idx] === "f")
                ret = "전류계"
            else if(itemName[idx] === "D" || itemName[idx] === "d")
                ret = "차압계"
            else if(itemName[idx] === "T" || itemName[idx] === "t")
                ret = "온도계"
            else if(itemName[idx] === "H" || itemName[idx] === "h")
                ret = "pH계"

            return ret
        }
}
