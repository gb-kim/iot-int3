import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../settings/popup"

Page {
    id: stack
    objectName: "HiddenUpdateMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("업데이트")

    property string  prevPage

    property var versionList: ""

    property var targetVersion: ""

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

    HistoryDetailPopup{
        id:historyDetailPopup
    }

    ConfirmPopup {
        id: confirmPopup

        onSigIsOk: {
            switch (confirmPopup.identifier)
            {
            case 0: // 버전 업데이트
                historyDetailPopup.context = qsTr("적용중...")
                historyDetailPopup.touchEnabled = false
                historyDetailPopup.open()

                hiddenInitModel.setUpdateVersion(targetVersion)
                hiddenInitModel.updateVersion()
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
            anchors.topMargin: 20
            anchors.horizontalCenter: parent.horizontalCenter
            width: 700
            height: 270

            ListView{
                id:listView
                width: parent.width
                height: parent.height
                spacing: 5
                clip: true

                snapMode: ListView.SnapToItem
                model: versionList.length
                delegate:
                    ButtonComponent{
                        width: 500
                        height:50
                        anchors.horizontalCenter: parent.horizontalCenter
                        id: btnUpdate
                        title : versionList[index]
                        fontSize: 20
                        onBtnClicked:
                        {
                            confirmPopup.identifier = 0
                            confirmPopup.what = qsTr("버전을 " + versionList[index] + "로")
                            confirmPopup.how = qsTr("변경")
                            confirmPopup.open()
                            targetVersion = versionList[index]
                        }
                    }
            }
        }
    }

    footer: Footer{}
}
