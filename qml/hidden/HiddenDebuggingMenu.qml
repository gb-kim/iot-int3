import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "HiddenDebuggingMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("Debugging Mode")

    property string  prevPage

    property var versionList: ""

    Component.onCompleted: {
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)

        if(hiddenInitModel.loadVersion()){
            versionList = hiddenInitModel.versions
        }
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
            width:564
            height:50
            title : (hiddenInitModel.debuggingPort===1)?qsTr("ETH1 ON"):qsTr("ETH1 OFF")
            btnNormalColor: (hiddenInitModel.debuggingPort===1)?"#002E4C":"#BDBDBD"
            fontSize: 20
            onBtnClicked: {
                if (hiddenInitModel.debuggingPort === 1)
                    hiddenInitModel.debuggingPort = 0
                else
                    hiddenInitModel.debuggingPort = 1
            }
        }

        ButtonComponent{
            x:118
            y:205
            width:564
            height:50
            title : (hiddenInitModel.debuggingPort===2)?qsTr("ETH2 ON"):qsTr("ETH2 OFF")
            btnNormalColor: (hiddenInitModel.debuggingPort===2)?"#002E4C":"#BDBDBD"
//            btnPressedColor: "#A4CDDD"
            fontSize: 20
            onBtnClicked: {
                if (hiddenInitModel.debuggingPort === 2)
                    hiddenInitModel.debuggingPort = 0
                else
                    hiddenInitModel.debuggingPort = 2
            }
        }
    }

    footer: Footer{}
}
