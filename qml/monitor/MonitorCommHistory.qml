import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "commHistory"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("전체 통신 이력")

    property string prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
//        titleFrame.subject = title + " ("+ monitorCommModel.getSearchDate() +")"
        monitorCommModel.readCommData(50)
    }

    Component.onDestruction: {
//        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
        monitorCommModel.initLastLine()
    }

    Connections
    {
        target: monitorCommModel
        onAppendItem:{
            listViewCommModel.append({'datetime':datetime, 'direction':direction, 'context':data})
        }
    }

    StackView  {
        onCurrentItemChanged: {
            console.log("Current top view is:", stack.StackView.view.currentItem);
        }
    }

    PopupCommCondition{
        id: popupDate
        visible: false
        z: 11
    }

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
                    isSelected: false
                    lblColor = "#002E4C"
                    bgColor = "#EAEAEA"
                }
            }

            TitleButton {
                id: btnTotal
                width: 65
                anchors.left: btnRealtime.right
                anchors.leftMargin: 10
                lblText: "전체"
                isSelected: true
            }

            TitleButton {
                width: 65
                anchors.left: btnTotal.right
                anchors.leftMargin: 10
                lblText: "검색"

                onClicked: {
                    popupDate.open()
                    isSelected = false
                }
            }

            TitleButton {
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

            onContentYChanged: {
                var crrentListViewIndex = indexAt(1, contentY)
                //                    console.log("onContentYChanged", crrentListViewIndex)
                if(((crrentListViewIndex % 40) === 0) && (crrentListViewIndex !== 0))
                    monitorCommModel.readCommData(crrentListViewIndex + 50)
            }
        }
    }

    footer: Footer{}
}
