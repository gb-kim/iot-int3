import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
        objectName: "factoryMainDiagram"
        visible: true
        width : GConsts.screenWidth
        height: GConsts.screenHeight
        title : qsTr("")

        property string  prevPage

        property var itemName: factorySettingModel.listItemCode
        property var itemRange: factorySettingModel.listItemMax

        property var isSucc: false

        property int lblSize: 15
        property int valueSize: 20

        Component.onCompleted: {
//            prevPage = stackView.get(stack.StackView.index - 1).objectName
            commonModel.pageName = objectName
            console.log("[onCompleted] page:", commonModel.pageName)

            if(!factorySettingModel.hasItem)
            {
                stack.StackView.view.push(GConsts.SCREEN_FACTORY_SLAVE_DIAGRAM)
                valueCheckTimer.stop()
            }
        }

        Component.onDestruction: {
            commonModel.pageName = prevPage
        }

        Timer{
            id: valueCheckTimer
            running: true
            repeat: true
            interval: 2000

            onTriggered:
            {
                isSucc = true

                for(var i=0;i<8;i++)
                {
                    if((itemName[i] !== "")
                            && ((analogInputModel.value[i].toFixed(2) <= 3.5)
                            || (analogInputModel.value[i].toFixed(2) >= 24)))
                    {
                        isSucc = false
                        break
                    }
                }

                if(isSucc)
                {
                    factorySettingModel.slaveId = 1
                    stack.StackView.view.push(GConsts.SCREEN_FACTORY_SLAVE_DIAGRAM)
                    stop()
                }
            }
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
                source: "../../img/diagram_main.png"
            }

            // ---------------------------------------------------
            Label{
                id:lblItem1
                x: 327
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
                width: 90
                height: 20
                anchors.top: lblItem1.top
                anchors.left: lblItemDesc1.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem1
                    text: lblItem1.text=="" ? "" : analogInputModel.value[0].toFixed(2)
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
                anchors.top: lblItem1.bottom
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
                width: 90
                height: 20
                anchors.top: lblItem2.top
                anchors.left: lblItemDesc2.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem2
                    text: lblItem2.text=="" ? "" : analogInputModel.value[1].toFixed(2)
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
                width: 90
                height: 20
                anchors.top: lblItem3.top
                anchors.left: lblItemDesc3.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem3
                    text: lblItem3.text=="" ? "" : analogInputModel.value[2].toFixed(2)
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
                width: 90
                height: 20
                anchors.top: lblItem4.top
                anchors.left: lblItemDesc4.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem4
                    text: lblItem4.text=="" ? "" : analogInputModel.value[3].toFixed(2)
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
                width: 90
                height: 20
                anchors.top: lblItem5.top
                anchors.left: lblItemDesc5.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem5
                    text: lblItem5.text=="" ? "" : analogInputModel.value[4].toFixed(2)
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
                anchors.left: lblItem6.right
                text: itemRange[5]
                font.pointSize: lblSize
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Rectangle {
                id: rectItem6
                width: 90
                height: 20
                anchors.top: lblItem6.top
                anchors.left: lblItemDesc6.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem6
                    text: lblItem6.text=="" ? "" : analogInputModel.value[5].toFixed(2)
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
                width: 90
                height: 20
                anchors.top: lblItem7.top
                anchors.left: lblItemDesc7.right
                anchors.leftMargin: 27
                color: "transparent"
                Label{
                    anchors.fill: parent
                    id:rectLblItem7
                    text: lblItem7.text=="" ? "" : analogInputModel.value[6].toFixed(2)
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
                    text: lblItem8.text=="" ? "" : analogInputModel.value[7].toFixed(2)
                    font.pointSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    color: "#FFFFFF"
                }
            }

            // ---------------------------------------------------


            MouseArea{
                anchors.fill: parent
                onClicked:
                {
                    if(isSucc)
                    {
                        factorySettingModel.slaveId = 1
                        stack.StackView.view.push(GConsts.SCREEN_FACTORY_SLAVE_DIAGRAM)
                        valueCheckTimer.stop()
                    }
                }
                onPressAndHold:
                {
                    factorySettingModel.slaveId = 1
                    stack.StackView.view.push(GConsts.SCREEN_FACTORY_SLAVE_DIAGRAM)
                    valueCheckTimer.stop()
                }
            }

            // ---------------------------------------------------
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
