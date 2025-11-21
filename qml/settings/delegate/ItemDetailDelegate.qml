import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../../common/GlobalConsts.js" as GConsts
import "../../common"

Item {
    id : itemDetailDelegate
    width: parent.width
    height: 30
    anchors.left: parent.left
    anchors.leftMargin: 10

    property var subject:""
    property var code:""

    property var chkBox: false
    property var chkState: false
    property var firstColumWidth: 371
    property var secondColumWidth: 160
    property var lblBackgroundColor: "#2f2f2f"

    signal sigPressed
    signal sigClicked
    signal sigPressdAndHold
    signal sigRelease

    signal sigCheckBoxClicked(int idx, int value)

    Rectangle{
        id:ctx
        width: parent.width
        height: parent.height

        color: "#00000000"

        CheckBox {
            id: checkBox
            x: 0
            y: 0
            width: 59
            height: 50
            font.pointSize: 24
            visible: chkBox
            background: Rectangle {
                color: lblBackgroundColor
            }

            checked: chkState
            Rectangle{
                x: 58
                y: 0
                width: 465
                height: 50
                color: lblBackgroundColor
                Text{
                    width: parent.width
                    height: parent.height
                    text: subject!==undefined ? subject : ""
                    font.pointSize: 25
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignLeft
                    color: "white"
                }
            }
        }

        Label {
            id: lblFirst
            width: firstColumWidth
            height: parent.height
            anchors.left: parent.left
            color: "#FFFFFF"
            text: subject!==undefined ? subject : ""
            background: Rectangle {
                id:lblFirstBg
                color: "#002E4C"
            }
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.pixelSize: 20
            wrapMode: Label.WordWrap
            visible: !chkBox
        }

        Label {
            id: lblSecond
            width: secondColumWidth
            height: parent.height
            anchors.left: lblFirst.right
            color: "#002E4C"
            text: code!==undefined ? code : ""
            background: Rectangle {
                id: lblSecondBg
                color: "#EAEAEA"
            }
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.pixelSize: 20
            visible: !chkBox
        }

        MouseArea{
            anchors.fill: parent
            onPressed: {
                lblFirstBg.color = "#006EAC"
                lblSecondBg.color = "#BEBEBE"
            }

            onClicked: {
                if(chkBox)
                {
                    chkState = !chkState
                    sigCheckBoxClicked(index, chkState)
                }
                else
                    sigClicked()
            }
            onPressAndHold: {
                sigPressdAndHold()
            }

            onReleased: {
                lblFirstBg.color = "#002E4C"
                lblSecondBg.color = "#EAEAEA"
                sigRelease()
            }

            onCanceled: {
                lblFirstBg.color = "#002E4C"
                lblSecondBg.color = "#EAEAEA"
            }
        }
    }
}

/*##^##
Designer {
    D{i:2;anchors_height:40;anchors_width:521;anchors_x:8;anchors_y:5}
}
##^##*/
