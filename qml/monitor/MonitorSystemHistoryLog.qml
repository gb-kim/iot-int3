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

        monitorSystemLogModel.loadErrData();

        dataCount = monitorSystemLogModel.dataCount
        datetimeList = monitorSystemLogModel.datetimeList
        errDataList = monitorSystemLogModel.errList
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

                onClicked: {
                    stack.StackView.view.push(GConsts.SCREEN_MONITOR_SYSTEM_LOG)
                    isSelected = false
                }
            }

            TitleButton {
                id: btnHistory
                width: 65
                anchors.left: btnRealtime.right
                anchors.leftMargin: 10
                lblText: "내역"
                isSelected: true
            }
        }

        Rectangle
        {
            x:18
            y:15
            width: 102
            height: 36
            color: "#7D7D7D"
            radius: 20
            border.width: 0

                Label {
                    x:0
                    y:0
                    width: 50
                    height: 34
                    color: "#FFFFFF"
                    text: qsTr("실시간")
                    font.pointSize: 10
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }


            Rectangle
            {
                x:50
                y:2
                width: 50
                height: 32
                color: "#002E4C"
                radius: 20
                border.width: 0

                Label {
                    x:0
                    y:2
                    width: 50
                    height: 32
                    color: "#FFFFFF"
                    text: qsTr("내역")
                    font.pointSize: 10
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            MouseArea
            {
                anchors.fill: parent
                onClicked: {
                    stack.StackView.view.replace(GConsts.SCREEN_MONITOR_SYSTEM_LOG)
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
            model:monitorSystemLogModel.dataCount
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
                            text: {
                                if (datetimeList[index])
                                {
                                    datetimeList[index].slice(2, 8) + " / " +
                                    datetimeList[index].slice(8, 10) + ":" +
                                    datetimeList[index].slice(10, 12) + ":" +
                                    datetimeList[index].slice(12)
                                }
                            }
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
                            text: errDataList[index]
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
