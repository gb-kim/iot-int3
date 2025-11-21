import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "history"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("명령 수신 내역")

    property string  prevPage

    property var datetimeData: ""
    property var directionData: ""
    property var contextData: ""

    Component.onCompleted: {
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)

        historyModel.readHistoryData()

        datetimeData = historyModel.datetimeList
        directionData = historyModel.directionList
        contextData = historyModel.ctxList
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    Connections{
        target: historyModel
        onTotalCntChanged:
        {
            datetimeData = historyModel.datetimeList
            directionData = historyModel.directionList
            contextData = historyModel.ctxList
        }
    }

    HistoryDetailPopup{
        id:historyDetailPopup
        visible: false
        z:11
    }

    header: Header{}

    BodyFrame {
        z:3

        TitleFrame {
            id: titleFrame
            subject: title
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
                font.pointSize: 16
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:206
            y: 60
            width: 71
            height: 22
            color: "#002E4C"
            z:6

            Label {
                x:0
                y:0
                width: 71
                height: 22
                color: "#FFFFFF"
                text: qsTr("방향")
                font.pointSize: 16
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:279
            y: 60
            width: 511
            height: 22
            color: "#002E4C"
            z:6

            Label {
                x:0
                y:0
                width: 511
                height: 22
                color: "#FFFFFF"
                text: qsTr("전문")
                font.pointSize: 16
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }

        }

        ListView{
            id:listView
            x:0
            y: 86
            width: 800
            height: 305
            spacing: 4
            clip: true

            snapMode: ListView.SnapToItem
            model: historyModel.totalCnt
            delegate:
                DelegateHIstoryDetail
                {
                    datetime: {
                        if(datetimeData[index])
                        {
                            datetimeData[index].slice(0, 6) + " / " +
                            datetimeData[index].slice(6, 8) + ":" +
                            datetimeData[index].slice(8, 10) + ":" +
                            datetimeData[index].slice(10)
                        }
                    }       
                    direction : directionData[index]
                    context: contextData[index]
//                    datetime:"230831/00:00:00"
//                    direction:"RX"
//                    context:"TDAH4086973965739027 34957096783475903746907394679"
                }
        }
    }

    footer: Footer{}
}
