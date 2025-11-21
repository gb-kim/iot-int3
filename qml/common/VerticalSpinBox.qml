import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0
import QtCharts 2.0

import "../"
import "../common"
import "../common/GlobalConsts.js" as GConsts

Item {

    property var value:""
    property var max: 9
    property var min: 0

    property var parentId

    Rectangle{
        Button {
            x: 0
            y: 0
            width: 60
            height: 40
            text: qsTr("▲")
            font.pixelSize: 25
            onClicked: {
                value++
                if(value > max)
                    value = min

                parentId.value = value
            }
        }

        Label {
            x: 0
            y: 40
            width: 60
            height: 50
            text: (value === "")?0:value
            font.pixelSize: 25
            horizontalAlignment: Text.AlignHCenter
            background: Rectangle {
                color: "#FFFFFF"
            }
            verticalAlignment: Text.AlignVCenter
        }

        Button {
            x: 0
            y: 90
            width: 60
            height: 40
            text: qsTr("▼")
            font.pixelSize: 25
            onClicked: {
                value--
                if(value < min)
                    value = max
            }
        }
    }

}

/*##^##
Designer {
    D{i:0;autoSize:true;height:480;width:640}
}
##^##*/
