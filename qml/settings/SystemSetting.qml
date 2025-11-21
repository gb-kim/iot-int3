import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../"
import "./popup"

Page {
    id: stack
    objectName: "systemSetting"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("시스템 설정")


    property string  prevPage
    property var passwordPopupType: 0

    property var backupStatus: dataBackupModel.status

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        systemSettingModel.loadSystemInfo()

        if (commonModel.scanUSB())
            btnDataBakcup.enabled = true
        else
            btnDataBakcup.enabled = false
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
    }

    onBackupStatusChanged: {
        btnDataBakcup.title = (backupStatus === 0)?"USB 저장":"USB 저장중"
        btnDataBakcup.enabled = (backupStatus === 0)?true:false
        btnDataBakcup.btnNormalColor = (backupStatus === 0)?"#3F3F3F":"#BDBDBD"
    }

    CheckPassword{
        id : checkPassword
        visible: false
        z:5
        onSigPasswordOk: {
            if(passwordPopupType === 0)
            {
                systemSettingModel.setNtpTime(lblNtpTime.text)
                systemSettingModel.saveData();

                confirmPopup.isNotice = true
                confirmPopup.what = qsTr("설정이 저장되었습니다.")
                confirmPopup.open()

                txtNtpIp.innerTxt = txtNtpIp.fakeText
                txtNtpPort.innerTxt = txtNtpPort.fakeText

                txtNtpIp.echoMode = TextInput.Password
                txtNtpPort.echoMode = TextInput.Password
            }
            else
            {
                txtNtpIp.innerTxt = txtNtpIp.actualText
                txtNtpPort.innerTxt = txtNtpPort.actualText

                txtNtpIp.echoMode = TextInput.Normal
                txtNtpPort.echoMode = TextInput.Normal
            }
        }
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
        }

        // ------------------------------------------------------------
        Rectangle {
            id: contentFrame
            color: "#FFFFFF"
            width: stack.contentItem.width
            height: parent.height
            anchors.top: titleFrame.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            
            Label {
                id: lblCompanyCode
                y: 70
                width: 200
                height: 40
                anchors.left: parent.left
                anchors.leftMargin: 20
                color: "white"
                text: "사업장 코드"
                background: Rectangle {
                    color: "#002E4C"
                }
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 25
            }

            TextFieldComponent {
                id: txtCompanyCode
                y: 70
                width: 550
                height: 40
                anchors.left: lblCompanyCode.right
                anchors.leftMargin: 10
                font.pixelSize: 25
                color: "#002E4C"
                horizontalAlignment: Text.AlignHCenter
                innerTxt : systemSettingModel.companyCode

                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 7
                    popupKeyboard.context_id = txtCompanyCode
                    popupKeyboard.checkContext = true
                }

                onTextChanged: {
                    if (txtCompanyCode.contextTxt === popupKeyboard.context_txt) {
                        systemSettingModel.companyCode = txtCompanyCode.contextTxt
                        var n = parseInt(txtCompanyCode.contextTxt % 24)

                        if(n > 9)
                            lblNtpTime.text = n + "00"
                        else
                            lblNtpTime.text = "0" + n + "00"
                    }
                }
            }

            // ------------------------------------------------------------

            Label {
                id: lblNtpIp
                width: 200
                height: 40
                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: lblCompanyCode.bottom
                anchors.topMargin: 10
                color: "#FFFFFF"
                text: "NTP 서버"
                font.pixelSize: 25
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#002E4C"
                }
            }

            TextFieldComponent {
                property string actualText: systemSettingModel.ntpIp
                property string fakeText: "****************"

                id: txtNtpIp
                width: 550
                height: 40
                anchors.left: lblNtpIp.right
                anchors.leftMargin: 10
                anchors.top: txtCompanyCode.bottom
                anchors.topMargin: 10
                font.pixelSize: 25
                color: "#002E4C"
                horizontalAlignment: Text.AlignHCenter
                innerTxt : fakeText
                echoMode: TextInput.Password
                passwordCharacter: "*"

                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 15
                    popupKeyboard.context_id = txtNtpIp
                    popupKeyboard.checkContext = true
                }

                onTextChanged: {
                    if (txtNtpIp.contextTxt === popupKeyboard.context_txt) {
                        systemSettingModel.ntpIp = txtNtpIp.contextTxt
                        if (passwordPopupType === 0)
                            txtNtpIp.innerTxt = fakeText
                        else
                            txtNtpIp.innerTxt = actualText
                    }
                }
            }

            // ------------------------------------------------------------
            Label {
                id: lblNtpPort
                width: 200
                height: 40
                anchors.left: parent.left
                anchors.leftMargin: 20
                anchors.top: lblNtpIp.bottom
                anchors.topMargin: 10
                color: "#FFFFFF"
                text: "Port"
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 25
                background: Rectangle {
                    color: "#002E4C"
                }
                horizontalAlignment: Text.AlignHCenter
            }


            TextFieldComponent {
                property string actualText: systemSettingModel.ntpPort
                property string fakeText: "****************"

                id: txtNtpPort
                width: 550
                height: 40
                anchors.left: lblNtpPort.right
                anchors.leftMargin: 10
                anchors.top: txtNtpIp.bottom
                anchors.topMargin: 10
                innerTxt: fakeText
                color: "#002E4C"
                font.pixelSize: 25
                echoMode: TextInput.Password
                passwordCharacter: "*"
                
                onClicked: {
                    popupKeyboard.open()
                    popupKeyboard.context_txt = ""
                    popupKeyboard.max_text_count = 5
                    popupKeyboard.context_id = txtNtpPort
                    popupKeyboard.checkContext = true
                }

                onTextChanged: {
                    if (txtNtpPort.contextTxt === popupKeyboard.context_txt) {
                        systemSettingModel.ntpPort = txtNtpPort.contextTxt
                        if (passwordPopupType === 0) 
                            txtNtpPort.innerTxt = fakeText
                        else
                            txtNtpPort.innerTxt = actualText
                    }
                }
                horizontalAlignment: Text.AlignHCenter
            }

            Label {
                id :lblNtpTime
                x: 672
                y: 164
                width: 106
                height: 50
                color: "#FFFFFF"
                text: {
                    var n = parseInt(txtCompanyCode.innerTxt % 24)

                    if(n > 9)
                        n + "00"
                    else
                        "0" + n + "00"
                }

                font.pixelSize: 25
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                background: Rectangle {
                    color: "#2f2f2f"
                }
                visible: false
            }
            MouseArea{
                anchors.fill: lblNtpTime
                onPressAndHold: {
                    lblNtpTime.visible = true
                }
            }

            Label {
                x: 49
                y: 345
                width: 236
                height: 50
                color: "#FFFFFF"
                text: "자료 저장"
                font.pixelSize: 25
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
                visible: false
                background: Rectangle {
                    color: "#002E4C"
                }
            }

            ComboBoxComponent {
                id: cmdBackupType
                x: 325
                y: 345
                width: 150
                height: 50
                transformOrigin: Item.Center
                currentIndex:0
                model: ["ALL", "TDAH", "TDDH", "TOFH"]
                font.pixelSize: 25
                visible: false
                background: Rectangle {
                    color: "#FFFFFF"
                    border.color: "#000000"
                    border.width: 1
                }
            }

            ButtonComponent {
                id : btnDataBakcup
                x: 486
                y: 345
                width: 150
                height: 50
                title: qsTr("USB 저장")
                anchors.rightMargin: 0
                anchors.leftMargin: 650
                fontSize: 25
                enabled: true
                btnNormalColor:(enabled)?"#3F3F3F":"#BDBDBD"
                visible: false
                onBtnClicked:
                {
                    dataBackupModel.exportRawData(cmdBackupType.currentText)
                    console.log(cmdBackupType.currentText)
                }
            }

            // ------------------------------------------------------------
            Rectangle {
                anchors.top: lblNtpPort.bottom
                anchors.topMargin: 40
                anchors.horizontalCenter: parent.horizontalCenter
                width: 315
                height: 50

                ButtonComponent {
                    id : btnShow
                    width: 150
                    height: parent.height
                    title: qsTr("IP 확인")
                    anchors.left: parent.left
                    btnNormalColor: "#EAEAEA"
                    normalTxtColor: "#002E4C"
                    btnPressedColor: "#002E4C"
                    pressedTxtColor: "#FFFFFF"

                    fontSize: 25
                    onBtnClicked:
                    {
                        passwordPopupType = 1
                        checkPassword.open()
                    }
                }

                ButtonComponent {
                    id : btnSave
                    width: 150
                    height: parent.height
                    title: qsTr("저장")
                    anchors.left: btnShow.right
                    anchors.leftMargin: 15
                    btnNormalColor: "#EAEAEA"
                    normalTxtColor: "#002E4C"
                    btnPressedColor: "#002E4C"
                    pressedTxtColor: "#FFFFFF"
                    
                    fontSize: 25
                    onBtnClicked:
                    {
                        passwordPopupType = 0
                        checkPassword.open()
                    }
                }
            }
        }
    }


    footer: Footer{}
}
