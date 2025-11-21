import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "overallSingle"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("실시간")

    property string  prevPage

    property var stackCount: overallModel.stackCount
    property var stackData: overallModel.stackData
    property var totalItemCount: overallModel.itemTotalCount
    property var curStackIndex: 0
    property var curStackItemCount: 0
    property var itemData
    property var viewStatus: -1
    property var totalItemDataLen: 0
    property var curShowItemIndex: 0

    property int itemShowMaxCnt: 16
    property int itemShowSeperateCnt: 8

    Component.onCompleted: {
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        itemData = overallModel.itemData
        totalItemDataLen = itemData.length
        lblStackCode.text = overallModel.getStackCode(curStackIndex)
        curStackItemCount = overallModel.getItemCount(curStackIndex)
        grid.columns = getGridColumn()
        repeater.model = (curStackItemCount>itemShowMaxCnt)?itemShowMaxCnt:curStackItemCount
        vpnPopupTimer.start()
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    VpnAlertPopup {
        id: vpnAlertPopup
        visible: false
        z:100
    }

    Timer{
        id : vpnPopupTimer
        interval: 1000
        running: !(networkSettingModel.getVpnPopupStatus())
        onTriggered:
        {
            if(networkSettingModel.getShowVpnPopup())
                vpnAlertPopup.visible = true
            else
                vpnPopupTimer.start()
        }
    }


    Timer
    {
        id:timer
        interval: 3000;
        running: true;
        repeat: true
        onTriggered: {
            var remainItemCount = 16
            if(viewStatus === -1)
            {
                if(((curShowItemIndex * itemShowMaxCnt) + itemShowMaxCnt) > totalItemDataLen)
                {
                    curShowItemIndex = 0
                    curStackIndex = 0
                }
                else
                {
                    remainItemCount =  totalItemDataLen - ((curShowItemIndex * itemShowMaxCnt) + itemShowMaxCnt)
                    curShowItemIndex = curShowItemIndex + 1
                    if(remainItemCount === 0)
                    {
                        remainItemCount = 16
                        curShowItemIndex = 0
                    }
                }
            }
            else
            {
                curShowItemIndex = viewStatus

                if(curShowItemIndex == 0)
                    remainItemCount =  16
                else
                {
                    remainItemCount =  totalItemDataLen - (((curShowItemIndex - 1) * itemShowMaxCnt) + itemShowMaxCnt)

                }
            }

            lblStackCode.text = overallModel.getStackCode(curStackIndex)
            curStackItemCount = overallModel.getItemCount(curStackIndex) - (curShowItemIndex * remainItemCount)
            repeater.model = (curStackItemCount>remainItemCount)?remainItemCount:curStackItemCount
            itemData = overallModel.itemData
            totalItemDataLen = itemData.length
            grid.columns = getGridColumn()
        }
    }

    header: Header{}

    Rectangle{
        x:0
        y:0
        width: 800
        height: 480
        color: "#ffffff"

        TitleFrame{
            subject: title
            backBtn: false
        }

        Label {
            x:11
            y:16
            width: 50
            height: 34
            z:10
            color: "#ffffff"
            text: qsTr("ALL")
            font.pointSize: 10
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            background: Rectangle{
                id: lblViewAll
                color: "#002C4F"
            }

            MouseArea
            {
                anchors.fill: parent
                onClicked: {
                    lblViewAll.color = "#002C4F"
                    lblView1.color = "#7D7D7D"
                    lblView2.color = "#7D7D7D"
                    lblView3.color = "#7D7D7D"
                    lblView4.color = "#7D7D7D"
                    viewStatus = -1
                }
            }
        }

        Label {
            x:67
            y:16
            width: 50
            height: 34
            z:10
            color: "#ffffff"
            text: qsTr("1")
            font.pointSize: 10
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            background: Rectangle{
                id: lblView1
                color: "#7D7D7D"
            }
            visible: (stackCount >= 1)?true:false

            MouseArea
            {
                anchors.fill: parent
                onClicked: {
                    lblViewAll.color = "#7D7D7D"
                    lblView1.color = "#002C4F"
                    lblView2.color = "#7D7D7D"
                    lblView3.color = "#7D7D7D"
                    lblView4.color = "#7D7D7D"
                    viewStatus = 0

                    lblStackCode.text = overallModel.getStackCode(curStackIndex)
                    curStackItemCount = overallModel.getItemCount(curStackIndex)
                    repeater.model = (curStackItemCount>itemShowMaxCnt)?itemShowMaxCnt:curStackItemCount
                    itemData = overallModel.itemData
                    totalItemDataLen = itemData.length
                    grid.columns = getGridColumn()
                }
            }
        }

        Label {
            id: channel2
            x:123
            y:16
            width: 50
            height: 34
            z:3
            color: "#ffffff"
            text: qsTr("2")
            font.pointSize: 10
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            background: Rectangle{
                id: lblView2
                color: "#7D7D7D"
            }
            visible: {
                if(totalItemCount > 16)
                    true
                else
                    false
            }

            MouseArea
            {
                anchors.fill: parent
                onClicked: {
                    lblViewAll.color = "#7D7D7D"
                    lblView1.color = "#7D7D7D"
                    lblView2.color = "#002C4F"
                    lblView3.color = "#7D7D7D"
                    lblView4.color = "#7D7D7D"
                    viewStatus = 1

                    var remainItemCount =  totalItemDataLen - (((viewStatus - 1) * itemShowMaxCnt) + itemShowMaxCnt)
                    lblStackCode.text = overallModel.getStackCode(curStackIndex)
                    curStackItemCount = overallModel.getItemCount(curStackIndex)
                    repeater.model = (curStackItemCount>remainItemCount)?remainItemCount:curStackItemCount
                    itemData = overallModel.itemData
                    totalItemDataLen = itemData.length
                    grid.columns = getGridColumn()
                }
            }
        }


        Label {
            id: channel3
            x:179
            y:16
            width: 50
            height: 34
            z:3
            color: "#ffffff"
            text: qsTr("3")
            font.pointSize: 10
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            background: Rectangle{
                id: lblView3
                color: "#7D7D7D"
            }
            visible: {
                if(totalItemCount > 32)
                    true
                else
                    false
            }

            MouseArea
            {
                height: 33
                anchors.fill: parent
                onClicked: {
                    lblViewAll.color = "#7D7D7D"
                    lblView1.color = "#7D7D7D"
                    lblView2.color = "#7D7D7D"
                    lblView3.color = "#002C4F"
                    lblView4.color = "#7D7D7D"
                    viewStatus = 2
//                    curStackIndex = viewStatus

                    lblStackCode.text = overallModel.getStackCode(curStackIndex)
                    curStackItemCount = overallModel.getItemCount(curStackIndex)
                    repeater.model = (curStackItemCount>itemShowMaxCnt)?itemShowMaxCnt:curStackItemCount
                    itemData = overallModel.itemData
                    grid.columns = getGridColumn()
                }
            }
        }

        Label {
            id: channel4
            x:235
            y:16
            width: 50
            height: 34
            z:3
            color: "#ffffff"
            text: qsTr("4")
            font.pointSize: 10
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            background: Rectangle{
                id: lblView4
                color: "#7D7D7D"
            }
            visible: {
                if(totalItemCount > 48)
                    true
                else
                    false
            }

            MouseArea
            {
                anchors.fill: parent
                onClicked: {
                    lblViewAll.color = "#7D7D7D"
                    lblView1.color = "#7D7D7D"
                    lblView2.color = "#7D7D7D"
                    lblView3.color = "#7D7D7D"
                    lblView4.color = "#002C4F"
                    viewStatus = 3
//                    curStackIndex = viewStatus

                    lblStackCode.text = overallModel.getStackCode(curStackIndex)
                    curStackItemCount = overallModel.getItemCount(curStackIndex)
                    repeater.model = (curStackItemCount>itemShowMaxCnt)?itemShowMaxCnt:curStackItemCount
                    itemData = overallModel.itemData
                    grid.columns = getGridColumn()
                }
            }
        }



        Label {
            x:686
            y:16
            width: 50
            height: 34
            z:10
            color: "#ffffff"
            text: qsTr("Analog")
            font.pointSize: 10
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            background: Rectangle{
                color: (overallModel.viewType == 0)?"#002C4F":"#7D7D7D"
            }

            MouseArea
            {
                anchors.fill: parent
                onClicked: {
                    overallModel.viewType = 0
                }
            }
        }


        Label {
            x:742
            y:16
            width: 50
            height: 34
            z:10
            color: "#ffffff"
            text: qsTr("환산값")
            font.pointSize: 10
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
            background: Rectangle{
                color: (overallModel.viewType == 1)?"#002C4F":"#7D7D7D"
            }

            MouseArea
            {
                anchors.fill: parent
                onClicked: {
                    overallModel.viewType = 1
                }
            }
        }


        Rectangle {
            x:0
            y:65
            width : 800
            height : 389
            color: "#FFFFFF"

            Rectangle{
                x:10
                y:0
                width: 780
                height: 22
                color: (curStackIndex%2==0)?"#002F4C":"#275F82"
                Label {
                    id: lblStackCode
                    width: parent.width
                    height: parent.height
                    color: GConsts.fontColor
                    text: overallModel.getStackCode(0)
                    font.pointSize: 16
                    font.bold:true
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            Grid{
                id : grid
                x:10
                y:31
                width: 780
                height: 351
                rows: 4
                columns: getGridColumn()
                spacing: 12
                rowSpacing : 14

                Repeater
                {
                    id :repeater
                    model: (overallModel.getItemCount(curStackIndex)>itemShowMaxCnt)?itemShowMaxCnt:overallModel.getItemCount(curStackIndex)
                    OverallItemDetail {
                        width: getItemWidth();
                        height: 79;
                        bgColor:(curStackIndex%2==0)?"#002F4C":"#275F82";
                        item: {
//                            console.log("index : ", index, index + (16 * curShowItemIndex))
                            itemData[index + (itemShowMaxCnt * curShowItemIndex)]
                        }
                    }
                }
            }
        }

        MouseArea{
            anchors.fill: parent
            onClicked: {
                stack.StackView.view.push(GConsts.SCREEN_MAIN_MENU)
            }
            onPressAndHold:
            {
                captureModel.startScreenCapture(1)
            }
        }
    }



    function getGridColumn()
    {
        var ret = 2
        if(curStackItemCount > itemShowSeperateCnt)
            ret = 4
        return ret
    }

    function getItemCount()
    {
        var ret = 8
        if(curStackItemCount > itemShowSeperateCnt)
            ret = 16
        return ret
    }

    function getItemWidth()
    {
        var ret = 384;
        if(curStackItemCount > itemShowSeperateCnt)
            ret = 186
        return ret
    }

}
