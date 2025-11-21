import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../../common/GlobalConsts.js" as GConsts
import "../../common"

PopupFrame {
    id : facPopup

    property var ctxId

    Rectangle {
        width: 360
        height: 295
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter
        color: "#FFFFFF"
        radius: 15

        Rectangle {
            id: rectTitle
            width: parent.width
            height: 40
            anchors.top: parent.top
            anchors.topMargin: 5
            anchors.horizontalCenter: parent.horizontalCenter
            radius: 15

            Label {
                width: parent.width
                height: parent.height
                color: "#002E4C"
                text: qsTr("시설 선택")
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
            id : btnDischarge
            width: 340
            height: 70
            anchors.top: rectTitle.bottom
            anchors.topMargin: 5
            anchors.horizontalCenter: parent.horizontalCenter
            title: qsTr("배출시설")
            fontSize: 25
            onBtnClicked:
            {
                ctxId.title = qsTr("배출시설")
                itemSettingModel.facType = 0
                facType = 0
                facPopup.visible = false
            }
        }

        ButtonComponent {
            id: btnPrevention
            width: 340
            height: 70
            anchors.top: btnDischarge.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            title: qsTr("방지시설")
            fontSize: 25
            onBtnClicked:
            {
                ctxId.title = qsTr("방지시설")
                itemSettingModel.facType = 1
                facType = 1
                facPopup.visible = false
            }
        }

        ButtonComponent {
            id: btnVentilation
            width: 340
            height: 70
            anchors.top: btnPrevention.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            title: qsTr("송풍시설")
            fontSize: 25
            onBtnClicked:
            {
                ctxId.title = qsTr("송풍시설")
                itemSettingModel.facType = 2
                facType = 2
                facPopup.visible = false
            }
        }
    }
}
