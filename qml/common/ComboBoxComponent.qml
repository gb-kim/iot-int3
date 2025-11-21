import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

ComboBox {
    property string indicatorSource: "qrc:/img/indicator_down_navy.png"

    // // 스크린샷 캡쳐 용도
    // popup.closePolicy: Popup.NoAutoClose
    // onFocusChanged: {
    //     if (!focus) {
    //         popup.visible = true  // 포커스를 잃어도 계속 열림
    //     }
    // }
    
    indicator: Rectangle {
        width: 20
        height: 20
        anchors.right: parent.right
        anchors.rightMargin: 5
        anchors.verticalCenter: parent.verticalCenter
        color: "transparent"

        Image {
            anchors.centerIn: parent
            source: indicatorSource
        }
    }
}