import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "systemLog"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("시스템 로그")

    property string  prevPage
    property int dataCount: 0
    property var datetimeList:""
    property var errDataList:""


    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)

    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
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
                id: btnHistory
                width: 65
                anchors.left: btnRealtime.right
                anchors.leftMargin: 10
                lblText: "내역"
                
                onClicked: {
                    stack.StackView.view.push(GConsts.SCREEN_MONITOR_SYSTEM_HISTORY_LOG)
                    isSelected = false
                }
            }
        }

        Rectangle
        {
            x:10
            y:60
            width: 200
            height: 22
            color: "#002E4C"
            z:6

            Label {
                x:0
                y:0
                width: 200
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
            x:214
            y:60
            width: 576
            height: 22
            color: "#002E4C"
            z:6

            Label {
                x:0
                y:0
                width: 576
                height: 22
                color: "#FFFFFF"
                text: qsTr("시스템 로그")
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
            height: 305
            spacing: 4
            clip: true

            snapMode: ListView.SnapToItem
            model: monitorSystemLogModel.alarmCount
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
                        width: 200
                        height: 30
                        color: {
                            "#FF0000"
                        }

                        Label {
                            id: lblDateTime
                            x:0
                            y:0
                            width: 200
                            height: 30
                            text: monitorSystemLogModel.alarmDate[index]
                            font.pointSize: 20
                            color: "#FFFFFF"
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }

                    Rectangle
                    {
                        x:214
                        y:0
                        width: 576
                        height: 30
                        color: {
                                "#FF0000"
                        }

                        Label {
                            id: lblContext
                            x: 65
                            y: 0
                            width: 376
                            height: 30
                            text: monitorSystemLogModel.alarmName[index]
                            font.pointSize: 20
                            color: "#FFFFFF"
                            elide: Text.ElideRight
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                    }
                }
        }
    }

    footer: Footer{}
}
