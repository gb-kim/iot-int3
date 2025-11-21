import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../../common/GlobalConsts.js" as GConsts
import "../../common"

/*##^##
Designer {
    D{i:2;anchors_height:40;anchors_width:521;anchors_x:8;anchors_y:5}
}
##^##*/


Item {
    id : itemRelationshipDelegate
    width: 300
    height: 30

    property var firstColumWidth: 300
    property var secondColumWidth: 160
    property var lblNormalBgColor: "#EAEAEA"
    property var lblAbnormalBgColor: "#7D7D7D"

    signal sigPressed
    signal sigClicked
    signal sigPressdAndHold
    signal sigRelease

    signal sigCheckBoxClicked(int idx, int value)

    Rectangle{
        id:ctx
        x:0
        y:0
        width: parent.width
        height: parent.height
        anchors.horizontalCenter: parent.horizontalCenter

        color: "transparent"

        CheckBox {
            id: checkBox
            x: 0
            y: 0
            width: 59
            height: parent.height
            anchors.left: parent.left
            anchors.leftMargin: 60
            font.pointSize: 24
            visible: chkBox
            background: Rectangle {
                color: "transparent"
            }

            checkable: chkAble
            checked: chkState
        }

        Rectangle{
            id: rectCode
            width: parent.width - 40
            height: parent.height
            anchors.left: checkBox.right
            anchors.leftMargin: 5
            
            color: (chkAble)?lblNormalBgColor:lblAbnormalBgColor
            Text{
                id: txtCode
                width: parent.width
                height: parent.height
                anchors.left: parent.left
                text: subject
                font.pointSize: 20
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                color: (chkAble)?"#002E4C":"#FFFFFF"
            }
        }

        // Not used
        Label {
            id: lblFirst
            x: 0
            y: 0
            width: firstColumWidth
            height: parent.height
            anchors.left: checkBox.right
            anchors.leftMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            color: (chkAble)?"#002E4C":"#FFFFFF"
            text: subject
            background: Rectangle {
                id:lblFirstBg
                color: (chkAble)?lblNormalBgColor:lblAbnormalBgColor
            }
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.pixelSize: 20
            wrapMode: Label.WordWrap
            visible: !chkBox
        }

//        Label {
//            x: lblFirst.width + 2
//            y: 0
//            width: secondColumWidth
//            height: parent.height
//            color: "white"
//            text: code
//            background: Rectangle {
//                color: lblNormalBgColor
//            }
//            horizontalAlignment: Text.AlignHCenter
//            verticalAlignment: Text.AlignVCenter
//            font.pixelSize: 20
//            visible: !chkBox
//        }

        MouseArea{
            anchors.fill: parent
            onPressed: {
                if(chkAble)
                {
                    lblNormalBgColor = "#002E4C"
                    txtCode.color = "#FFFFFF"
                }
            }

            onClicked: {
                if(chkAble)
                {
                    if(chkBox)
                    {
                        chkState = !chkState
                        sigCheckBoxClicked(index, chkState)
                    }
                    else
                        sigClicked()
                }
            }
            onPressAndHold: {
                sigPressdAndHold()
            }

            onReleased: {
                if(chkAble)
                {
                    lblNormalBgColor = "#EAEAEA"
                    txtCode.color = "#002E4C"
                    sigRelease()
                }
            }

            onCanceled: {
                if(chkAble)
                {
                    lblNormalBgColor = "#EAEAEA"
                    txtCode.color = "#002E4C"
                }
            }
        }
    }
}
