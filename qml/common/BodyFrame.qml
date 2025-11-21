import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "."
import "../common/GlobalConsts.js" as GConsts

Rectangle {
    width: GConsts.screenWidth
    height: GConsts.screenHeight - GConsts.headerHeight - GConsts.footerHeight
    color: "#FFFFFF"

    MouseArea {
        anchors.fill: parent

        onPressAndHold: {
            captureModel.startScreenCapture(1)
            console.log("Capture OK")
        }
    }
}
