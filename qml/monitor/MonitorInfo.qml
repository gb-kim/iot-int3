import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "gwInfo"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("GW 정보")

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        systemSettingModel.loadSystemInfo()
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
            anchors.topMargin: 40
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width - 40
            height: 265
            
            Rectangle {
                id: rectVersion
                anchors.left: parent.left
                anchors.top: parent.top
                width: parent.width
                height: 30

                Label {
                    width: 200
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "Version"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }


                Label {
                    id: lblVersion
                    width: 550
                    height: parent.height
                    anchors.right: parent.right
                    color: "#002E4C"
                    text:systemSettingModel.version
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }
            }

            Rectangle {
                id: rectHash
                anchors.left: parent.left
                anchors.top: rectVersion.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 70

                Label {
                    width: 200
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "Hash"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter
                }

                Label {
                    id: lblHash
                    width: 550
                    height: parent.height
                    anchors.right: parent.right
                    color: "#002E4C"
                    text:systemSettingModel.hash
                    rightPadding: 111
                    leftPadding: 111
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                    horizontalAlignment: Text.AlignLeft
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter
                    wrapMode: Label.Wrap
                }
            }

            Rectangle {
                id: rectVersionDate
                anchors.left: parent.left
                anchors.top: rectHash.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 30

                Label {
                    width: 200
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "Version Date"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }

                Label {
                    id: lblVerDate
                    width: 550
                    height: parent.height
                    anchors.right: parent.right
                    color: "#002E4C"
                    text: systemSettingModel.verDate
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter
                }
            }

            Rectangle {
                id: rectGwModel
                anchors.left: parent.left
                anchors.top: rectVersionDate.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 30

                Label {
                    width: 200
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "GW Model"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }

                Label {
                    width: 550
                    height: parent.height
                    anchors.right: parent.right
                    color: "#002E4C"
                    text: systemSettingModel.gwModel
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
                id: rectProtocol
                anchors.left: parent.left
                anchors.top: rectGwModel.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 30

                Label {
                    width: 200
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "Protocol"
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    background: Rectangle {
                        color: "#002E4C"
                    }
                }

                Label {
                    width: 550
                    height: parent.height
                    anchors.right: parent.right
                    color: "#002E4C"
                    text: systemSettingModel.protocol
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                }
            }
        }

        // ---------------------------------------------------------------
        // hidden Item
        // ---------------------------------------------------------------
    }

    footer: Footer{}
}
