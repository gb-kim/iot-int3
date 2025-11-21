import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "usbInfo"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("USB 정보")

    property string  prevPage
    property var usbInfo: systemSettingModel.usbInfo

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        systemSettingModel.loadUsbInfo()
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

        // ------------------------------------------------------------
        Rectangle {
            id: contentFrame
            anchors.top: titleFrame.bottom
            anchors.topMargin: 70
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width - 40
            height: 265
            
            Rectangle {
                id: rectTotal
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: parent.top
                width: parent.width - 200
                height: 40

                Label {
                    width: 200
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "총 용량"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }


                Label {
                    id: lblTotal
                    width: 350
                    height: parent.height
                    anchors.right: parent.right
                    color: "#002E4C"
                    text: usbInfo[0]==undefined ? "" : usbInfo[0]  // Total size
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }
            }

            Rectangle {
                id: rectUsed
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: rectTotal.bottom
                anchors.topMargin: 10
                width: parent.width - 200
                height: 40

                Label {
                    width: 200
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "사용 중인 공간"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }

                Label {
                    id: lblUsed
                    width: 350
                    height: parent.height
                    anchors.right: parent.right
                    color: "#002E4C"
                    text: usbInfo[1]==undefined ? "" : usbInfo[1]  // Used size
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter
                }
            }

            Rectangle {
                id: rectFree
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: rectUsed.bottom
                anchors.topMargin: 10
                width: parent.width - 200
                height: 40

                Label {
                    width: 200
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "사용 가능 공간"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }

                Label {
                    width: 350
                    height: parent.height
                    anchors.right: parent.right
                    color: "#002E4C"
                    text: usbInfo[2]==undefined ? "" : usbInfo[2]  // Free size
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter
                    MouseArea{
                        anchors.fill: parent
                        onPressAndHold:
                        {
                            onBtnClicked: stack.StackView.view.push(GConsts.SCREEN_SETTING_SN)
                        }
                    }
                }
            }

            Rectangle {
                id: rectPath
                anchors.horizontalCenter: parent.horizontalCenter
                anchors.top: rectFree.bottom
                anchors.topMargin: 10
                width: parent.width - 200
                height: 40

                Label {
                    width: 200
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: qsTr("경로")
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    background: Rectangle {
                        color: "#002E4C"
                    }
                }

                Label {
                    width: 350
                    height: parent.height
                    anchors.right: parent.right
                    color: "#002E4C"
                    text: usbInfo[3]==undefined ? "" : usbInfo[3]  // Path
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                }
            }
        }
    }

    footer: Footer{}
}
