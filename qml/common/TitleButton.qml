import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

Item{
    id: titleButton
    width: 40
    height: 40
    anchors.verticalCenter: parent.verticalCenter
    z:10

    property bool isSelected: false
    property bool isCanceled: false
    property bool curState: false

    property string lblText: ""
    property int lblSize: 15
    property alias lblColor: buttonLabel.color
    property alias bgColor: buttonBackground.color

    signal clicked

    Rectangle{
        id: buttonBackground
        width: parent.width
        height: parent.height
        radius: 8
        color: isSelected ? "#002E4C" : "#EAEAEA"

        Label {
            id: buttonLabel
            width: parent.width
            height: parent.height
            text: qsTr(lblText)
            color: isSelected ? "#FFFFFF" : "#002E4C"
            font.pointSize: lblSize
            anchors.fill: parent
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
        }

        MouseArea
        {
            anchors.fill: parent

            onPressed: {
                isCanceled = false
                curState = isSelected
                isSelected = true
            }

            onReleased: {
                if(isCanceled)
                {
                    isSelected = curState
                }
            }

            onExited: {
                isCanceled = true
            }

            onClicked: {
                if (isSelected)
                    titleButton.clicked()
            }
        }
    }
}
