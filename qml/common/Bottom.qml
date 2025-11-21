import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "."
import "../common/GlobalConsts.js" as GConsts

Item {
    x:0
    y:0
    width: 800
    height: 29

    Timer {
        id: timer
        repeat: true
        running: true
        interval: 1000  // 50 ms
        onTriggered: {
            lblCurDateTime.text = new Date().toLocaleString(Qt.locale("ko_KR"), "yyyy/MM/dd hh:mm:ss")
        }
    }


    Rectangle
    {
        x:0
        y:0
        width: 800
        height: 29
        color: "#ffffff"//GConsts.bgColor
        z:3

        Label {
            id: lblDXG
            x: 27
            y: 0
            width: 373
            height: 29
            color: "#002F4C"//GConsts.fontColor
            text: "DXG Ltd. "  + "[" + qsTr(systemSettingModel.version)+ "]"
            font.pointSize: 15
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
        }

        Label {
            id: lblCurDateTime
            x: 392
            y: 0
            width: 400
            height: 29
            color: "#002F4C"//GConsts.fontColor
            text: new Date().toLocaleString(Qt.locale("ko_KR"), "yyyy/MM/dd hh:mm:ss")
            font.pointSize: 15
            fontSizeMode: Text.Fit
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
        }
    }

}
