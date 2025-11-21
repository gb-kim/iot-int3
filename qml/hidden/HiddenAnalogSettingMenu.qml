import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "HiddenInitMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("초기화 설정")

    property string  prevPage

    Component.onCompleted: {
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

        ButtonComponent{
            x:118
            y:100
            width:564
            height:50
            title : qsTr("OFFSET 설정")
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.setAnalogInputOffset();
            }
        }

        ButtonComponent{
            x:118
            y:174
            width:564
            height:50
            title : qsTr("OFFSET 초기화")
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.initAnalogInputOffset();
            }
        }
    }

    footer: Footer{}
}
