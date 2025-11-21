import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../settings/popup"

Page {
    id: stack
    objectName: "HiddenProgramMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("굴뚝 방식 설정")

    property string  prevPage

    Component.onCompleted: {
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    HistoryDetailPopup{
        id:historyDetailPopup
    }

    ConfirmPopup {
        id: confirmPopup

        onSigIsOk: {
            switch (confirmPopup.identifier)
            {
            case 0: // 단일형
                historyDetailPopup.context = qsTr("적용중...")
                historyDetailPopup.touchEnabled = false
                historyDetailPopup.open()
                hiddenInitModel.changePrograme("0");
                break;
            case 1: // 복수형
                historyDetailPopup.context = qsTr("적용중...")
                historyDetailPopup.touchEnabled = false
                historyDetailPopup.open()
                hiddenInitModel.changePrograme("1");
                break;
            case 2: // 교대형
            historyDetailPopup.context = qsTr("적용중...")
                historyDetailPopup.touchEnabled = false
                historyDetailPopup.open()
                hiddenInitModel.changePrograme("2");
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
        
        Rectangle {
            id: contentFrame
            anchors.top: titleFrame.bottom
            anchors.topMargin: 80
            anchors.horizontalCenter: parent.horizontalCenter
            width: 500
            height: 160
            
            ButtonComponent{
                id: btnSingle
                width: parent.width
                height: 50
                anchors.left: parent.left
                anchors.top: parent.top
                title : qsTr("XGATE(단일굴뚝)")
                visible: (hiddenInitModel.getVersionStatus() >= 0) ? true:false
                btnNormalColor: (hiddenInitModel.currentPrograme() == 0) ? "#002E4C":"#BDBDBD"
                fontSize: 20
                onBtnClicked: {
                    confirmPopup.identifier = 0
                    confirmPopup.what = qsTr("굴뚝 방식을 단일형으로")
                    confirmPopup.how = qsTr("변경")
                    confirmPopup.open()
                }
            }

            ButtonComponent{
                id: btnMulti
                width: parent.width
                height: 50
                anchors.left: parent.left
                anchors.top: btnSingle.bottom
                anchors.topMargin: 5
                title : qsTr("XGATE-D04(복수굴뚝)")
                visible: (hiddenInitModel.getVersionStatus() >= 0) ? true:false
                btnNormalColor: (hiddenInitModel.currentPrograme() == 1) ? "#002E4C":"#BDBDBD"
    //            btnPressedColor: "#A4CDDD"
                fontSize: 20
                onBtnClicked: {
                    confirmPopup.identifier = 1
                    confirmPopup.what = qsTr("굴뚝 방식을 복수형으로")
                    confirmPopup.how = qsTr("변경")
                    confirmPopup.open()
                }
            }

            ButtonComponent{
                id: btnAlter
                width: parent.width
                height: 50
                anchors.left: parent.left
                anchors.top: btnMulti.bottom
                anchors.topMargin: 5
                title : qsTr("XGATE-D06(교대운전)")
                visible: (hiddenInitModel.getVersionStatus() >= 1) ? true:false
                btnNormalColor: (hiddenInitModel.currentPrograme() == 2) ? "#002E4C":"#BDBDBD"
    //            btnPressedColor: "#A4CDDD"
                fontSize: 20
                onBtnClicked: {
                    confirmPopup.identifier = 2
                    confirmPopup.what = qsTr("굴뚝 방식을 교대형으로")
                    confirmPopup.how = qsTr("변경")
                    confirmPopup.open()
                }
            }
        }
    }

    footer: Footer{}
}
