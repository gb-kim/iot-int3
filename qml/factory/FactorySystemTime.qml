import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../settings/popup"

Page {
    id: stack
        objectName: "factorySystemTime"
        visible: true
        width : GConsts.screenWidth
        height: GConsts.screenHeight
        title : qsTr("FACTORY - 시간 설정")

        property string  prevPage

        Component.onCompleted: {
//            prevPage = stackView.get(stack.StackView.index - 1).objectName
            commonModel.pageName = objectName
        }

        Component.onDestruction: {
            commonModel.pageName = prevPage
        }

        PopupKeyboard {
            id: popupKeyboard
            visible: false
        }

        HistoryDetailPopup{
            id:historyDetailPopup
        }

        ConfirmPopup {
            id: confirmPopup
        }

        Rectangle{
            x:0
            y:0
            width: 800
            height: 480
            color: "#FFFFFF"

            TitleFrame {
                subject: title
                backBtn: false
            }

            Text {
                x: 94
                y:115
                width: 200
                height: 48
                text: qsTr("Year")
                anchors.bottomMargin: 317
                anchors.leftMargin: 235
                anchors.topMargin: 134
                anchors.rightMargin: 478
                font.pointSize: 14
                color: "#002E4C"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Text {
                x: 300
                y:115
                width: 200
                height: 48
                text: qsTr("Mon.")
                anchors.bottomMargin: 326
                anchors.topMargin: 88
                anchors.leftMargin: 368
                anchors.rightMargin: 202
                font.pointSize: 14
                color: "#002E4C"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Text {
                x: 506
                y:115
                width: 200
                height: 48
                text: qsTr("Day")
                font.pointSize: 14
                color: "#002E4C"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Text {
                x: 94
                y: 223
                width: 200
                height: 48
                text: qsTr("Hour")
                    font.pointSize: 13
                    color: "#002E4C"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
            }

            Text {
                x: 300
                y: 223
                width: 200
                height: 48
                text: qsTr("Min.")
                font.pointSize: 14
                color: "#002E4C"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            Text {
                x: 506
                y: 223
                width: 200
                height: 48
                text: qsTr("Sec.")
                font.pointSize: 14
                color: "#002E4C"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            /////////////////////////////////////////////////
            TextFieldComponent {
                id: txtYear
                x: 94
                y: 169
                width: 200
                height: 42
                innerTxt: systemTimeModel.year
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 20
                color: "#FFFFFF"

                onInnerTextChanged: {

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
                x: 300
                y: 169
                width: 200
                height: 42
                horizontalAlignment: Text.AlignHCenter
                inputMethodHints: Qt.ImhDigitsOnly
                font.pixelSize: 20
                innerTxt : systemTimeModel.mon
                color: "#FFFFFF"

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
                x: 506
                y: 169
                width: 200
                height: 42
                horizontalAlignment: Text.AlignHCenter
                inputMethodHints: Qt.ImhDigitsOnly
                font.pixelSize: 20
                innerTxt : systemTimeModel.day
                color: "#FFFFFF"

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
                x: 94
                y: 277
                width: 200
                height: 42
                horizontalAlignment: Text.AlignHCenter
                inputMethodHints: Qt.ImhDigitsOnly
                font.pixelSize: 20
                innerTxt : systemTimeModel.hour
                color: "#FFFFFF"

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
                x: 300
                y: 277
                width: 200
                height: 42
                horizontalAlignment: Text.AlignHCenter
                inputMethodHints: Qt.ImhDigitsOnly
                font.pixelSize: 20
                innerTxt : systemTimeModel.min
                color: "#FFFFFF"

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
                x: 506
                y: 277
                width: 200
                height: 42
                horizontalAlignment: Text.AlignHCenter
                inputMethodHints: Qt.ImhDigitsOnly
                font.pixelSize: 20
                innerTxt : systemTimeModel.sec
                color: "#FFFFFF"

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
                y: 380
                width: 160
                height: 60
                anchors.horizontalCenter: parent.horizontalCenter
                title: qsTr("저장 후 재시작")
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
                                                        parseInt(  txtSec.innerTxt),
                                                        true);
                        }

                        historyDetailPopup.context = qsTr("적용중...")
                        historyDetailPopup.touchEnabled = false
                        historyDetailPopup.open()
                    }
                }
            }
        }
}
