import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "."
import "../common/GlobalConsts.js" as GConsts

Popup {
    id: myPopup
    parent: stack
    x: 0
    y: 0
    width: GConsts.screenWidth
    height: GConsts.screenHeight
    modal: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutsideParent

    property var touchEnabled:true

    background: Rectangle { color: "#88000000" }

    signal btnClicked()

    MouseArea {
        anchors.fill: parent

        onClicked: {
            if(touchEnabled)
            {
                btnClicked()
                myPopup.close()
            }
        }

        onPressAndHold: {
            captureModel.startScreenCapture(1)
            console.log("Capture OK")
        }
    }
}
