import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../../common/GlobalConsts.js" as GConsts
import "../../common"
import "../delegate"

PopupFrame {
    id : itemRepPopup

    property var title: qsTr("title")

    property var relationShipStack
    property var relationShipRepCode
    property var relationShipFacCode

    property var curStack
    property var curItem
    property var ctxId
    property var curIndex

    onVisibleChanged:
    {
        if(visible === true)
        {
            listModel.clear()

            relationShipStack = itemSettingModel.relationShipStack
            relationShipRepCode = itemSettingModel.relationShipRepCode
            relationShipFacCode = itemSettingModel.relationShipFacCode

            for (var i=0;i<relationShipStack.length;i++)
            {
                if(curStack === relationShipStack[i])
                {
                    listModel.append({"subject":relationShipRepCode[i], "chkBox":true,
                                         "chkState":getChkStatus(curItem, relationShipFacCode[i]),
                                         "chkAble":getChkAble(curItem, relationShipFacCode[i])})
                }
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

        Rectangle{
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
                text: qsTr("관계 정보 설정")
                background: Rectangle {
                    color: "#FFFFFF"
                    radius: 15
                }
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 25
            }
        }

        ListModel{
            id  : listModel
        }

        Rectangle {
            id: listViewScrollBar
            width: 1
            height: listView.contentHeight>200? 190 : listView.contentHeight- 10
            anchors.top: rectTitle.bottom
            anchors.topMargin: 15
            anchors.right: parent.right
            anchors.rightMargin: 87
            color: "#525252"
        }

        ListView {
            id: listView
            width: parent.width
            height: {
                if (contentHeight > 200)
                    200
                else
                    contentHeight
            }
            anchors.top: rectTitle.bottom
            anchors.topMargin: 10
            model: listModel
            clip: true
            snapMode: ListView.SnapToItem
            spacing: 5

            delegate:
                ItemRelationshipDelegate {
                    onSigCheckBoxClicked: setChkStatus(subject, value)
                }

            ScrollBar.vertical: ScrollBar {
                anchors.right: parent.right
                anchors.rightMargin: 72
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
                        y: listView.contentY / (listView.contentHeight>200?listView.contentHeight-listView.height:listView.contentHeight) * (parent.height - (height - 28))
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
            id : btnApplyRepCode
            width: 120
            height: 40
            anchors.top: listView.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            title: qsTr("확인")
            fontSize: 30
            onBtnClicked:
            {
                itemRepPopup.visible = false
                itemSettingModel.relationShipStack = relationShipStack
                itemSettingModel.relationShipRepCode = relationShipRepCode
                itemSettingModel.relationShipFacCode = relationShipFacCode
            }
        }
    }

    function setChkStatus(subject, value)
    {
        for (var i=0;i<relationShipStack.length;i++)
        {
            if((curStack === relationShipStack[i]) && (subject === relationShipRepCode[i]))
            {
                if(value === 1)
                    relationShipFacCode[i] = curItem
                else
                    relationShipFacCode[i] = ""
            }
        }
    }

    function getChkStatus(curItem, fanCode)
    {
        var isExist = false
        if(curItem === fanCode)
            isExist = true

        return isExist
    }

    function getChkAble(curItem, fanCode)
    {
        var isExist = false

        if((curItem === fanCode) || (fanCode === ""))
            isExist = true

        return isExist
    }
}
