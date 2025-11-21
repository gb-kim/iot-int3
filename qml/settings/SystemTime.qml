import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "./popup"

Page {
    id: stack
    objectName: "systemTime"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("시간 설정")

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
    }

    PopupKeyboard {
        id: popupKeyboard
        visible: false
    }

    ConfirmPopup {
        id: confirmPopup
    }

    header: Header{}

    BodyFrame {
        TitleFrame {
            id: titleFrame
            subject: title
        }

        Text {
            x: 198
            y:113
            width: 125
            height: 20
            text: qsTr("Year")
            anchors.bottomMargin: 317
            anchors.leftMargin: 235
            anchors.topMargin: 134
            anchors.rightMargin: 478
            font.pointSize: 14
            color: "#002E4C"
            horizontalAlignment: Text.AlignRight
            verticalAlignment: Text.AlignVCenter
        }

        Text {
            x: 329
            y:113
            width: 125
            height: 20
            text: qsTr("Mon.")
            anchors.bottomMargin: 326
            anchors.topMargin: 88
            anchors.leftMargin: 368
            anchors.rightMargin: 202
            font.pointSize: 14
            color: "#002E4C"
            horizontalAlignment: Text.AlignRight
            verticalAlignment: Text.AlignVCenter
        }

        Text {
            x: 477
            y:113
            width: 125
            height: 20
            text: qsTr("Day")
            font.pointSize: 14
            color: "#002E4C"
            horizontalAlignment: Text.AlignRight
            verticalAlignment: Text.AlignVCenter
        }

        Text {
            x: 198
            y: 193
            width: 125
            height: 20
            text: qsTr("Hour")
                font.pointSize: 13
                color: "#002E4C"
                horizontalAlignment: Text.AlignRight
                verticalAlignment: Text.AlignVCenter
        }

        Text {
            x: 329
            y: 193
            width: 125
            height: 20
            text: qsTr("Min.")
            font.pointSize: 14
            color: "#002E4C"
            horizontalAlignment: Text.AlignRight
            verticalAlignment: Text.AlignVCenter
        }

        Text {
            x: 477
            y: 193
            width: 125
            height: 20
            text: qsTr("Sec.")
            font.pointSize: 14
            color: "#002E4C"
            horizontalAlignment: Text.AlignRight
            verticalAlignment: Text.AlignVCenter
        }

        TextFieldComponent {
            id: txtYear
            x: 197
            y: 139
            width: 125
            height: 42
            innerTxt: systemTimeModel.year
            horizontalAlignment: Text.AlignHCenter
            color: "#FFFFFF"
            txtColor: isSelected ? "#002E4C" : "#FFFFFF"

            background: Rectangle{
                color: parent.isSelected ?  "#EAEAEA" : "#002E4C"
            }

            onClicked: {
                popupKeyboard.open()
                popupKeyboard.context_id = txtYear
                popupKeyboard.context_txt = qsTr("")
                popupKeyboard.max_text_count = 4;
            }
        }

        TextFieldComponent {
            id: txtMonth
            x: 337
            y: 139
            width: 125
            height: 42
            horizontalAlignment: Text.AlignHCenter
            inputMethodHints: Qt.ImhDigitsOnly
            innerTxt : systemTimeModel.mon
            color: "#FFFFFF"
            txtColor: isSelected ? "#002E4C" : "#FFFFFF"

            background: Rectangle{
                color: parent.isSelected ?  "#EAEAEA" : "#002E4C"
            }

            onInnerTextChanged: {
                var num = parseInt(innerTxt)
                if      (num <= 0) innerTxt = qsTr("1")
                else if (num > 12) innerTxt = qsTr("12")
            }

            onClicked: {
                popupKeyboard.open()
                popupKeyboard.context_id = txtMonth
                popupKeyboard.context_txt = qsTr("")
                popupKeyboard.max_text_count = 2;
            }
        }

        TextFieldComponent {
            id: txtDay
            x: 477
            y: 139
            width: 125
            height: 42
            horizontalAlignment: Text.AlignHCenter
            inputMethodHints: Qt.ImhDigitsOnly
            innerTxt : systemTimeModel.day
            color: "#FFFFFF"
            txtColor: isSelected ? "#002E4C" : "#FFFFFF"

            background: Rectangle{
                color: parent.isSelected ?  "#EAEAEA" : "#002E4C"
            }

            onInnerTextChanged: {
                var num = parseInt(innerTxt)
                if      (num <= 0) innerTxt = qsTr("1")
                else if (num > 31) innerTxt = qsTr("31")
            }

            onClicked: {
                popupKeyboard.open()
                popupKeyboard.context_id = txtDay
                popupKeyboard.context_txt = qsTr("")
                popupKeyboard.max_text_count = 2;
            }
        }

        TextFieldComponent {
            id: txtHour
            x: 197
            y: 219
            width: 125
            height: 42
            horizontalAlignment: Text.AlignHCenter
            inputMethodHints: Qt.ImhDigitsOnly
            innerTxt : systemTimeModel.hour
            color: "#FFFFFF"
            txtColor: isSelected ? "#002E4C" : "#FFFFFF"

            background: Rectangle{
                color: parent.isSelected ?  "#EAEAEA" : "#002E4C"
            }

            onInnerTextChanged: {
                var num = parseInt(innerTxt)
                if      (num <  0) innerTxt = qsTr("0")
                else if (num > 23) innerTxt = qsTr("23")
            }

            onClicked: {
                popupKeyboard.open()
                popupKeyboard.context_id = txtHour
                popupKeyboard.context_txt = qsTr("")
                popupKeyboard.max_text_count = 2;
            }
        }

        TextFieldComponent {
            id: txtMin
            x: 337
            y: 219
            width: 125
            height: 42
            horizontalAlignment: Text.AlignHCenter
            inputMethodHints: Qt.ImhDigitsOnly
            innerTxt : systemTimeModel.min
            color: "#FFFFFF"
            txtColor: isSelected ? "#002E4C" : "#FFFFFF"

            background: Rectangle{
                color: parent.isSelected ?  "#EAEAEA" : "#002E4C"
            }

            onInnerTextChanged: {
                var num = parseInt(innerTxt)
                if      (num <  0) innerTxt = qsTr("0")
                else if (num > 59) innerTxt = qsTr("59")
            }

            onClicked: {
                popupKeyboard.open()
                popupKeyboard.context_id = txtMin
                popupKeyboard.context_txt = qsTr("")
                popupKeyboard.max_text_count = 2;
            }
        }

        TextFieldComponent {
            id: txtSec
            x: 477
            y: 219
            width: 125
            height: 42
            horizontalAlignment: Text.AlignHCenter
            inputMethodHints: Qt.ImhDigitsOnly
            innerTxt : systemTimeModel.sec
            color: "#FFFFFF"
            txtColor: isSelected ? "#002E4C" : "#FFFFFF"

            background: Rectangle{
                color: parent.isSelected ?  "#EAEAEA" : "#002E4C"
            }

            onInnerTextChanged: {
                var num = parseInt(innerTxt)
                if      (num <  0) innerTxt = qsTr("0")
                else if (num > 59) innerTxt = qsTr("59")
            }

            onClicked: {
                popupKeyboard.open()
                popupKeyboard.context_id = txtSec
                popupKeyboard.context_txt = qsTr("")
                popupKeyboard.max_text_count = 2;
            }
        }

        ButtonComponent {
            x: 350
            y: 305
            width: 120
            height: 40
            title: qsTr("저장")
            btnNormalColor: "#EAEAEA"
            normalTxtColor: "#002E4C"
            btnPressedColor: "#002E4C"
            pressedTxtColor: "#FFFFFF"
            fontSize: 25
            onBtnClicked:
            {
                if(!parseInt(txtYear.innerTxt))
                {
                    confirmPopup.isNotice = true
                    confirmPopup.what = qsTr("연도를 정확히 입력해주세요.")
                    confirmPopup.open()
                }
                else
                {
                    if (!systemTimeModel.isRunning)
                    {
                        systemTimeModel.isRunning = true
                        systemTimeModel.setSystemTime(parseInt( txtYear.innerTxt),
                                                        parseInt(txtMonth.innerTxt),
                                                        parseInt(  txtDay.innerTxt),
                                                        parseInt( txtHour.innerTxt),
                                                        parseInt(  txtMin.innerTxt),
                                                        parseInt(  txtSec.innerTxt));

                        confirmPopup.isNotice = true
                        confirmPopup.what = qsTr("설정이 저장되었습니다.")
                        confirmPopup.open()
                    }
                }
            }
        }
    }

    footer: Footer{}
}
