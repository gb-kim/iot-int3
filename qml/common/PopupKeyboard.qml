import QtQuick 2.0
import QtQuick.Controls 2.0
//import QtQuick.VirtualKeyboard 2.0
//import QtQuick.VirtualKeyboard.Settings 2.0

import "../common"
import "../common/GlobalConsts.js" as GConsts

PopupFrame {
    id: keyboardPopup

    property bool checkContext: false
    property bool isAnalogSetting: false
    property var analogSettingContext

    signal popupKeyboardClosed(int id, int sub_id)

    Component.onCompleted: {
        textField.focus = false
        prevText = textField.innerTxt
    }

    Component.onDestruction: {
        //        console.log("popup keyboard is destroyed")
    }

    onBtnClicked: {
        textField.innerTxt = ""
        keyboardPopup.close()
    }

    // closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutsideParent

    property alias context_txt: textField.innerTxt
    property alias context_echoMode: textField.echoMode

    property var     context_id
    property string  prevText
    property int     item_id
    property int     item_sub_id
    property int     max_text_count: 1000
    property int     type: 0

    Rectangle {
        width: 590
        height: 330
        anchors.verticalCenter: parent.verticalCenter
        anchors.horizontalCenter: parent.horizontalCenter
        color: "transparent"

        TextFieldComponent {
            id: textField
            width: parent.width
            height: 50
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            txtSize: 35
            color: "#002E4C"

            onClicked: {
                focus = false
            }

            onAccepted: {
                if (textField.innerTxt != "")
                {
                    prevText = textField.innerTxt
                    if (checkContext)
                    {
                        context_id.contextTxt = textField.innerTxt
                        checkContext = false
                    }
                    else
                    {
                        context_id.innerTxt = textField.innerTxt
                        if (isAnalogSetting)
                        {
                            isAnalogSetting = false
                            var val = parseFloat(textField.innerTxt).toFixed(2)
                            context_id.innerTxt = val
                            analogSettingContext.ofstTxt = val
                        }
                    }
                    keyboardPopup.close()
                    popupKeyboardClosed(item_id, item_sub_id)
                }
            }
        }

        Rectangle {
            id: rectKeypad
            width: parent.width
            height: implicitHeight
            anchors.left: parent.left
            anchors.top: textField.bottom
            anchors.topMargin: 20

            Grid{
                id : gridKeypad
                rows: 2
                columns: 5
                spacing: 10
                width: 490
                height: implicitHeight
                anchors.left: parent.left

                Repeater
                {
                    id: repeaterNumber
                    model: 10
                    ButtonComponent{
                        width: 90
                        height: 85
                        title : index
                        btnNormalColor: "#EAEAEA"
                        normalTxtColor: "#002E4C"
                        btnPressedColor: "#002E4C"
                        pressedTxtColor: "#FFFFFF"
                        fontSize: 30
                        onBtnClicked: {
                            textField.innerTxt = textField.innerTxt + index
                        }
                    }
                }
            }

            ButtonComponent{
                id: btnDot
                width: 90
                height: (type===2)?85:180
                anchors.left: gridKeypad.right
                anchors.leftMargin: 10
                title : {
                    if(type === 0 || (type === 2))
                        qsTr(".")
                    else
                        qsTr("-")
                }
                btnNormalColor: "#EAEAEA"
                normalTxtColor: "#002E4C"
                btnPressedColor: "#002E4C"
                pressedTxtColor: "#FFFFFF"
                fontSize: 30
                onBtnClicked: {
                    if (type === 0 || type === 2)
                        textField.innerTxt = textField.innerTxt + "."
                    else
                    {
                        if (type === 4)
                        {
                            textField.innerTxt = textField.innerTxt + "-"
                        }
                        else
                        {
                            if(textField.innerTxt.substring(0, 1) === "-")
                                textField.innerTxt = textField.innerTxt.substring(1, textField.txtLen)
                            else
                                textField.innerTxt = "-" + textField.innerTxt
                        }
                    }
                }
            }

            ButtonComponent{
                id: btnMinus
                width: 90
                height: 85
                anchors.left: gridKeypad.right
                anchors.leftMargin: 10
                anchors.top: btnDot.bottom
                anchors.topMargin: 10
                title : qsTr("-")
                btnNormalColor: "#EAEAEA"
                normalTxtColor: "#002E4C"
                btnPressedColor: "#002E4C"
                pressedTxtColor: "#FFFFFF"
                fontSize: 30
                visible: (type === 2)?true:false
                onBtnClicked: {
                    if(textField.innerTxt.substring(0, 1) === "-")
                        textField.innerTxt = textField.innerTxt.substring(1, textField.txtLen)
                    else
                        textField.innerTxt = "-" + textField.innerTxt
                }
            }
        }

        Rectangle {
            id : rectBtn
            width: parent.width
            height: 60
            anchors.left: parent.left
            anchors.bottom: parent.bottom
            color: "transparent"

            ButtonComponent{
                width: 290
                height: parent.height
                anchors.left: parent.left
                title : qsTr("Delete")
                btnPressedColor: "#EAEAEA"
                pressedTxtColor: "#002E4C"
                fontSize: 40
                onBtnClicked: {
                    textField.innerTxt = textField.innerTxt.substring(0, textField.txtLen - 1)
                }

                onBtnPressedAndHold: {
                    textField.innerTxt = ""
                }
            }

            ButtonComponent{
                width: 290
                height: parent.height
                anchors.right: parent.right
                title : qsTr("OK")
                btnPressedColor: "#EAEAEA"
                pressedTxtColor: "#002E4C"
                fontSize: 40
                onBtnClicked: {
                    if (textField.innerTxt != "")
                    {
                        prevText = textField.innerTxt
                        if (checkContext)
                        {
                            context_id.contextTxt = textField.innerTxt
                            checkContext = false
                        }
                        else
                        {
                            context_id.innerTxt = textField.innerTxt
                            if (isAnalogSetting)
                            {
                                isAnalogSetting = false
                                var val = parseFloat(textField.innerTxt).toFixed(2)
                                context_id.innerTxt = val
                                analogSettingContext.ofstTxt = val
                            }

                        }
                        keyboardPopup.close()
                        popupKeyboardClosed(item_id, item_sub_id)
                    }
                }
            }
        }
    }
}
