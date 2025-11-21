import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "../"
import "./popup"

Page {
    id: stack
    objectName: "stackSetting"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("굴뚝 설정")

    property string  prevPage
    property string curStack: ""

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        systemSettingModel.loadSystemInfo()
        stackSettingModel.loadStackInfo();
        loadComponent();
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
        stackSettingModel.resetIndex()
    }

    Connections{
        target: stackSettingModel
        onCurStackIndexChanged:
        {
            loadComponent()
        }
    }

    CheckPassword{
        id : checkPassword
        visible: false
        z:5
        onSigPasswordOk: {
            stackSettingModel.deleteItemsStack()
            stackSettingModel.modifyItemsStack()
            stackSettingModel.saveData();
            confirmPopup.isNotice = true
            confirmPopup.what = qsTr("설정이 저장되었습니다.")
            confirmPopup.open()
        }
    }

    PopupKeyboard{
        id: popupKeyboard
        visible: false
    }

    ConfirmPopup {
        id: confirmPopup

        onSigIsOk: {
            switch (confirmPopup.identifier)
            {
            case 0:  // 굴뚝 코드 변경
                stackSettingModel.modifyStackFrom()
                stackSettingModel.stackCode = txtStackCode.innerTxt
                loadComponent()
                stackSettingModel.modifyStackTo()
                break;
            case 1:  // 굴뚝 삭제
                stackSettingModel.deleteStack()
                break;
            }
        }

        onSigIsCanceled: {
            switch (confirmPopup.identifier)
            {
            case 0:  // 굴뚝 코드 변경
                txtStackCode.innerTxt = curStack
                break;
            }
        }
    }

    header: Header{}

    BodyFrame {
        TitleFrame {
            id: titleFrame
            subject: title
        }

        Rectangle {
            id: contentFrame
            anchors.top: titleFrame.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            width: 450
            height: 265

            Rectangle {
                id: rectCompany
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.topMargin: 5
                width: parent.width
                height: 35

                Label {
                    id: lblCompanyCode
                    width: 225
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "사업장 코드"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                }

                Label {
                    id: txtCompanyCode
                    anchors.right: parent.right
                    width: 225
                    height: parent.height
                    font.pixelSize: 20
                    color: "#002E4C"
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    text : systemSettingModel.companyCode
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                }
            }

            // ------------------------------------------------------------
            Rectangle {
                id: rectStackCode
                anchors.left: parent.left
                anchors.top: rectCompany.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 35

                Label {
                    id : lblStackCode
                    width: 225
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "굴뚝 번호"
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    background: Rectangle {
                        color: "#002E4C"
                    }
                }

                TextFieldComponent {
                    id: txtStackCode
                    anchors.right: parent.right
                    width: 225
                    height: parent.height
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    innerTxt : ""
                    color: "#002E4C"

                    property var isUsed: false

                    onClicked: {
                        curStack = txtStackCode.innerTxt
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 3
                        popupKeyboard.context_id = txtStackCode
                        isUsed = stackSettingModel.checkItemsStack()
                    }

                    onInnerTextChanged: {
                        if(popupKeyboard.context_id === txtStackCode)
                        {
                            if(isUsed)
                            {
                                isUsed = false
                                confirmPopup.isNotice = false
                                confirmPopup.identifier = 0
                                confirmPopup.what = qsTr("해당 굴뚝을 사용하고 있는\n항목도 같이 변경됩니다.")
                                confirmPopup.how = qsTr("그래도 변경")
                                confirmPopup.popupWidth = 450
                                confirmPopup.open()
                            }
                            else
                            {
                                stackSettingModel.stackCode = txtStackCode.innerTxt
                                loadComponent()
                            }
                        }
                    }
                }
            }

            Rectangle {
                id: rectTfdt
                anchors.left: parent.left
                anchors.top: rectStackCode.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 35

                Label {
                    width: 225
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "미전송"
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    background: Rectangle {
                        color: "#002E4C"
                    }
                }

                TextFieldComponent {
                    id: txtTfdt
                    width: 225
                    height: parent.height
                    anchors.right: parent.right
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    innerTxt : ""
                    color: "#002E4C"

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 4
                        popupKeyboard.context_id = txtTfdt
                    }

                    onInnerTextChanged: {
                        if(popupKeyboard.context_id === txtTfdt)
                            stackSettingModel.tfdtTime = txtTfdt.innerTxt
                    }
                }
            }
            // ------------------------------------------------------------
            Rectangle {
                id: rectDischargeTime
                anchors.left: parent.left
                anchors.top: rectTfdt.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 35

                Label {
                    width: 225
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "가동유예"
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                }

                TextFieldComponent {
                    id: txtDischargeTime
                    width: 225
                    height: parent.height
                    anchors.right: parent.right
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    innerTxt : ""
                    color: "#002E4C"

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 3
                        popupKeyboard.context_id = txtDischargeTime
                    }

                    onInnerTextChanged: {
                        if(popupKeyboard.context_id === txtDischargeTime)
                            stackSettingModel.dischargeTime = txtDischargeTime.innerTxt
                    }
                }
            }

            // ------------------------------------------------------------
            Rectangle {
                id: rectPreventTime
                anchors.left: parent.left
                anchors.top: rectDischargeTime.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 35

                Label {
                    width: 225
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "방지유예"
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    verticalAlignment: Text.AlignVCenter
                }

                TextFieldComponent {
                    id: txtPreventTime
                    width: 225
                    height: parent.height
                    anchors.right: parent.right
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    innerTxt : ""
                    color: "#002E4C"

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 3
                        popupKeyboard.context_id = txtPreventTime
                    }
                    
                    onInnerTextChanged: {
                        if(popupKeyboard.context_id === txtPreventTime)
                            stackSettingModel.preventTime = txtPreventTime.innerTxt
                    }
                }
            }

            // ------------------------------------------------------------
            Rectangle {
                id: rectSendMode
                anchors.left: parent.left
                anchors.top: rectPreventTime.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 35

                Label {
                    width: 225
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "전송모드"
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                }

                ComboBoxComponent {
                    id: cmbSendMode
                    width: 225
                    height: parent.height
                    anchors.right: parent.right
                    popup.height: 120
                    background: Rectangle {
                        color: "#EAEAEA"
                    }

                    contentItem: Text {
                        text: parent.displayText
                        font.pixelSize: 20;
                        verticalAlignment: Text.AlignVCenter;
                        horizontalAlignment: Text.AlignHCenter;
                        color: "#002E4C"
                    }

                    transformOrigin: Item.Center
                    currentIndex:stackSettingModel.sendMode
                    model: ["30분", "5분/30분", "5분"]
                    onCurrentTextChanged:
                    {
                        stackSettingModel.sendMode = cmbSendMode.currentIndex
                    }
                }
            }
        }

        Image {
            id: imgLeftArrow
            anchors.left: parent.left
            anchors.leftMargin: 100
            anchors.verticalCenter: parent.verticalCenter
            z:5
            source: "qrc:/img/arrow_left.png"

            property bool isCanceled: false
            
            visible: (stackSettingModel.curMode != "XGATE" && stackSettingModel.curStackIndex !== 0)?true:false
            MouseArea{
                x: -20
                y: -40
                width: 80
                height: 80
                anchors.rightMargin: -32
                anchors.topMargin: -40
                anchors.bottomMargin: -63
                anchors.leftMargin: -28
                anchors.fill: parent

                onPressed: {
                    imgLeftArrow.isCanceled = false
                    parent.source = "qrc:/img/arrow_left_clicked.png"
                }
                onReleased: {
                    if(!imgLeftArrow.isCanceled)
                        stackSettingModel.goToPrevStack()
                    parent.source = "qrc:/img/arrow_left.png"
                }
                onExited: {
                    imgLeftArrow.isCanceled = true
                }
            }
        }

        Image {
            id: imgRightArrow
            anchors.right: parent.right
            anchors.rightMargin: 100
            anchors.verticalCenter: parent.verticalCenter
            z:5
            source: "qrc:/img/arrow_right.png"

            property bool isCanceled: false

            visible: (stackSettingModel.curMode != "XGATE" && stackSettingModel.curStackIndex !== 3)?true:false
            MouseArea{
                x: -10
                y: -40
                width: 80
                height: 80
                anchors.rightMargin: -31
                anchors.bottomMargin: -64
                anchors.leftMargin: -32
                anchors.topMargin: -41
                anchors.fill: parent

                onPressed: {
                    imgRightArrow.isCanceled = false
                    parent.source = "qrc:/img/arrow_right_clicked.png"
                }
                onReleased: {
                    if(!imgRightArrow.isCanceled)
                        stackSettingModel.goToNextStack()
                    parent.source = "qrc:/img/arrow_right.png"
                }
                onExited: {
                    imgRightArrow.isCanceled = true
                }
            }
        }

        Rectangle {
            id: rectBtn
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: contentFrame.bottom
            anchors.topMargin: 20
            width: 310
            height: 40

            ButtonComponent {
                id : btnDelete
                width: 150
                height: parent.height
                anchors.left: parent.left
                title: qsTr("삭제")
                btnNormalColor: "#EAEAEA"
                normalTxtColor: "#002E4C"
                btnPressedColor: "#002E4C"
                pressedTxtColor: "#FFFFFF"
                fontSize: 25
                onBtnClicked:
                {
                    var isUsed = stackSettingModel.checkItemsStack()
                    if(isUsed)
                    {
                        confirmPopup.isNotice = false
                        confirmPopup.identifier = 1
                        confirmPopup.what = qsTr("해당 굴뚝을 사용하고 있는\n항목도 같이 삭제됩니다.")
                        confirmPopup.how = qsTr("그래도 삭제")
                        confirmPopup.popupWidth = 450
                        confirmPopup.open()
                    }
                    else
                        stackSettingModel.deleteStack()
                }
            }

            ButtonComponent {
                id : btnSave
                width: 150
                height: parent.height
                anchors.right: parent.right
                title: qsTr("저장")
                btnNormalColor: "#EAEAEA"
                normalTxtColor: "#002E4C"
                btnPressedColor: "#002E4C"
                pressedTxtColor: "#FFFFFF"
                fontSize: 25
                onBtnClicked:
                {
                    checkPassword.open()
                }
            }
        }
    }

    footer: Footer{}

    function loadComponent()
    {
        txtStackCode.innerTxt = stackSettingModel.stackCode

        if(stackSettingModel.curMode != "XGATE")
            lblStackCode.text = "굴뚝번호(" + (stackSettingModel.curStackIndex + 1) + "/4)"
        else
            lblStackCode.text = "굴뚝번호"

        if(txtStackCode.innerTxt !== "")
        {
            var tfdtTime = stackSettingModel.tfdtTime
            var disTime = stackSettingModel.dischargeTime
            var prvTime = stackSettingModel.preventTime
            var sendMode = stackSettingModel.sendMode
            txtTfdt.innerTxt = tfdtTime
            txtDischargeTime.innerTxt = disTime
            txtPreventTime.innerTxt = prvTime
            cmbSendMode.currentIndex = sendMode
        }
        else
        {
            txtTfdt.innerTxt = ""
            txtDischargeTime.innerTxt = ""
            txtPreventTime.innerTxt = ""
            cmbSendMode.currentIndex = 0
        }
    }
}
