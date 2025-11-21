import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "HiddenMonitoring"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("모니터링 설정")

    property string  prevPage

    Component.onCompleted: {
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        var mode = hiddenInitModel.getMonitoringType()
        if(mode === 1)
            radioModbus.checked = true
        else if(mode === 2)
            radioXgate.checked = true
        else
            radioNotUse.checked = true
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    header: Header{}

    BodyFrame {
        z:3

        TitleFrame {
            id: titleFrame
            subject: title
        }

        RadioButton {
            id: radioModbus
            x: 138
            y: 85
            width: 475
            height: 57
            text: qsTr("MODBUS TCP")
            font.pointSize: 20
        }

        RadioButton {
            id: radioXgate
            x: 138
            y: 148
            width: 475
            height: 57
            text: qsTr("XGATE MONITORING SYSTEM")
            font.pointSize: 20
        }

        RadioButton {
            id: radioNotUse
            x: 138
            y: 211
            width: 475
            height: 57
            text: qsTr("NOT USE")
            font.pointSize: 20
        }

        ButtonComponent{
            x:324
            y:298
            width:152
            height:50
            title : qsTr("적용")
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.setMonitoringType(0);

                if(radioModbus.checked === true)
                    hiddenInitModel.setMonitoringType(1);
                else if(radioXgate.checked === true)
                    hiddenInitModel.setMonitoringType(2);
            }
        }

        // ----------------------------------------------------------------------------------
    }

    footer: Footer{}
}
