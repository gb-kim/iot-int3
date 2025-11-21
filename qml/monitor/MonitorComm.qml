import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "commRealtime"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("실시간 통신 이력")

    property string prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
    }

    Component.onDestruction: {
//        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    Connections
    {
        target: monitorCommModel
        onInsertItem:{
            listViewCommModel.insert(0, {'datetime':datetime, 'direction':direction, 'context':data})
            if(listViewCommModel.count > 31)
                listViewCommModel.remove(31, 1);
        }
    }

//    Timer {
//        id: timer
//        repeat: true
//        running: true
//        interval: 1000  // 50 ms
//        onTriggered: {
//            listViewCommModel.insert(0, {'datetime':"230831/00:00:00", 'direction':"TX", 'context':"TDAH4903758938475 4937934679346748936793476934680"})
//            if(listViewCommModel.count > 31)
//                listViewCommModel.remove(31, 1);
//        }
//    }

    HistoryDetailPopup{
        id: historyDetailPopup
        visible: false
        z: 11
    }

    ListModel{
        id: listViewCommModel
    }

    header: Header{}

    BodyFrame {
        z:3

        TitleFrame {
            id: titleFrame
            subject: title

            TitleButton {
                id: btnRealtime
                width: 65
                anchors.left: parent.left
                anchors.leftMargin: 60
                lblText: "실시간"
                isSelected: true
            }

            TitleButton {
                id: btnTotal
                width: 65
                anchors.left: btnRealtime.right
                anchors.leftMargin: 10
                lblText: "전체"
                
                onClicked: {
                    stack.StackView.view.push(GConsts.SCREEN_MONITOR_COMM_HISTORY)
                    isSelected = false
                }
            }

            TitleButton {
                id: btnSlave
                width: 65
                anchors.right: parent.right
                anchors.rightMargin: 60
                lblText: "SLAVE"

                onClicked: {
                    stack.StackView.view.push(GConsts.SCREEN_MONITOR_SLAVE)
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
                font.pointSize: 15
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
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }

        }

        ListView{
            id:listView
            x:0
            y: 86
            width: 800
            height: 310
            spacing: 1
            clip: true

            snapMode: ListView.SnapToItem
            model:listViewCommModel
            delegate:
                Rectangle
                {
                    id: bgColor
                    x:0
                    y:0
                    width: 780
                    height: 30

                    Rectangle
                    {
                        x:10
                        y:0
                        width: 194
                        height: 30
                        color: {
                            if(direction === "RX" || direction === "TX")
                                "#EAEAEA"
                            else
                                "#FF0000"
                        }

                        Label {
                            id: lblDateTime
                            x:0
                            y:0
                            width: 194
                            height: 30
                            text: datetime
                            font.pointSize: 15
                            color: {
                                if(direction === "RX" || direction === "TX")
                                    "#002E4C"
                                else
                                    "#FFFFFF"
                            }
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    Rectangle
                    {
                        x:206
                        y:0
                        width: 71
                        height: 30
                        color: {
                            if(direction === "RX" || direction === "TX")
                                "#EAEAEA"
                            else
                                "#FF0000"
                        }
                        Label {
                            id: lblDirection
                            x:0
                            y:0
                            width: 71
                            height: 30
                            text: direction
                            font.pointSize: 15
                            color: {
                                if(direction === "RX" || direction === "TX")
                                    "#002E4C"
                                else
                                    "#FFFFFF"
                            }
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }


                    Rectangle
                    {
                        x:279
                        y:0
                        width: 511
                        height: 30
                        color: {
                            if(direction === "RX" || direction === "TX")
                                "#EAEAEA"
                            else
                                "#FF0000"
                        }

                        Label {
                            id: lblContext
                            x: 65
                            y: 0
                            width: 376
                            height: 30
                            text: context
                            font.pointSize: 15
                            color: {
                                if(direction === "RX" || direction === "TX")
                                    "#002E4C"
                                else
                                    "#FFFFFF"
                            }
                            elide: Text.ElideRight
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignLeft
                        }
                    }

                    MouseArea{
                        anchors.fill: bgColor
                        onClicked: {
                            historyDetailPopup.context = lblContext.text
                            historyDetailPopup.open()
                        }
                    }
                }
        }
    }

    footer: Footer{}
}
