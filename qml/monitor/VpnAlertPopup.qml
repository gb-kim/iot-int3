import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

PopupFrame {
    id : vpnAlertPopup

    property var title: qsTr("title")
    property var modelsize: 0
    property var descList
    property var codeList

    property var ctxId

    touchEnabled: false

    Rectangle{
        x:67
        y:47
        width: 678
        height: 386
        color: "black"
        border.color : "white"
        border.width : 2
        z:2

        Label {
            x: 146
            y: 8
            width: 386
            height: 50
            color: "white"
            text: "VPN 통신 알람"
            font.bold: true
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.pixelSize: 25
        }

        Label {
            x: 13
            y: 64
            width: 648
            height: 165
            color: "#2f2f2f"
            //                text: "PC를 이용하여 그린링크 접속 후 \n[사업장관리 - 배출구정보관리]로 진입하여 설치 된 \nXGATE의 IP와 사업장의 IP가 동일한지 반드시 확인하십시오."
            text : "VPN 연결 성공!!"
            background: Rectangle {
                color: "white"
            }
            font.pixelSize: 50
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }

        Label {
            x: 13
            y: 235
            width: 648
            height: 58
            color: "gray"
            text: "XGATE IP : " + networkSettingModel.localIp
            font.pixelSize: 30
            font.bold: true
            background: Rectangle {
                color: "#FFFFFF"
            }
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
    }

    ButtonComponent {
        id : btnMeasureType
        x: 79
        y: 359
        width: 652
        height: 61
        z:2
        title: qsTr("부속기기 연결 확인")
        anchors.rightMargin: 0
        anchors.leftMargin: 650
        fontSize: 25
        onBtnClicked:
        {
//                networkSettingModel.setVpnPopupStatus(true)
            vpnAlertPopup.close()
            stack.StackView.view.push(GConsts.SCREEN_FACTORY_MAIN_DIAGRAM)
        }
    }
}
