import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "HiddenPowerMeterMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("POWER METER 설정")

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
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

        // ----------------------------------------------------------------------------------
        ButtonComponent{
            x:118
            y:100
            width:220
            height:50
            title : qsTr("ENABLE")  //  [GIMAC-1000]
            enabled: !hiddenInitModel.powermeterStatus()
            btnNormalColor: !hiddenInitModel.powermeterStatus()?"#002E4C":"#BDBDBD"
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.changePowermeterStatus(true);
            }
        }

        ButtonComponent{
            x:468
            y:100
            width:220
            height:50
            title : qsTr("DISABLE") //  [GIMAC-1000]
            enabled: hiddenInitModel.powermeterStatus()
            btnNormalColor: hiddenInitModel.powermeterStatus()?"#002E4C":"#BDBDBD"
//            btnPressedColor: "#A4CDDD"
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.changePowermeterStatus(false);
            }
        }
    }

    footer: Footer{}
}
