import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../"
import "../settings/popup"

Page {
    id: stack
    objectName: "modbusSettingSLAVE"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("SLAVE 설정")

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        modbusSettingModel.loadModbusInfo()

        if(hiddenInitModel.getMonitoringType() === 1)
            btnModbusTcp.visible = true
        else if(hiddenInitModel.getMonitoringType() === 2)
            btnMonitoring.visible = true
        else
        {
            btnModbusTcp.visible = false
            btnMonitoring.visible = false
        }
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    PopupKeyboard{
        id: popupKeyboard
        visible: false
    }

    ConfirmPopup {
        id: confirmPopup
    }

    header: Header{}

    BodyFrame {
        z:3

        TitleFrame {
            id: titleFrame
            subject: title

            TitleButton{
                id: btnSlave
                width: 65
                anchors.left: parent.left
                anchors.leftMargin: 60
                lblText: "SLAVE"
                isSelected : true
            }

            TitleButton{
                id: btnModbusTcp
                width: 135
                anchors.left: btnSlave.right
                anchors.leftMargin: 10
                lblText: "MODBUS TCP"
                visible: false

                onClicked: {
                    stack.StackView.view.push(GConsts.SCREEN_SETTINGS_MODBUS_TCP)
                    isSelected = false
                }
            }

            TitleButton{
                id: btnMonitoring
                width: 135
                anchors.left: btnSlave.right
                anchors.leftMargin: 10
                lblText: "MONITORING"
                visible: false

                onClicked: {
                    stack.StackView.view.push(GConsts.SCREEN_SETTINGS_MONITORING)
                    isSelected = false
                }
            }
        }

        Rectangle {
            id: rectProtocolType
            anchors.top: titleFrame.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.topMargin: 20
            width: 450
            height: 35

            Label {
                id: lblProtocolType
                width: 225
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "통신방법"
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#002E4C"
                }
                verticalAlignment: Text.AlignVCenter
            }

            ComboBoxComponent {
                id: cmbProtocolType
                width: 225
                height: parent.height
                anchors.right: parent.right
                popup.height: 80
                background: Rectangle {
                    color: "#EAEAEA"
                }
                contentItem: Text {
                    text: parent.displayText
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter;
                    horizontalAlignment: Text.AlignHCenter;
                    color: "#002E4C"
                }

                transformOrigin: Item.Center
                model: ["MODBUS", "SIGNAL"]
                currentIndex: (modbusSettingModel.commType == 0)?0:1
                onCurrentIndexChanged: {
                    if(modbusSettingModel.commType !==cmbProtocolType.currentIndex )
                        modbusSettingModel.commType = cmbProtocolType.currentIndex
                }
            }
        }

        // ------------------------------------------------------------
        Rectangle {
            id: rectBaudrate
            anchors.top: rectProtocolType.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            width: 450
            height: 35

            Label {
                width: 225
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "통신속도"
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#002E4C"
                }
                verticalAlignment: Text.AlignVCenter
            }

            ComboBoxComponent {
                id: cmbBaudrate
                width: 225
                height: parent.height
                anchors.right: parent.right
                popup.height: 80
                background: Rectangle {
                    color: "#EAEAEA"
                }
                contentItem: Text {
                    text: parent.displayText
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter;
                    horizontalAlignment: Text.AlignHCenter;
                    color: "#002E4C"
                }

                transformOrigin: Item.Center
                model: ["B9600", "B115200"]
                currentIndex: (modbusSettingModel.baudrate == 0)?0:1
                onCurrentIndexChanged: {
                    if(modbusSettingModel.baudrate !==cmbBaudrate.currentIndex )
                        modbusSettingModel.baudrate = cmbBaudrate.currentIndex
                }
            }
        }

        Rectangle {
            id: rectDelay
            anchors.top: rectBaudrate.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            width: 450
            height: 35

            Label {
                width: 225
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "Delay"
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#002E4C"
                }
                verticalAlignment: Text.AlignVCenter
            }

            TextFieldComponent {
                id: txtDelay
                width: 225
                height: parent.height
                anchors.right: parent.right
                color: "#002E4C"
                innerTxt: modbusSettingModel.delayTime
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter

                onClicked:{
                    popupKeyboard.open()
                    popupKeyboard.context_id = txtDelay
                    popupKeyboard.context_txt = qsTr("")
                    popupKeyboard.item_id = 1
                }

                onInnerTextChanged:
                {
                    if(modbusSettingModel.delayTime !== txtDelay.innerTxt )
                        modbusSettingModel.delayTime = txtDelay.innerTxt
                }
            }
        }

        Rectangle {
            id: rectCh1
            anchors.top: rectDelay.bottom
            anchors.topMargin: 20
            anchors.horizontalCenter: parent.horizontalCenter
            width: 450
            height: 35

            Label {
                id: lblCh1
                width: 120
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "485_CH2"
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#002E4C"
                }
                verticalAlignment: Text.AlignVCenter
            }

            Row{
                width: 315
                height: parent.height
                anchors.left: lblCh1.right
                anchors.leftMargin: 15
                spacing: 10
                Repeater {
                    model: 5
                    TextFieldComponent {
                        id: mbCh1
                        width: 55
                        height: parent.height
                        innerTxt: modbusSettingModel.mbChannel1[index]
                        font.pixelSize: 20
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        color: "#002E4C"

                        onClicked:{
                            popupKeyboard.open()
                            popupKeyboard.context_id = mbCh1
                            popupKeyboard.context_txt = qsTr("")
                            popupKeyboard.item_id = 1
                            popupKeyboard.item_sub_id = index
                        }

                        onInnerTextChanged:
                        {
                            modbusSettingModel.setModbusAddr(0, index,mbCh1.innerTxt)
                        }
                    }
                }
            }
        }

        Rectangle {
            id: rectCh2
            anchors.top: rectCh1.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter
            width: 450
            height: 35

            Label {
                id: lblCh2
                width: 120
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "485_CH3"
                font.pixelSize: 20
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#002E4C"
                }
                verticalAlignment: Text.AlignVCenter
            }

            Row {
                width: 315
                height: parent.height
                anchors.left: lblCh2.right
                anchors.leftMargin: 15
                spacing: 10
                Repeater {
                    TextFieldComponent {
                        id: mbCh2
                        width: 55
                        height: parent.height
                        color: "#002E4C"
                        innerTxt: modbusSettingModel.mbChannel2[index]
                        font.pixelSize: 20
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter

                        onClicked:{
                            popupKeyboard.open()
                            popupKeyboard.context_id = mbCh2
                            popupKeyboard.context_txt = qsTr("")
                            popupKeyboard.item_id = 1
                            popupKeyboard.item_sub_id = index
                        }
                        
                        onInnerTextChanged:
                        {
                            modbusSettingModel.setModbusAddr(1, index, mbCh2.innerTxt)
                        }
                    }
                    model: 5
                }
            }
        }

        ButtonComponent {
            width: 225
            height: 40
            anchors.top: rectCh2.bottom
            anchors.topMargin: 30
            anchors.horizontalCenter: parent.horizontalCenter
            title: qsTr("저장")
            btnNormalColor: "#EAEAEA"
            normalTxtColor: "#002E4C"
            btnPressedColor: "#002E4C"
            pressedTxtColor: "#FFFFFF"
            fontSize: 25
            onBtnClicked:
            {
                modbusSettingModel.saveModbusInfo()
                confirmPopup.isNotice = true
                confirmPopup.what = qsTr("설정이 저장되었습니다.")
                confirmPopup.open()
            }
        }

    }

    footer: Footer{}
}


