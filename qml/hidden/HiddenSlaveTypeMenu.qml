import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"

Page {
    id: stack
    objectName: "HiddenSlaveTypeMenu"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("SLAVE TYPE 설정")

    property string  prevPage

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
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

        // ----------------------------------------------------------------------------------
        ButtonComponent{
            x:118
            y:100
            width:564
            height:50
            title : qsTr("MODBUS - 115200")
            fontSize: 20
            btnNormalColor: (hiddenInitModel.getSlaveBoardType()===0)?"#002E4C":"#BDBDBD"
            onBtnClicked: {
                hiddenInitModel.setSlaveBoardType(0);
            }
        }

        ButtonComponent{
            x:118
            y:174
            width:564
            height:50
            title : qsTr("MODBUS - 9600")
            btnNormalColor: (hiddenInitModel.getSlaveBoardType()===1)?"#002E4C":"#BDBDBD"
            fontSize: 20
            onBtnClicked: {
                hiddenInitModel.setSlaveBoardType(1);
            }
        }

        ButtonComponent {
            x: 118
            y: 248
            width: 564
            height: 50
            fontSize: 20
            title: qsTr("SIGNAL - 9600")
            btnNormalColor: (hiddenInitModel.getSlaveBoardType()===2)?"#002E4C":"#BDBDBD"
            onBtnClicked: {
                hiddenInitModel.setSlaveBoardType(2);
            }
        }

//        ButtonComponent {
//            x: 118
//            y: 319
//            width: 564
//            height: 50
//            fontSize: 20
//            title: qsTr("SLAVE TYPE V.3")
//            btnNormalColor: (hiddenInitModel.getSlaveBoardType()===3)?"#002E4C":"#BDBDBD"
//            onBtnClicked: {
//                hiddenInitModel.setSlaveBoardType(3);
//            }
//        }
    }

    footer: Footer{}
}
