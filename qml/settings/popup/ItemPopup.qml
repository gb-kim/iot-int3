import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../../common/GlobalConsts.js" as GConsts
import "../../common"
import "../delegate"

PopupFrame {
    id : itemPopup

    property var title: qsTr("title")
    property var modelsize: 0
    property var descList
    property var codeList

    property var ctxId

    Rectangle {
        width: 350
        height: 315
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter
        radius: 15

        color: "#FFFFFF"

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
            height: 190
            anchors.top: rectTitle.bottom
            anchors.topMargin: 15
            anchors.right: parent.right
            anchors.rightMargin: 22
            color: "#525252"
        }
        
        ListView {
            id: listView
            width: parent.width
            height: 200
            anchors.top: rectTitle.bottom
            anchors.topMargin: 10
            model: modelsize
            clip: true
            snapMode: ListView.SnapToItem
            spacing: 5

            delegate: ItemDetailDelegate
                {
                    subject: if (descList !== undefined) descList[index]
                    code: if (codeList !== undefined) codeList[index]
                    firstColumWidth: 195
                    secondColumWidth: 100
                    chkBox: false
                    onSigPressdAndHold:
                    {
                        if((code !== "A") && (code !== "D") && (code !== "T") && (code !== "H"))
                            itemSettingModel.removeItemCode(index)
                    }
                    onSigRelease: {
                        ctxId.title = descList[index] + " (" +codeList[index] + ")"
                        itemPopup.close()
                    }
                }

            ScrollBar.vertical: ScrollBar {
                anchors.right: parent.right
                anchors.rightMargin: 7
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
                        y: listView.contentY / (listView.contentHeight - listView.height) * (parent.height - (height - 28))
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

        ButtonComponent {
            id : btnMeasureType
            width: 120
            height: 40
            anchors.top: listView.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            title: qsTr("항목 추가")
            btnNormalColor: "#EAEAEA"
            normalTxtColor: "#002E4C"
            btnPressedColor: "#002E4C"
            pressedTxtColor: "#FFFFFF"
            fontSize: 30
            onBtnClicked:
            {
                stack.StackView.view.push(GConsts.SCREEN_SETTING_ITEM_ADD)
                itemPopup.close()
            }
        }
    }

}
