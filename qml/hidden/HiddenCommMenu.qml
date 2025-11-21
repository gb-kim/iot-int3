import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "HiddenLogMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("로그 저장")

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)

        if (commonModel.scanUSB()) {
            btnSave.btnEnable = true
        }
        else
            btnSave.btnEnable = false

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
            id: btnSave
            x:118
            y:100
            width:564
            height:50
            title : qsTr("저장")
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.initData("SAVE");
            }
        }

        ButtonComponent{
            x:118
            y:205
            width:564
            height:50
            title : qsTr("삭제")
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.initData("DELETE");
            }
        }

        ButtonComponent{
            x:118
            y:298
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
