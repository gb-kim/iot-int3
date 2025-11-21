import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "."
import "../common/GlobalConsts.js" as GConsts

Item {
    width: GConsts.screenWidth
    height: GConsts.headerHeight

    property bool detectUsb: false

    Connections {
        target: commonModel
        
        onPageChanged: {
            lblCurDateTime.text = new Date().toLocaleString(Qt.locale("ko_KR"), "yyyy/MM/dd hh:mm:ss")
        }
    }

    Component.onCompleted: {
        checkUsb()
    }

    Timer {
        id: timer
        repeat: true
        running: true
        interval: 1000  // 50 ms

        onTriggered: {
            // stackView stack이 쌓이면 현재 보여지고 있는 화면만 visible 값이 true가 된다
            if (visible)
            {
                lblCurDateTime.text = new Date().toLocaleString(Qt.locale("ko_KR"), "yyyy/MM/dd hh:mm:ss")
                checkUsb()

                var headerInfo = []

                // 즉각적인 반응에 적합한 방식이 다르다
                // 시간은 막 로딩했을 때 onPageChanged으로 처리하고
                // USB 인식 상태는 미리 공유 받는 방식
                // 추후 추가되는 공유 상태가 있다면 push로 추가
                headerInfo.push(imgUsbNotification.source)
                commonModel.headerInfo = headerInfo
            }
            else
            {
                if (commonModel.headerInfo.length != 0)
                    imgUsbNotification.source = commonModel.headerInfo[0]  // USB Status
            }
        }
    }

    Rectangle
    {
        width: parent.width
        height: parent.height
        color: "#FFFFFF"//GConsts.bgColor

        // ---------  ModelName
        Label {
            id: lblDXG
            anchors.left: parent.left
            anchors.leftMargin: 10
            anchors.bottom: parent.bottom
            color: "#002E4C"
            text: "DXG Ltd. "  + "[" + qsTr(systemSettingModel.version)+ "]"
            font.pointSize: 12
            font.bold: true
            fontSizeMode: Text.Fit
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
        }

        // --------- ModelName outline for bold
        Label {
            anchors.left: lblDXG.left
            anchors.leftMargin: -1
            anchors.bottom: parent.bottom
            color: "gray"
            text: lblDXG.text
            font.pointSize: lblDXG.font.pointSize
        }

        Label {
            anchors.left: lblDXG.left
            anchors.bottom: parent.bottom
            color: "#002E4C"
            text: lblDXG.text
            font.pointSize: lblDXG.font.pointSize
        }

        Image {
            id: imgUsbNotification
            width: 42
            height: 13
            anchors.right: lblCurDateTime.left
            anchors.rightMargin: 10
            anchors.bottom: parent.bottom
            source: ""

            property bool isCanceled: false

            MouseArea {
                x: -10
                y: -10
                width: 55
                height: 28

                onPressed: {
                    imgUsbNotification.isCanceled = false
                }
                onReleased: {
                    if(!imgUsbNotification.isCanceled)
                        stack.StackView.view.push(GConsts.SCREEN_MONITOR_USB)
                }
                onExited: {
                    imgUsbNotification.isCanceled = true
                }
            }
        }
        
        // ---------  CurrentDate
        Label {
            id: lblCurDateTime
            anchors.right: parent.right
            anchors.rightMargin: 10
            anchors.bottom: parent.bottom
            color: "#002E4C"
            text: new Date().toLocaleString(Qt.locale("ko_KR"), "yyyy/MM/dd hh:mm:ss")
            font.pointSize: 12
            font.bold: true
            fontSizeMode: Text.Fit
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
        }

        // --------- CurrentDate outline for bold
        Label {
            anchors.left: lblCurDateTime.left
            anchors.leftMargin: -1
            anchors.bottom: parent.bottom
            color: "gray"
            text: lblCurDateTime.text
            font.pointSize: lblCurDateTime.font.pointSize
        }

        // --------- CurrentDate overlapping for bold
        Label {
            anchors.left: lblCurDateTime.left
            anchors.bottom: parent.bottom
            color: "#002E4C"
            text: lblCurDateTime.text
            font.pointSize: lblCurDateTime.font.pointSize
        }
    }
    
    function checkUsb()
    {
        switch (commonModel.detectingUSB())
        {
        case 0:
            imgUsbNotification.source = ""
            break;
        case 1:
            imgUsbNotification.source = "qrc:/img/usb_notification.png"
            break;
        case 2:
            imgUsbNotification.source = "qrc:/img/usb_notification.png"
            break;
        }
    }
}
