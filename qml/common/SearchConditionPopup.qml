import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../"
import "../common"
import "../common/GlobalConsts.js" as GConsts

PopupFrame {
    id : searchPopup

    property bool isCompleted: false

    property var dataType: 0
    property var hourVisible : false
    property var subTitle

    property int year: new Date().toLocaleString(Qt.locale("ko_KR"), "yyyy")
    property int mon: new Date().toLocaleString(Qt.locale("ko_KR"), "MM")
    property int day: new Date().toLocaleString(Qt.locale("ko_KR"), "dd")
    property int hour: new Date().toLocaleString(Qt.locale("ko_KR"), "hh")

    Component.onCompleted:
    {
        isCompleted = true;

        searchDataModel.setSelectedFacilityCode(cmbFacility.currentText.split("(")[1].slice(0, 5))
    }

    Rectangle{
        width: 600
        height: 330
        color: "#FFFFFF"
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter
        z:4

        //---------------------------------------------------------------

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
            id: rectRow1
            width: parent.width - 30
            height: 40
            anchors.top: lblTitle.bottom
            anchors.topMargin: 15
            anchors.horizontalCenter: parent.horizontalCenter

            Label {
                id: lblStack
                width: 60
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "굴뚝"
                font.pixelSize: 25
                background: Rectangle {
                    color: "#002E4C"
                }
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }

            ComboBoxComponent {
                id: cmbStack
                width: 215
                height: parent.height
                anchors.left: lblStack.right
                anchors.leftMargin: 5
                popup.z: 100
                popup.height: 160
                currentIndex: 0
                transformOrigin: Item.Center
                model: searchDataModel.stackCodeList
                contentItem: Text {
                    text: cmbStack.displayText
                    font.pixelSize: 20;
                    verticalAlignment: Text.AlignVCenter;
                    horizontalAlignment: Text.AlignHCenter;
                }

                onCurrentTextChanged: {
                    if(isCompleted)
                        searchDataModel.createCodeList(currentText)
                }
            }

            Label {
                id: lblItem
                width: 62
                height: parent.height
                anchors.left: cmbStack.right
                anchors.leftMargin: 5
                color: "#FFFFFF"
                text: "항목"
                background: Rectangle {
                    color: "#002E4C"
                }
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 25
                verticalAlignment: Text.AlignVCenter
            }

            ComboBoxComponent {
                id: cmbItemCode
                width: 215
                height: parent.height
                anchors.left: lblItem.right
                anchors.leftMargin: 5
                popup.z: 100
                popup.height: 160
                transformOrigin: Item.Center
                currentIndex:0
                model: searchDataModel.itemDescList
                contentItem: Text {
                    text: cmbItemCode.displayText
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter;
                    horizontalAlignment: Text.AlignHCenter;
                    elide: Text.ElideRight
                }

                onCurrentTextChanged: {
                    if(isCompleted)
                        searchDataModel.setSelectedItemCode(getItemDescToCode(currentText))
                }
            }
        }

        Rectangle {
            id: rectRow2
            width: parent.width - 30
            height: 40
            anchors.top: rectRow1.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter

            Label {
                id: lblFacility
                width: 62
                height: parent.height
                anchors.left: parent.left
                color: "#FFFFFF"
                text: "시설"
                background: Rectangle {
                    color: "#002E4C"
                }
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: 25
                verticalAlignment: Text.AlignVCenter
            }

            ComboBoxComponent {
                id: cmbFacility
                width: 500
                height: parent.height
                anchors.left: lblFacility.right
                anchors.leftMargin: 5
                popup.z: 100
                popup.height: 240
                transformOrigin: Item.Center
                currentIndex:0
                model: {
                    if (searchDataModel.facCodeList.length > 15)
                        searchDataModel.facCodeList
                    else
                    {
                        var tmpList = searchDataModel.facCodeList.slice()
                        // model 목록이 16개 이상일 때만 스크롤이 정상 작동한다
                        // 구버전 QT ComboBox 버그
                        for (var i=tmpList.length; i<16; i++)
                            tmpList.push("")
                        
                        tmpList
                    }
                }
                contentItem: Text {
                    text: cmbFacility.displayText
                    font.pixelSize: 20;
                    verticalAlignment: Text.AlignVCenter;
                    horizontalAlignment: Text.AlignHCenter;
                    elide: Text.ElideRight
                }
                onCurrentTextChanged: {
                    if(isCompleted)
                        searchDataModel.setSelectedFacilityCode(currentText.split("(")[1].slice(0, 5))
                }
            }
        }            

        Rectangle {
            id: rectRow3
            width: parent.width - 20
            height: 20
            anchors.top: rectRow2.bottom
            anchors.topMargin: 10
            anchors.horizontalCenter: parent.horizontalCenter

            Label {
                x: 193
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
                x: 313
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
                x: 435
                width: 15
                height: 15
                anchors.verticalCenter: parent.verticalCenter

                color: "#525252"
                text: qsTr("일")
                font.pointSize: 12
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }

            Label {
                x: 555
                width: 15
                height: 15
                anchors.verticalCenter: parent.verticalCenter

                color: "#525252"
                text: qsTr("시")
                font.pointSize: 12
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle {
            id: rectRow4
            width: parent.width - 30
            height: 40
            anchors.top: rectRow3.bottom
            anchors.topMargin: 5
            anchors.horizontalCenter: parent.horizontalCenter

            Rectangle {
                id: lblDate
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
                    font.pixelSize: 25
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }
            }

            ComboBoxComponent {
                id: cmbYear
                width: 140
                height: parent.height
                anchors.left: lblDate.right
                anchors.leftMargin: 5
                popup.z: 100
                popup.height: 120
                currentIndex:1
                model: [ year-1, year,  year+1 ]
                contentItem: Text {
                    text: cmbYear.displayText
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter;
                    horizontalAlignment: Text.AlignHCenter;
                }

                onCurrentTextChanged: {
                    setSearchDateTime()
                }
            }

            ComboBoxComponent {
                id: cmbMonth
                width: 115
                height: parent.height
                anchors.left: cmbYear.right
                anchors.leftMargin: 5
                popup.z: 100
                popup.height: 240
                currentIndex: mon-1
                // model 목록이 16개 이상일 때만 스크롤이 정상 작동한다
                // 구버전 QT ComboBox 버그
                model: [ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 ,11, 12, "", "", "", ""]
                contentItem: Text {
                    text: cmbMonth.displayText
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter;
                    horizontalAlignment: Text.AlignHCenter;
                }

                onCurrentTextChanged: {
                    setSearchDateTime()
                }
            }

            ComboBoxComponent {
                id: cmbDay
                width: 115
                height: parent.height
                anchors.left: cmbMonth.right
                anchors.leftMargin: 5
                popup.z: 100
                popup.height: 240
                currentIndex: day-1
                model: [1, 2, 3, 4, 5, 6, 7, 8, 9, 10
                        , 11, 12, 13, 14, 15, 16, 17, 18, 19, 20
                        , 21, 22, 23, 24, 25, 26, 27, 28, 29, 30
                        , 31]
                contentItem: Text {
                    text: cmbDay.displayText
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter;
                    horizontalAlignment: Text.AlignHCenter;
                }

                onCurrentTextChanged: {
                    setSearchDateTime()
                }
            }

            ComboBoxComponent {
                id: cmbHour
                width: 115
                height: parent.height
                anchors.left: cmbDay.right
                anchors.leftMargin: 5
                popup.z: 100
                popup.height: 240
                currentIndex: hour
                enabled: hourVisible
                model: [ 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23]
                contentItem: Text {
                    text: cmbHour.displayText
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter;
                    horizontalAlignment: Text.AlignHCenter;
                }

                onCurrentTextChanged: {
                    setSearchDateTime()
                }
            }
        }

        ButtonComponent {
            id : btnSave
            width: 280
            height: 56
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
            anchors.horizontalCenter: parent.horizontalCenter
            btnNormalColor: "#002E4C"

            title: qsTr("검색")
            fontSize: 25
            onBtnClicked:
            {
                searchDataModel.curStackIndex=cmbStack.currentIndex
                searchDataModel.readRecentData(dataType)
                searchPopup.visible = false
            }
        }
    }

    function setSearchDateTime()
    {
        var month = cmbMonth.currentText
        var day = cmbDay.currentText
        var hour = cmbHour.currentText

        if(month.length === 1)
        {
            month = "0" + month
        }
        if(day.length === 1)
            day = "0" + day
        if(hour.length === 1)
            hour = "0" + hour

        searchDataModel.setSearchDataTime(cmbYear.currentText, month, day, hour)
    }
}
