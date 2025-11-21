import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "5minSearch"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("5분 자료 조회")

    property string  prevPage

    property var datetimeData:""
    property var valueData:""
    property var statusData:""
    property var operData:""
    property var prevData:""

    property var itemCodeList:""
    property var itemDescList:""

    Timer{
        running: true
        repeat: true
        interval: 1000 * 60 * 1;    //   1 min
        onTriggered: {
            searchDataModel.readRecentData(1)
        }
    }

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)

        itemCodeList = searchDataModel.itemCodeList
        itemDescList = searchDataModel.itemDescList

        searchDataModel.createCodeList()
        searchDataModel.readRecentData(1)
        datetimeData = searchDataModel.datetimeList
        valueData = searchDataModel.valueData
        statusData = searchDataModel.statusData
        operData = searchDataModel.operData
        prevData = searchDataModel.prevData
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    Connections{
        target: searchDataModel
        onTotalCountChanged:
        {
            datetimeData = searchDataModel.datetimeList
            valueData = searchDataModel.valueData
            statusData = searchDataModel.statusData
            operData = searchDataModel.operData
            prevData = searchDataModel.prevData
        }
    }

    SearchConditionPopup{
        id :searchPopup
        z:11
        visible: false
    }

    header: Header{}

    BodyFrame {
        TitleFrame {
            id: titleFrame
            subject: title

            TitleButton {
                id: btn5Sec
                anchors.left: parent.left
                anchors.leftMargin: 60
                lblText: "5초"

                onClicked: {
                    stack.StackView.view.replace(GConsts.SCREEN_MONITOR_5SEC)
                    isSelected = false
                }
            }

            TitleButton {
                id: btn5Min
                anchors.left: btn5Sec.right
                anchors.leftMargin: 10
                lblText: "5분"
                isSelected: true
            }

            TitleButton {
                id: btn30Min
                anchors.left: btn5Min.right
                anchors.leftMargin: 10
                lblText: "30분"

                onClicked: {
                    stack.StackView.view.replace(GConsts.SCREEN_MONITOR_30MIN)
                    isSelected = false
                }
            }

            TitleButton {
                width: 65
                anchors.right: parent.right
                anchors.rightMargin: 60
                lblText: "검색"

                onClicked: {
                    searchPopup.dataType = 1
                    searchPopup.hourVisible = false
                    searchPopup.open()
                    isSelected = false
                }
            }
        }

        Rectangle
        {
            x:10
            y: 60
            width: 194
            height: 22
            color: "#002E4C"
            z:6

            Label {
                x:0
                y:0
                width: 194
                height: 22
                color: "#FFFFFF"
                text: qsTr("일시")
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:206
            y: 60
            width: 81
            height: 22
            color: "#002E4C"
            z:6

            Label {
                x:0
                y:0
                width: 81
                height: 22
                color: "#FFFFFF"
                text: qsTr("값")
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:289
            y: 60
            width: 140
            height: 22
            color: "#002E4C"
            z:6

            Label {
                x:0
                y:0
                width: 140
                height: 22
                color: "#FFFFFF"
                text: qsTr("자료상태")
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:431
            y: 60
            width: 120
            height: 22
            color: "#002E4C"
            z:6

            Label {
                x:0
                y:0
                width: 120
                height: 22
                color: "#FFFFFF"
                text: qsTr("가동상태")
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:553
            y: 60
            width: 238
            height: 22
            color: "#002E4C"
            z:6

            Label {
                x:0
                y:0
                width: 238
                height: 22
                color: "#FFFFFF"
                text: qsTr("방지시설 정상여부")
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        ListView
        {
            id:listView
            x:0
            y: 86
            width: 800
            height: 310
            spacing: 1
            clip: true

            snapMode: ListView.SnapToItem
            model: searchDataModel.totalCount
            delegate:
                DelegateDetailData
                {
                    datetime : {
                        if (datetimeData[index])
                        {
                            datetimeData[index].slice(2, 8) + " / " +
                            datetimeData[index].slice(8, 10) + ":" +
                            datetimeData[index].slice(10) + ":" +
                            "00"
                        }
                    }
                    value : valueData[index]
                    dataStatus : {
                        if(statusData[index] === "0")   "정상"
                        else if(statusData[index] === "1")  "비정상 범위"
                        else if(statusData[index] === "2")  "통신불량"
                        else if(statusData[index] === "4")  "전원단절"
                        else if(statusData[index] === "8")  "점검중"
                    }
                    operStatus : {
                        if(operData[index] === "0") "미가동"
                        else    "가동"
                    }
                    prevStatus:{
                        if(prevData[index] === "0")         "비정상"
                        else if(prevData[index] === "1")    "정상"
                        else if(prevData[index] === "8")    "비정상 유예(방지중지)"
                        else if(prevData[index] === "9")    "비정상 유예(배출가동)"
                        else                                "해당없음"
                    }
                }
        }
    }

    footer: Footer{}

    function getItemDescToCode(input)
    {
        var itemCode = itemCodeList[itemDescList.indexOf(input)]

        return itemCode
    }

    function getItemCodeToDesc(input)
    {
        return itemDescList[itemCodeList.indexOf(input)]
    }
}
