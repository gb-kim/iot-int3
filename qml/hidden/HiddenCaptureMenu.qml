import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../"
import "../common"
import "../common/GlobalConsts.js" as GConsts

Page {
    id: stack
    objectName: "HiddenCapture"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title: qsTr("CAPTURE")

    property var measureType

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName

        if (commonModel.scanUSB()) {
            btnCapture.btnEnable = true
        }
        else
            btnCapture.btnEnable = false
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    PopupKeyboard {
        id: popupKeyboard
        visible: false
    }

    header: Header{}

    BodyFrame {
        id: bodyFrame
        color: GConsts.bodyframeColor
        z:2

        TitleFrame {
            id: titleFrame
            subject: title
        }

        ButtonComponent {
            id : btnCapture
            x: 8
            y: 8
            width: 150
            height: 50
            title: qsTr("CAPTURE")
            anchors.rightMargin: 0
            anchors.leftMargin: 650
            fontSize: 25
            onBtnClicked:
            {
                captureModel.startAllScreenCapture()
            }
        }
    }

    footer: Footer{}
}
