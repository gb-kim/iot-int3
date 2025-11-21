import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../settings/popup"

Page {
    id: stack
    objectName: "appUpdate"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("GW 재설정")

    property int     maxListCnt: 4
    property var     appNameList
    property var     appPathList
    property string  prevPage

    property var settingTarget

    property var settingNameList
    property int isSuccess: 0
    property bool settingFlag: false

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName

        enableQtVirtualKeyboard = false // we need to use custom input keyboard instead of qt virtual keyboard
        settingNameList = autoSettingModel.getSettingList()
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        enableQtVirtualKeyboard = true  // restore flag to use qt virtual keyboard
    }

    HistoryDetailPopup{
        id:historyDetailPopup
        visible: false
        z:10
    }

    ConfirmPopup {
        id: confirmPopup

        onSigIsOk: {
            switch (confirmPopup.identifier)
            {
            case 0: // 설정 적용
                historyDetailPopup.context = qsTr("적용중...")
                historyDetailPopup.touchEnabled = false
                historyDetailPopup.open()

                settingFlag = true;
                // isSuccess = autoSettingModel.setSettingData(settingTarget)

                break;
            }
            // stack.StackView.view.replace(null, GConsts.SCREEN_MONITOR_OVERALL_MULTI)
        }
    }

    Timer {
        id: confirmTimer
        repeat: true
        running: true
        interval: 1000

        onTriggered: {
            if(settingFlag)
            {
                settingFlag = false;
                isSuccess = autoSettingModel.setSettingData(settingTarget)
            }

            switch(isSuccess)
            {
            case 1:  // JSON 양식 안맞을 때
                isSuccess = 0
                historyDetailPopup.close();
                confirmPopup.identifier = 1
                confirmPopup.isNotice = true
                confirmPopup.what = qsTr("잘못된 양식의\n설정 파일입니다.")
                confirmPopup.open()
                break;
            case 2:  // MODBUS의 Channel, Address 값이 유효하지 않을 때
                isSuccess = 0
                historyDetailPopup.close();
                confirmPopup.identifier = 1
                confirmPopup.isNotice = true
                confirmPopup.what = qsTr("설정 파일에\n잘못된 값이 존재합니다.")
                confirmPopup.open()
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
            id: listViewScrollBar
            width: 1
            height: listView.contentHeight>290? 280 : listView.contentHeight + 10
            anchors.top: titleFrame.bottom
            anchors.topMargin: 30
            anchors.right: parent.right
            anchors.rightMargin: 150
            color: "#525252"
        }

        ListView{
            id:listView
            x:8
            y: 70
            width: 657
            height: {
                if (contentHeight > 290)
                    290
                else
                    contentHeight
            }
            spacing: 50
            model:settingNameList.length
            delegate: Row{
                Rectangle{
                    ButtonComponent{
                        id:btn
                        x : 200
                        width:400
                        height:40
                        title : settingNameList[index]
                        fontSize: 20
                        focus: false
                        onBtnClicked:
                        {
                            settingTarget = settingNameList[index]
                            confirmPopup.identifier = 0
                            confirmPopup.isNotice = false
                            confirmPopup.what = qsTr("설정 파일을")
                            confirmPopup.how = qsTr("적용")
                            confirmPopup.open()
                        }
                    }
                }
            }
            focus: true

            ScrollBar.vertical: ScrollBar {
                anchors.right: parent.right
                width: 30
                z: 2

                background: Rectangle {
                    color: "transparent"
                }

                contentItem: Item
                {
                    Rectangle {
                        id: scrollHandle
                        anchors.horizontalCenter: parent.horizontalCenter
                        y: listView.contentY / (listView.contentHeight>290?listView.contentHeight-listView.height:listView.contentHeight) * (parent.height - (height - 47))
                        x: -16
                        width: 30
                        height: 42

                        color: "transparent"

                        Image {
                            source: "qrc:/img/indicator_current.png"
                            anchors.horizontalCenter: parent.horizontalCenter
                        }
                    }
                }
            }
        }
    }

    footer: Footer{}
}
