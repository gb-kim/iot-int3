import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../"
import "../common"
import "../common/GlobalConsts.js" as GConsts

PopupFrame {
    id : popupDate

    property var subTitle

    property int year: new Date().toLocaleString(Qt.locale("ko_KR"), "yyyy")
    property int mon: new Date().toLocaleString(Qt.locale("ko_KR"), "MM")
    property int day: new Date().toLocaleString(Qt.locale("ko_KR"), "dd")
    property int hour: new Date().toLocaleString(Qt.locale("ko_KR"), "hh")
    
    Rectangle {
        id: contentFrame
        width: 450
        height: 240
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter
        color: "#FFFFFF"

        Label {
            id: lblTitle
            width: 45
            height: 35
            anchors.top: parent.top
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter

            color: "#002E4C"
            text: qsTr("검색")
            font.pointSize: 20
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignHCenter
        }

        Rectangle {
            id: rectSubtitle
            width: parent.width - 20
            height: 20
            anchors.top: lblTitle.bottom
            anchors.topMargin: 15
            anchors.horizontalCenter: parent.horizontalCenter

            Label {
                x: 188
                width: 20
                height: parent.height
                anchors.verticalCenter: parent.verticalCenter

                color: "#525252"
                text: qsTr("연")
                font.pointSize: 12
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }

            Label {
                x: 293
                width: 20
                height: parent.height
                anchors.verticalCenter: parent.verticalCenter

                color: "#525252"
                text: qsTr("월")
                font.pointSize: 12
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }

            Label {
                x: 402
                width: 15
                height: 15
                anchors.verticalCenter: parent.verticalCenter

                color: "#525252"
                text: qsTr("일")
                font.pointSize: 12
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle {
            id: rectItem
            width: parent.width - 40
            height: 45
            anchors.top: rectSubtitle.bottom
            anchors.topMargin: 5
            anchors.horizontalCenter: parent.horizontalCenter

            Rectangle {
                id: lblSubtitle
                width: 60
                height: parent.height
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                color: "#002E4C"

                Label {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.verticalCenter: parent.verticalCenter

                    color: "#FFFFFF"
                    text: qsTr("일시")
                    font.pointSize: 17
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            ComboBoxComponent {
                id: cmbYear
                width: 130
                height: parent.height
                anchors.left: lblSubtitle.right
                anchors.leftMargin: 5
                anchors.verticalCenter: parent.verticalCenter
                popup.z: 100
                popup.height: 120

                currentIndex:1
                model: [ year-1, year,  year+1]
                font.pixelSize: 20
                onCurrentTextChanged: {
                    setSearchDateTime()
                }
            }

            ComboBoxComponent {
                id: cmbMonth
                width: 100
                height: parent.height
                anchors.left: cmbYear.right
                anchors.leftMargin: 5
                anchors.verticalCenter: parent.verticalCenter
                popup.z: 100
                popup.height: 200
                currentIndex: mon-1
                model: [ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 ,11, 12, "", "", "", ""]
                font.pixelSize: 20

                onCurrentTextChanged: {
                    setSearchDateTime()
                }
            }

            ComboBoxComponent {
                id: cmbDay
                width: 100
                height: parent.height
                anchors.left: cmbMonth.right
                anchors.leftMargin: 5
                anchors.verticalCenter: parent.verticalCenter
                popup.z: 100
                popup.height: 200
                currentIndex: day-1
                model: [1, 2, 3, 4, 5, 6, 7, 8, 9, 10
                        , 11, 12, 13, 14, 15, 16, 17, 18, 19, 20
                        , 21, 22, 23, 24, 25, 26, 27, 28, 29, 30
                        , 31]
                font.pixelSize: 20

                onCurrentTextChanged: {
                    setSearchDateTime()
                }
            }
        }

        ButtonComponent {
            id : btnSave
            width: 200
            height: 55
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
            anchors.horizontalCenter: parent.horizontalCenter
            btnNormalColor: "#002E4C"

            title: qsTr("검색")
            fontSize: 25
            onBtnClicked:
            {
                listViewCommModel.clear()
                monitorCommModel.initLastLine()
                monitorCommModel.readCommData(50)
                popupDate.visible = false
            }
        }
    }

    function setSearchDateTime()
    {
        var month = cmbMonth.currentText
        var day = cmbDay.currentText

        if(month.length === 1)
        {
            month = "0" + month
        }
        if(day.length === 1)
            day = "0" + day


        monitorCommModel.setSearchDate(cmbYear.currentText, month, day)
    }

}
