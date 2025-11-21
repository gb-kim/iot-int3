import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

PopupFrame {
    id : factoryDiagramPopup

    property var title: qsTr("title")
    property var modelsize: 0
    property var descList
    property var codeList

    property var ctxId

    touchEnabled: false

    Rectangle{
        x:67
        y:47
        width: 678
        height: 386
        color: "black"
        border.color : "white"
        border.width : 2
        z:2

        Label {
            x: 146
            y: 8
            width: 386
            height: 50
            color: "white"
            text: "결선 확인 알림"
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.pixelSize: 25
        }

        Label {
            x: 13
            y: 64
            width: 648
            height: 232
            color: "#2f2f2f"
            text : "결선 확인 완료!!"
            background: Rectangle {
                color: "white"
            }
            font.pixelSize: 50
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
    }

    ButtonComponent {
        id : btnMeasureType
        x: 79
        y: 359
        width: 652
        height: 61
        z:2
        title: qsTr("작업 완료")
        anchors.rightMargin: 0
        anchors.leftMargin: 650
        fontSize: 25
        onBtnClicked:
        {
            networkSettingModel.setVpnPopupStatus(true)
        }
    }
}
