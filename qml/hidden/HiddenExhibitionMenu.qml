import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../settings/popup"

Page {
    id: stack
    objectName: "HiddenExhibitionMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("전시회 모드 설정")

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

    ConfirmPopup {
        id: confirmPopup

        onSigIsOk: {
            switch (confirmPopup.identifier)
            {
            case 0: // 일반 모드
                hiddenInitModel.setExhibitionMode(false);
                break;
            case 1: // 전시회 모드
                hiddenInitModel.setExhibitionMode(true);
                break;
            }
        }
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
            title : qsTr("일반 모드")
            fontSize: 20
            onBtnClicked: {
                confirmPopup.identifier = 0
                confirmPopup.what = qsTr("전시회 모드를 일반모드로")
                confirmPopup.how = qsTr("변경")
                confirmPopup.open()
            }
        }

        ButtonComponent{
            x:118
            y:174
            width:564
            height:50
            title : qsTr("전시회 모드")
            fontSize: 20
            onBtnClicked: {
                confirmPopup.identifier = 1
                confirmPopup.what = qsTr("전시회 모드로")
                confirmPopup.how = qsTr("변경")
                confirmPopup.open()
            }
        }
    }

    footer: Footer{}
}
