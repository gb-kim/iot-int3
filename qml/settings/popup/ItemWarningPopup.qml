import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../../common/GlobalConsts.js" as GConsts
import "../../common"
import "../delegate"

PopupFrame {
    id : itemWarningPopup

    property alias msg: warningMsg.text

    Rectangle{
        x:126
        y:47
        width: 548
        height: 286
        color: "black"
        border.color : "white"
        border.width : 2
        z:2
        Label {
            id: warningMsg
            x: 8
            y: 8
            color: "#2f2f2f"
            text: qsTr("")
            background: Rectangle {
                color: "white"
            }
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.pixelSize: 25
            anchors.fill: parent
            anchors.margins: 8
            wrapMode: Text.WordWrap
        }
    }
}
