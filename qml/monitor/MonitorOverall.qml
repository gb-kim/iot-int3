import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "overallMulti"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("실시간 내역")

    property var stackCount: overallModel.stackCount
    property var stackData: overallModel.stackData
    property var totalItemCount: overallModel.itemTotalCount
    property var curStackIndex: 0
    property var curStackItemCount: totalItemCount
    property var itemData
    property bool viewAll: true
    property var totalItemDataLen: 0
    property var curShowItemIndex: 0
    property var remainCount: 6

    property int itemShowMaxCnt: 6

    Component.onCompleted: {
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        itemData = overallModel.getItemDataAll()

        if(viewAll)
            curStackItemCount = totalItemCount
        else
            curStackItemCount = overallModel.getItemCount(curStackIndex)

        itemRepeater.model = (curStackItemCount>itemShowMaxCnt)?itemShowMaxCnt:curStackItemCount

        indicatorRepeater.model = parseInt((curStackItemCount / itemShowMaxCnt) + getRemain())
        
        vpnPopupTimer.start()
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
            {
                vpnAlertPopup.open()
                vpnPopupTimer.stop()
            }
            else
                vpnPopupTimer.start()
        }
    }


    Timer
    {
        id:timer
        interval: 5000;
        running: true;
        repeat: true

        property bool stopView: false

        onTriggered: {
            // Data change
            if(viewAll)
            {
                itemData = overallModel.getItemDataAll()
                curStackItemCount = totalItemCount
            }
            else
            {
                itemData = overallModel.itemData
                curStackItemCount = overallModel.getItemCount(curStackIndex)
            }

            var remainItemCount = curStackItemCount<6 ? curStackItemCount : 6

            // Panel change
            if (!stopView)
            {
                if(((curShowItemIndex * itemShowMaxCnt) + itemShowMaxCnt) > curStackItemCount)
                {
                    curShowItemIndex = 0
                }
                else
                {
                    if (curStackItemCount > 6)
                    {
                        remainItemCount = curStackItemCount - ((curShowItemIndex * itemShowMaxCnt) +  itemShowMaxCnt)
                        curShowItemIndex += 1
                    }

                    if (remainItemCount > 6)
                        remainItemCount = 6
                    else if (remainItemCount == 0)
                    {
                        remainItemCount = curStackItemCount<6 ? curStackItemCount : 6
                        curShowItemIndex = 0
                    }
                }

                itemRepeater.model = (curStackItemCount>remainItemCount)?remainItemCount:curStackItemCount
                indicatorRepeater.model = parseInt((curStackItemCount / itemShowMaxCnt) + getRemain())
            }

        }
    }

    header: Header{}

    BodyFrame {
        TitleFrame {
            id: titleFrame
            subject: title
            backBtn: false
            closeBtn: false

            TitleButton{
                id: rectStackAll
                anchors.left: parent.left
                anchors.leftMargin: 15
                isSelected : true
                visible: (stackCount >= 1)?true:false
                lblText: "ALL"

                onClicked: {
                    timer.stopView = false
                    timer.restart()
                    overallModel.getItemDataAll()
                    rectStack1.isSelected = false
                    rectStack2.isSelected = false
                    rectStack3.isSelected = false
                    rectStack4.isSelected = false
                    viewAll = true
                    curShowItemIndex = 0

                    itemData = overallModel.getItemDataAll()
                    curStackItemCount = totalItemCount
                    indicatorRepeater.model = parseInt((curStackItemCount / itemShowMaxCnt) + getRemain())
                    itemRepeater.model = (curStackItemCount>itemShowMaxCnt)?itemShowMaxCnt:curStackItemCount
                }
            }

            TitleButton{
                id: rectStack1
                anchors.left: rectStackAll.right
                anchors.leftMargin: 10
                visible: (stackCount >= 1)?true:false
                lblText: overallModel.getStackCode(0)

                onClicked: {
                    timer.stopView = true
                    timer.restart()
                    // timer.running = false
                    overallModel.getStackCode(0)
                    rectStackAll.isSelected = false
                    rectStack2.isSelected = false
                    rectStack3.isSelected = false
                    rectStack4.isSelected = false
                    viewAll = false
                    curStackIndex = 0
                    curShowItemIndex = 0

                    itemData = overallModel.itemData
                    curStackItemCount = overallModel.getItemCount(curStackIndex)
                    indicatorRepeater.model = parseInt((curStackItemCount / itemShowMaxCnt) + getRemain())
                    itemRepeater.model = (curStackItemCount>itemShowMaxCnt)?itemShowMaxCnt:curStackItemCount
                }
            }

            TitleButton{
                id: rectStack2
                anchors.left: rectStack1.right
                anchors.leftMargin: 10
                visible: (stackCount >= 2)?true:false
                lblText: overallModel.getStackCode(1)

                onClicked: {
                    timer.stopView = true
                    timer.restart()
                    // timer.running = false
                    overallModel.getStackCode(1)
                    rectStackAll.isSelected = false
                    rectStack1.isSelected = false
                    rectStack3.isSelected = false
                    rectStack4.isSelected = false
                    viewAll = false
                    curStackIndex = 1
                    curShowItemIndex = 0

                    itemData = overallModel.itemData
                    curStackItemCount = overallModel.getItemCount(curStackIndex)
                    indicatorRepeater.model = parseInt((curStackItemCount / itemShowMaxCnt) + getRemain())
                    itemRepeater.model = (curStackItemCount>itemShowMaxCnt)?itemShowMaxCnt:curStackItemCount
                }
            }

            TitleButton{
                id: rectStack3
                anchors.left: rectStack2.right
                anchors.leftMargin: 10
                visible: (stackCount >= 3)?true:false
                lblText: overallModel.getStackCode(2)

                onClicked: {
                    timer.stopView = true
                    timer.restart()
                    // timer.running = false
                    overallModel.getStackCode(2)
                    rectStackAll.isSelected = false
                    rectStack1.isSelected = false
                    rectStack2.isSelected = false
                    rectStack4.isSelected = false
                    viewAll = false
                    curStackIndex = 2
                    curShowItemIndex = 0

                    itemData = overallModel.itemData
                    curStackItemCount = overallModel.getItemCount(curStackIndex)
                    indicatorRepeater.model = parseInt((curStackItemCount / itemShowMaxCnt) + getRemain())
                    itemRepeater.model = (curStackItemCount>itemShowMaxCnt)?itemShowMaxCnt:curStackItemCount
                }
            }

            TitleButton{
                id: rectStack4
                anchors.left: rectStack3.right
                anchors.leftMargin: 10
                visible: (stackCount >= 4)?true:false
                lblText: overallModel.getStackCode(3)

                onClicked: {
                    timer.stopView = true
                    timer.restart()
                    // timer.running = false
                    overallModel.getStackCode(3)
                    rectStackAll.isSelected = false
                    rectStack1.isSelected = false
                    rectStack2.isSelected = false
                    rectStack3.isSelected = false
                    viewAll = false
                    curStackIndex = 3
                    curShowItemIndex = 0

                    itemData = overallModel.itemData
                    curStackItemCount = overallModel.getItemCount(curStackIndex)
                    indicatorRepeater.model = parseInt((curStackItemCount / itemShowMaxCnt) + getRemain())
                    itemRepeater.model = (curStackItemCount>itemShowMaxCnt)?itemShowMaxCnt:curStackItemCount
                }
            }

            TitleButton{
                id: lblDiffpressure
                anchors.right: lblAnalog.left
                anchors.rightMargin: 10
                width: 80
                lblSize:12
                isSelected : (overallModel.useDpDecPoint === 1)?true:false
                lblText: "차압 소수점"
                visible: (overallModel.viewType === 1)?true:false

                onClicked: {
                    if(overallModel.useDpDecPoint === 1)
                    {
                        overallModel.useDpDecPoint = 0
                        this.isSelected = false
                    }
                    else
                    {
                        overallModel.useDpDecPoint = 1
                        this.isSelected = true
                    }
                }
            }

            TitleButton{
                id: lblAnalog
                anchors.right: lblConversion.left
                anchors.rightMargin: 10
                width: 80
                isSelected : (overallModel.viewType === 0)?true:false
                lblText: "입력값"

                onClicked: {
                    overallModel.viewType = 0
                    lblConversion.isSelected = false
                }
            }

            TitleButton{
                id: lblConversion
                anchors.right: parent.right
                anchors.rightMargin: 15
                width: 80
                isSelected : (overallModel.viewType === 1)?true:false
                lblText: "환산값"

                onClicked: {
                    overallModel.viewType = 1
                    lblAnalog.isSelected = false
                }
            }
        }

        Rectangle {
            id: contentFrame
            color: "#FFFFFF"
            width: stack.contentItem.width - 20
            height: 295
            anchors.top: titleFrame.bottom
            anchors.topMargin: 5
            anchors.horizontalCenter: parent.horizontalCenter

            Grid{
                id : grid
                rows: 2
                columns: 3
                spacing: 15
                rowSpacing : 10
                width: parent.width
                height: parent.height

                Repeater
                {
                    id :itemRepeater
                    model: 6

                    OverallItemDetail {
                        id: overallItem
                        width: 250
                        height: 145;

                        property int i: index + (itemShowMaxCnt * curShowItemIndex)

                        item: {
                            if ( curShowItemIndex == indicatorRepeater.count - 1)
                            {
                                if (i <= curStackItemCount)
                                    itemData[i]
                                else
                                    undefined
                            }
                            else
                                itemData[i]
                        }
                    }
                }
            }
        }

        Rectangle{
            id: indicatorFrame
            color: "transparent"
            width: parent.width
            height: 40
            z: 10
            anchors.top: contentFrame.bottom
            anchors.topMargin: 15
            anchors.horizontalCenter: parent.horizontalCenter
            
            Image{
                id: viewPrev
                source: "../../img/indicator_left.png"
                visible: true
                anchors.right: indicator.left
                anchors.rightMargin: 20
                anchors.verticalCenter: parent.verticalCenter
                MouseArea{
                    x: -20
                    y: -17
                    width: 55
                    height: 45
                    
                    onPressed: {
                        viewPrev.source = "../../img/indicator_left_clicked.png"
                    }
                    onReleased: {
                        var remainItemCount = 6

                        viewPrev.source = "../../img/indicator_left.png"

                        if(viewAll)
                        {
                            timer.restart()
                            itemData = overallModel.getItemDataAll()
                            curStackItemCount = totalItemCount
                        }
                        else
                        {
                            itemData = overallModel.itemData
                            curStackItemCount = overallModel.getItemCount(curStackIndex)
                        }

                        var remain = curStackItemCount % itemShowMaxCnt
                        
                        if (curShowItemIndex > 0)
                            curShowItemIndex--
                        else
                        {
                            if(indicatorRepeater.count > 1)
                            {
                                curShowItemIndex = indicatorRepeater.count - 1
                                remainItemCount = remain ? remain : 6
                            }
                        }
                        
                        itemRepeater.model = (curStackItemCount>remainItemCount)?remainItemCount:curStackItemCount
                    }
                }
            }

            Row{
                id: indicator
                anchors.centerIn: parent
                spacing: 10
                width: implicitWidth
                height: implicitHeight
                Repeater{
                    id: indicatorRepeater
                    model: viewAll ? totalItemCoun/itemShowMaxCnt : (overallModel.getItemCount(curStackIndex)/itemShowMaxCnt)

                    delegate: Image{
                        source: curShowItemIndex==index ? "../../img/indicator_current.png" : "../../img/indicator_default.png"
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }
            }


            Image{
                id: viewNext
                source: "../../img/indicator_right.png"
                visible: true
                anchors.left: indicator.right
                anchors.leftMargin: 20
                anchors.verticalCenter: parent.verticalCenter
                MouseArea{
                    x: -20
                    y: -17
                    width: 55
                    height: 45

                    onPressed: {
                        viewNext.source = "../../img/indicator_right_clicked.png"
                    }
                    onReleased: {
                        var remainItemCount = 6

                        viewNext.source = "../../img/indicator_right.png"

                        if(viewAll)
                        {
                            timer.restart()
                            itemData = overallModel.getItemDataAll()
                            curStackItemCount = totalItemCount
                        }
                        else
                        {
                            itemData = overallModel.itemData
                            curStackItemCount = overallModel.getItemCount(curStackIndex)
                        }

                        var remain = curStackItemCount % itemShowMaxCnt
                        if (curShowItemIndex < indicatorRepeater.count - 1)
                        {
                            curShowItemIndex = curShowItemIndex + 1
                            if (curShowItemIndex == indicatorRepeater.count - 1)
                                remainItemCount = remain ? remain : 6
                        }
                        else
                            curShowItemIndex = 0

                        itemRepeater.model = (curStackItemCount>remainItemCount)?remainItemCount:curStackItemCount
                    }
                }
            }
        }
    }

    footer: Footer{}

    // function checkAbnormal() 
    // {
    //     for (var i=0; i<itemRepeater.count; i++)
    //     {
    //         var itemIndex = i + (itemShowMaxCnt * curShowItemIndex)
    //         if ( curShowItemIndex == indicatorRepeater.count - 1)
    //         {
    //             if (itemIndex <= curStackItemCount)
    //                 itemRepeater.itemAt(i).item = itemData[itemIndex]
    //             else
    //                 itemRepeater.itemAt(i).item = undefined
    //         }
    //         else
    //             itemRepeater.itemAt(i).item = itemData[itemIndex]
    //     }
    // }

    // function refreshAbnormal() 
    // {
    //     for (var i=0; i<itemRepeater.count; i++)
    //     {
    //         itemRepeater.itemAt(i).item = itemData[i + (itemShowMaxCnt * curShowItemIndex)]
    //     }
    // }

    function getRemain()
    {
        remainCount = curStackItemCount % itemShowMaxCnt
        
        if (remainCount)
            return 1
        else
            return 0
    }
}
