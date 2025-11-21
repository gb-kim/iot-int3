import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

TextField {
    id: txtField

    property string contextTxt: ""
    property string innerTxt: ""
    property int txtSize: 20
    property int txtLen: lblInnerTxt.text.length
    property string txtColor: isSelected ? "#FFFFFF" : "#002E4C"

    property bool isSelected: false
    property bool isCanceled: false
    property bool curState: false


    text: ""
    background: Rectangle{
        color: isSelected ? "#002E4C" : "#EAEAEA"
    }

    signal textChanged
    signal innerTextChanged
    signal clicked

    onContextTxtChanged: {
        textChanged()
    }

    Label {
        id: lblInnerTxt
        anchors.fill: parent
        text: qsTr(innerTxt)
        font.pointSize: txtSize
        color: txtColor
        verticalAlignment: Text.AlignVCenter
        horizontalAlignment: Text.AlignHCenter

        onTextChanged: {
            innerTextChanged()
        }

        MouseArea
        {
            anchors.fill: parent
            preventStealing: true

            onPressed: {
                isCanceled = false
                curState = isSelected
                isSelected = true
            }

            onReleased: {
                isSelected = curState
            }

            onExited: {
                isCanceled = true
            }

            onClicked: {
                if (!isCanceled)
                    txtField.clicked()
            }
        }
    }

}