import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "."
import "../common/GlobalConsts.js" as GConsts
// import "../common"

Item {
    id: titleFrame
    width: parent.width
    height: GConsts.titleframeHeight
    anchors.top: parent.top
    anchors.topMargin: 5
    z: 10

    property bool backBtn: true
    property bool closeBtn: true
    property var backBtnLink: ""

    property var subject: ""
    
    property var isPressed: false
    property bool isCanceled: false

    Rectangle
    {
        width: parent.width
        height: parent.height
        color: "#FFFFFF"

        Image {
            id: imgBackward
            anchors.left: parent.left
            anchors.leftMargin: 15
            anchors.verticalCenter: parent.verticalCenter
            source: "qrc:/img/menu_backward.png"
            visible: backBtn

            MouseArea{
                x: -20
                y: -10
                width: 55
                height: 45

                onPressed: {
                    titleFrame.isCanceled = false
                    parent.source = "qrc:/img/menu_backward_clicked.png"
                }
                onReleased: {
                    if(!titleFrame.isCanceled)
                    {
                        commonModel.changePage()
                        stack.StackView.view.pop()
                    }
                    else {
                        parent.source = "qrc:/img/menu_backward.png"
                    }
                }
                onExited: {
                    titleFrame.isCanceled = true
                }
            }
        }

        // --------- txtTitle
        Text {
            id: txtTitle
            anchors.centerIn: parent
            text: qsTr(subject)
            font.pointSize: 20
            fontSizeMode: Text.Fit
            color: "#002E4C"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        // --------- txtTitle outline for bold
        Text {
            anchors.left: txtTitle.left
            anchors.leftMargin: -1
            anchors.top: txtTitle.top
            color: "gray"
            text: txtTitle.text
            font.pointSize: txtTitle.font.pointSize
        }

        // --------- txtTitle overlapping for bold
        Text {
            anchors.left: txtTitle.left
            anchors.top: txtTitle.top
            color: "#002E4C"
            text: txtTitle.text
            font.pointSize: txtTitle.font.pointSize
        }

        Image {
            id: imgClose
            anchors.right: parent.right
            anchors.rightMargin: 15
            anchors.verticalCenter: parent.verticalCenter
            source: "qrc:/img/menu_main.png"
            visible: closeBtn

            MouseArea{
                x: -20
                y: -10
                width: 55
                height: 45

                onPressed: {
                    titleFrame.isCanceled = false
                    parent.source = "qrc:/img/menu_main_clicked.png"
                }
                onReleased: {
                    if(!titleFrame.isCanceled)
                    {
                        console.log("[onDestruction] return page: overallMulti")
                        commonModel.changePage()
                        stack.StackView.view.replace(null, GConsts.SCREEN_MONITOR_OVERALL_MULTI)
                    }
                    else
                    {
                        parent.source = "qrc:/img/menu_main.png"
                    }
                }
                onExited: {
                    titleFrame.isCanceled = true
                }
            }
        }

        MouseArea{
            z: 11
            width: 500
            height: parent.height
            anchors.centerIn: parent

            onPressed: {
                isPressed = true
                hTimer.restart()
            }
            
            onReleased:{ isPressed = false }

            Timer{
                id: hTimer
                repeat: false
                running: true
                interval: 3000
                onTriggered: {
                    if(isPressed)
                        stack.StackView.view.push(GConsts.SCREEN_HIDDEN_MENU)
                }
            }
        }
    }
}
