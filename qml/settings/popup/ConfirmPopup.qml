import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../../common/GlobalConsts.js" as GConsts
import "../../common"

PopupFrame {
    id : confirmPopup

    property int identifier: 0
    property var what: ""
    property var how: ""
    property int popupWidth: 400

    property bool isNotice: false

    signal sigIsOk
    signal sigIsCanceled

    Rectangle {
        width: popupWidth
        height: 220
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter
        color: "#FFFFFF"
        radius: 15

        Rectangle {
            id: rectTitle
            width: parent.width
            height: 30
            anchors.top: parent.top
            anchors.topMargin: 5
            anchors.horizontalCenter: parent.horizontalCenter
            radius: 15

            Label {
                width: parent.width
                height: parent.height
                color: "#002E4C"
                text: qsTr("알림")
                background: Rectangle {
                    color: "#FFFFFF"
                    radius: 15
                }
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 20
            }
        }

        Rectangle {
            id: rectContent
            width: parent.width - 100
            height: 80
            anchors.top: rectTitle.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            radius: 15

            Label {
                width: parent.width
                height: parent.height
                color: "#002E4C"
                text: {
                    if (!isNotice)
                        what + "\n" + how + qsTr("하시겠습니까?") // 1줄에 25자
                    else
                        what
                }
                wrapMode: Text.WordWrap  // 자동 줄바꿈
                background: Rectangle {
                    color: "#FFFFFF"
                    radius: 15
                }
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 25
            }
        }

        ButtonComponent {
            id : btnYes
            width: 180
            height: 50
            anchors.left: parent.left
            anchors.leftMargin: 15
            anchors.top: rectContent.bottom
            anchors.topMargin: 20
            title: qsTr("예")
            fontSize: 25
            visible: !isNotice
            onBtnClicked:
            {
                sigIsOk()
                confirmPopup.close()
            }
        }

        ButtonComponent {
            id: btnNo
            width: 180
            height: 50
            anchors.right: parent.right
            anchors.rightMargin: 15
            anchors.top: rectContent.bottom
            anchors.topMargin: 20
            title: qsTr("아니요")
            fontSize: 25
            visible: !isNotice
            onBtnClicked:
            {
                sigIsCanceled()
                confirmPopup.close()
            }
        }

        ButtonComponent {
            id : btnOk
            width: 180
            height: 50
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: rectContent.bottom
            anchors.topMargin: 20
            title: qsTr("확인")
            fontSize: 25
            visible: isNotice
            onBtnClicked:
            {
                sigIsOk()
                confirmPopup.close()
            }
        }
    }
}
