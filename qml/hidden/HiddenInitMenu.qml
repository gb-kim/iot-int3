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

        // ----------------------------------------------------------------------------------
        ButtonComponent{
            x:118
            y:100
            width:564
            height:50
            title : qsTr("전체 초기화")
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.initData("ALL");
            }
        }

        ButtonComponent{
            x:118
            y:174
            width:564
            height:50
            title : qsTr("설정 초기화")
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.initData("SETTING");
            }
        }

        ButtonComponent{
            x:118
            y:248
            width:564
            height:50
            title : qsTr("저장 데이터 초기화")
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.initData("DATA");
            }
        }
    }

    footer: Footer{}
}
