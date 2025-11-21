import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Item {
    id : delhistoryData
    x:0
    y:0
    width: 800
    height: 30

    property var datetime:"230831/00:00:00"
    property var direction:"RX"
    property var context:"TDAH4086973965739027 34957096783475903746907394679"
    Rectangle
    {
        id: bgColor
        x:0
        y:0
        width: parent.width
        height: parent.height

        Rectangle
        {
            x:10
            y:0
            width: 194
            height: 30
            color: {
                "#EAEAEA"
            }
            z:6

            Label {
                id: lblDateTime
                x:0
                y:0
                width: 194
                height: 30
                text: datetime
                font.pointSize: 15
                color: "#002E4C"
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:206
            y:0
            width: 71
            height: 30
            color: {
                "#EAEAEA"
            }
            z:6

            Label {
                id: lblDirection
                x:0
                y:0
                width: 71
                height: 30
                text: direction
                font.pointSize: 15
                color: "#002E4C"
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:279
            y:0
            width: 511
            height: 30
            color: {
                "#EAEAEA"
            }
            z:6

            Label {
                id: lblContext
                x: 65
                y: 0
                width: 376
                height: 30
                text: context
                font.pointSize: 15
                color: "#002E4C"
                elide: Text.ElideRight
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignLeft
            }

        }
        MouseArea{
            anchors.fill: bgColor
            onClicked: {
                historyDetailPopup.context = context
                historyDetailPopup.open()
            }
        }
    }
}
