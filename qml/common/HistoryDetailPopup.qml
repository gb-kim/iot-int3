import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../"
import "../common"
import "../common/GlobalConsts.js" as GConsts

PopupFrame {
    id : historyDetailPopup

    property var context:""

    Rectangle{
        x : 59
        y : 59
        width: 682
        height: 363
        color: "#002E4C"
        border.width: 3
        border.color: "#FFFFFF"
        z:4

        Label {
            x: 8
            y: 8
            width: 666
            height: 347
            color: "#002E4C"
            text: context
            background: Rectangle {
                color: "#FFFFFF"
            }
            horizontalAlignment: Text.AlignHCenter
            font.pixelSize: 25
            verticalAlignment: Text.AlignVCenter
            wrapMode: Label.Wrap
        }

    }
}
