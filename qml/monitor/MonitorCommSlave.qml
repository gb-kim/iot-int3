import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "commSlaveView"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("SLAVE 통신 이력")

    property string prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    Connections
    {
        target: monitorCommModel
        onSigRecvSlaveData:{
            listViewCommModel.insert(0, {'datetime':datetime, 'channel':channel, 'context':data})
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
//            listViewCommModel.insert(0, {'datetime':"23/08/31 00:00:00", 'channel':"1", 'context':"TDAH4903758938475 4937934679346748936793476934680"})
//            listViewCommModel.insert(0, {'datetime':"23/08/31 00:00:00", 'channel':"2", 'context':"TDAH4903758938475 4937934679346748936793476934680"})
//            listViewCommModel.insert(0, {'datetime':"23/08/31 00:00:00", 'channel':"3", 'context':"TDAH4903758938475 4937934679346748936793476934680"})
//            listViewCommModel.insert(0, {'datetime':"23/08/31 00:00:00", 'channel':"4", 'context':"TDAH4903758938475 4937934679346748936793476934680"})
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

                onClicked: {
                    stack.StackView.view.push(GConsts.SCREEN_MONITOR_COMM)
                    isSelected = false
                }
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
                width: 65
                anchors.right: parent.right
                anchors.rightMargin: 60
                lblText: "SLAVE"
                isSelected: true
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
                font.pointSize: 16
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:210
            y: 60
            width: 580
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
            height: 325
            spacing: 4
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
                    height: 61

                    Rectangle
                    {
                        x:10
                        y:0
                        width: 194
                        height: 61
                        color: {
                            "#EAEAEA"
                        }

                        Label {
                            id: lblDateTime
                            x:0
                            y:0
                            width: 194
                            height: 61
                            text: datetime
                            font.pointSize: 12
                            color: "#002E4C"
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    Rectangle
                    {
                        x:210
                        y:0
                        width: 580
                        height: 61
                        color: {
                            "#EAEAEA"
                        }

                        Label {
                            id: lblContext
                            // x: 65
                            // y: 0
                            width: 376
                            height: 61
                            anchors.left: parent.left
                            anchors.leftMargin: 20
                            text: context
                            font.pointSize: 12
                            color: "#002E4C"
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignLeft
                        }
                    }

                    MouseArea{
                        anchors.fill: bgColor
                        onClicked: {
                            historyDetailPopup.context = lblContext.text.replace(new RegExp("\\|", "g"), "\n")
                            historyDetailPopup.open()
                        }
                    }
                }
        }
    }

    footer: Footer{}
}
