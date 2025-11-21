import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

Item {

    property string title: ""

    property int fontSize : 15
    property bool fontBold : false

    property string btnPressedColor: "#A4CDDD"
    property string btnNormalColor: "#002E4C"

    property string normalTxtColor: "#FFFFFF"
    property string pressedTxtColor: "#002E4C"

    property bool btnEnable: true

    signal btnClicked()
    signal btnRelease()
    signal btnPressedAndHold()

    Button {
        id: btn
        width: parent.width
        height: parent.height
        text: title
        font.pointSize: fontSize
        font.bold: fontBold
        enabled: btnEnable

        contentItem: Text {
            text: btn.text
            fontSizeMode: Text.Fit
            font: btn.font
            color: btn.down ? pressedTxtColor : normalTxtColor
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        background: Rectangle {
            opacity: 1
//            border.width: 1
            radius: 2
            color:
                if(btnEnable)
                    btn.down ? btnPressedColor : btnNormalColor
                else
                    "#BDBDBD"
        }

        onClicked: {
            btnClicked();
        }

        onReleased: {
            btnRelease();
        }

        onPressAndHold:
        {
            btnPressedAndHold();
        }
    }
}
