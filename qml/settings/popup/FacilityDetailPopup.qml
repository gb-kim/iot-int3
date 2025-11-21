import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../../common/GlobalConsts.js" as GConsts
import "../../common"
import "../delegate"

PopupFrame {
    id : facDetailPopup

    property var title: qsTr("title")
    property var modelsize: 0
    property var descList
    property var codeList

    property var ctxId

    Component.onCompleted:
    {
        if(itemSettingModel.facType === 0)
        {
            codeList = itemSettingModel.dischargeCodeList
            descList = itemSettingModel.dischargeDescList
        }
        else if(itemSettingModel.facType === 1)
        {
            codeList = itemSettingModel.preventionCodeList
            descList = itemSettingModel.preventionDescList
        }
        else if(itemSettingModel.facType === 2)
        {
            codeList = itemSettingModel.ventilationCodeList
            descList = itemSettingModel.ventilationDescList
        }
    }

    Connections{
        target: itemSettingModel
        onFacTypeChanged:
        {
            if(itemSettingModel.facType === 0)
            {
                codeList = itemSettingModel.dischargeCodeList
                descList = itemSettingModel.dischargeDescList
            }
            else if(itemSettingModel.facType === 1)
            {
                codeList = itemSettingModel.preventionCodeList
                descList = itemSettingModel.preventionDescList
            }
            else if(itemSettingModel.facType === 2)
            {
                codeList = itemSettingModel.ventilationCodeList
                descList = itemSettingModel.ventilationDescList
            }
        }
    }

    Rectangle{
        width: 500
        height: 320
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter
        color: "#FFFFFF"
        radius: 15

        Rectangle {
            id: rectTitle
            width: parent.width
            height: 40
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.topMargin: 5
            anchors.horizontalCenter: parent.horizontalCenter
            radius: 15

            Label {
                width: parent.width
                height: parent.height
                color: "#002E4C"
                text: title
                background: Rectangle {
                    color: "#FFFFFF"
                    radius: 15
                }
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 25
            }
        }

        Rectangle {
            id: listViewScrollBar
            width: 1
            height: listView.contentHeight>240? 230 : listView.contentHeight- 10
            anchors.top: rectTitle.bottom
            anchors.topMargin: 15
            anchors.right: parent.right
            anchors.rightMargin: 32
            color: "#525252"
        }

        ListView {
            id: listView
            width: parent.width
            height: {
                if (contentHeight > 240)
                    240
                else
                    contentHeight
            }
            anchors.top: rectTitle.bottom
            anchors.topMargin: 10
            model: descList
            clip: true
            snapMode: ListView.SnapToItem
            spacing: 5

            delegate: ItemDetailDelegate
                {
                    anchors.leftMargin: 30
                    subject: descList[index]
                    code: codeList[index]
                    firstColumWidth: 280
                    secondColumWidth: 120
                    chkBox: false

                    onSigClicked:
                    {
                        ctxId.title = codeList[index]
                        facDetailPopup.visible = false
                    }
                }

            ScrollBar.vertical: ScrollBar {
                anchors.right: parent.right
                anchors.rightMargin: 17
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
                        y: listView.contentY / (listView.contentHeight>240?listView.contentHeight-listView.height:listView.contentHeight) * (parent.height - (height - 28))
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
}
