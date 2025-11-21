import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0
import ItemSettingModel 1.0

import "../common/GlobalConsts.js" as GConsts
import "../common"
import "./delegate"
import "./popup"
import "../"

Page {
    id: stack
    objectName: "itemSetting"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("항목 설정")

    property string  prevPage
    property var itemCodeList:[]
    property var itemDescList:[]

    property var stackList:[]
    property var modbusAddrList:[]
    property var modbusChList: {
        if (isMainBoard)
            ["AI-1", "AI-2", "AI-3", "AI-4", "AI-5", "AI-6", "AI-7", "AI-8"];
        else
        {
            switch (slaveType)
            {
            case 0:
                ["CT-0", "CT-1", "CT-2", "CT-3",
                "CT-4", "CT-5", "CT-6", "CT-7",
                "Rtd(mA)-8", "CT(mA)-9"];
                break;
            case 1:
                ["CT-1", "CT-2", "CT-3", "CT-4",
                "CT-5", "CT-6", "CT-7", "CT-8",
                "AI-1", "AI-2", "AI-3", "AI-4",
                "AI-5", "AI-6", "AI-7", "AI-8"];
                break;
            case 2:
                ["CT-1", "CT-2", "CT-3", "CT-4",
                "CT-5", "CT-6", "CT-7", "CT-8",
                "CT-9", "CT-10", "CT-11", "CT-12",
                "AI-1", "AI-2", "AI-3", "AI-4"];
                break;
            case 3:
                ["AI-1", "AI-2", "AI-3", "AI-4",
                "AI-5", "AI-6", "AI-7", "AI-8",
                "AI-9", "AI-10", "AI-11", "AI-12",
                "AI-13", "AI-14", "AI-15", "AI-16"];
                break;
            }
        }
    }

    property var facType
    property var verType
    property int slaveType: itemSettingModel.slaveType
    property bool isMainBoard: itemSettingModel.commType == 0

    // Using for preventing QT bug
    property bool isMoved: true
    property bool isLoaded: true
    property bool userControl: false
    property bool loadModbusCh: false

    Component.onCompleted: {
        prevPage = stackView.get(stack.StackView.index - 1).objectName
        commonModel.pageName = objectName
        console.log("[onCompleted] page:", commonModel.pageName)
        verType = hiddenInitModel.currentPrograme()  // 0: 구형보드, 1: 신형보드, 2: 교대운전

        itemSettingModel.loadItems()
        itemCodeList = itemSettingModel.getCurItemCodeList(itemSettingModel.drvMode)
        itemDescList = itemSettingModel.getCurItemDescList(itemSettingModel.drvMode)
        stackList = itemSettingModel.stackList
        modbusAddrList = itemSettingModel.modbusAddrList

        loadComponent()
    }

    Component.onDestruction: {
        commonModel.pageName = prevPage
        console.log("[onDestruction] return page: ", commonModel.pageName)
        // itemSettingModel.clearItems()
        itemSettingModel.resetIndex()
    }

    Connections{
        target: itemSettingModel

        onItemDescListChanged: {
            itemCodeList = itemSettingModel.getCurItemCodeList(itemSettingModel.drvMode)
            itemDescList = itemSettingModel.getCurItemDescList(itemSettingModel.drvMode)

            itemPopup.modelsize = itemCodeList
            itemPopup.descList = itemDescList
            itemPopup.codeList = itemCodeList
        }

        onCurIndexChanged:
        {
            loadComponent()
        }
    }

    CheckPassword{
        id : checkPassword
        visible: false
        z:10
        onSigPasswordOk: {
            itemSettingModel.saveItem()
            confirmPopup.isNotice = true
            confirmPopup.what = qsTr("설정이 저장되었습니다.")
            confirmPopup.open()
        }
    }

    PopupKeyboard{
        id:popupKeyboard
        z:10
        visible: false
    }

    FacilityPopup{
        id: facilityPopup
        z:10
        visible: false
    }

    FacilityDetailPopup{
        id: facilityDetailPopup
        z:10
        visible: false

        onVisibleChanged: {
            if (!visible) {
                header.visible = true
                footer.visible = true
            }
        }
    }

    ItemPopup{
        id: itemPopup
    }

    ItemRepPopup{
        id: itemRepPopup
        z:10
        visible: false

        onVisibleChanged: {
            if (!visible) {
                header.visible = true
                footer.visible = true
            }
        }
    }

    ItemWarningPopup{
        id: itemWarningPopup
        z:10
        visible: false
    }

    ConfirmPopup {
        id: confirmPopup
    }

    header: Header{}

    BodyFrame {
        TitleFrame {
            id: titleFrame
            subject: title  + " ( " + (itemSettingModel.curIndex+1) + " / " + itemSettingModel.totalCnt +" )"
        }

        Rectangle {
            id: contentFrame
            anchors.top: titleFrame.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            width: 550
            height: 275

            Rectangle {
                id: rectStack
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.topMargin: 5
                width: parent.width
                height: 30

                Label {
                    width: 100
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "굴뚝번호"
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                }

                ComboBoxComponent {
                    id: cmbStack
                    width: 440
                    height: parent.height
                    anchors.right: parent.right
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    contentItem: Text {
                        text: parent.displayText
                        font.pixelSize: 18
                        verticalAlignment: Text.AlignVCenter;
                        horizontalAlignment: Text.AlignHCenter;
                        color: "#FFFFFF"
                    }

                    transformOrigin: Item.Center
                    model: stackList
                    currentIndex: 0
                    onCurrentIndexChanged: {
                        if(cmbStack.currentIndex !== -1)
                            itemSettingModel.stackIdx = cmbStack.currentIndex
                    }
                }
            }

            Rectangle {
                id: rectFacility
                anchors.left: parent.left
                anchors.top: rectStack.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 30

                Label {
                    id: lblFacility
                    width: 100
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "시설"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }

                ButtonComponent {
                    id: btnFacility
                    width: 100
                    height: parent.height
                    anchors.left: lblFacility.right
                    anchors.leftMargin: 10
                    btnNormalColor: "#EAEAEA"
                    normalTxtColor: "#002E4C"
                    btnPressedColor: "#002E4C"
                    pressedTxtColor: "#FFFFFF"
                    title: {
                        if(facType === 0)
                            btnFacility.title = qsTr("배출시설")
                        else if(facType === 1)
                            btnFacility.title = qsTr("방지시설")
                        else if(facType === 2)
                            btnFacility.title = qsTr("송풍시설")
                        else
                            btnFacility.title = qsTr("시설선택")
                    }
                    fontSize: 20
                    onBtnClicked: {
                        facilityPopup.ctxId = btnFacility
                        facilityPopup.open()
                    }
                }

                TextFieldComponent {
                    id: txtFacNumber2
                    width: 60
                    height: parent.height
                    anchors.left: btnFacility.right
                    anchors.leftMargin: 10
                    innerTxt: itemSettingModel.facNumber2
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    color: "#002E4C"

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 2
                        popupKeyboard.type = 4
                        popupKeyboard.context_id = txtFacNumber2
                    }

                    onInnerTextChanged: {
                        itemSettingModel.facNumber2 = txtFacNumber2.innerTxt
                    }
                }

                Label {
                    id: lblFacilityCode
                    width: 100
                    height: parent.height
                    anchors.left: txtFacNumber2.right
                    anchors.leftMargin: 10
                    color: "#FFFFFF"
                    text: "시설코드"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }


                ButtonComponent {
                    id: btnFacilityCode
                    width: 70
                    height: parent.height
                    anchors.left: lblFacilityCode.right
                    anchors.leftMargin: 10
                    fontSize: 20
                    title: itemSettingModel.facCode
                    btnNormalColor: "#EAEAEA"
                    normalTxtColor: "#002E4C"
                    btnPressedColor: "#002E4C"
                    pressedTxtColor: "#FFFFFF"
                    onBtnClicked: {
                        facilityDetailPopup.ctxId = btnFacilityCode

                        if(facType === 0)
                            facilityDetailPopup.title = qsTr("배출시설")
                        else if(facType === 1)
                            facilityDetailPopup.title = qsTr("방지시설")
                        else if(facType === 2)
                            facilityDetailPopup.title = qsTr("송풍시설")

                        facilityDetailPopup.open()
                    }

                    onTitleChanged: {
                        itemSettingModel.facCode = btnFacilityCode.title
                        checkItemCode()
                    }
                }

                TextFieldComponent {
                    id: txtFacNumber
                    width: 70
                    height: parent.height
                    anchors.left: btnFacilityCode.right
                    anchors.leftMargin: 10
                    innerTxt: itemSettingModel.facNumber
                    font.pixelSize: 20
                    horizontalAlignment: Text.AlignHCenter
                    color: "#002E4C"

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 2
                        popupKeyboard.type = 0
                        popupKeyboard.context_id = txtFacNumber
                    }

                    // onTextChanged: {
                    onInnerTextChanged: {
                        itemSettingModel.facNumber = txtFacNumber.innerTxt
                        checkItemCode()
                    }
                }
            }

            Rectangle {
                id: rectItem
                anchors.left: parent.left
                anchors.top: rectFacility.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 30

                Label {
                    id: lblItem
                    width: 100
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "항목"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }

                ComboBoxComponent {
                    id: cmbDrvMode
                    width: 170
                    height: parent.height
                    anchors.left: lblItem.right
                    anchors.leftMargin: 10
                    popup.height: 80
                    visible: (verType >= 2) ? true:false
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                    contentItem: Text {
                        text: parent.displayText
                        font.pixelSize: 18
                        verticalAlignment: Text.AlignVCenter;
                        horizontalAlignment: Text.AlignHCenter;
                        color: "#002E4C"
                    }

                    transformOrigin: Item.Center
                    model: ["일반운전", "교대운전"]
                    currentIndex: 0

                    onCurrentIndexChanged: {
                        itemSettingModel.drvMode = cmbDrvMode.currentIndex
                        syncItemCode()
                    }
                }

                ButtonComponent {
                    id: btnItem
                    width: (verType >= 2) ? 260:440
                    height: parent.height
                    anchors.left: (verType >= 2) ? cmbDrvMode.right : lblItem.right
                    anchors.leftMargin: 10
                    fontSize: 20
                    btnNormalColor: "#EAEAEA"
                    normalTxtColor: "#002E4C"
                    btnPressedColor: "#002E4C"
                    pressedTxtColor: "#FFFFFF"
                    onBtnClicked: {
                        itemPopup.ctxId = btnItem
                        itemPopup.title = qsTr("항목 선택")
                        itemPopup.modelsize = itemCodeList
                        itemPopup.descList = itemDescList
                        itemPopup.codeList = itemCodeList
                        itemPopup.open()
                    }

                    onTitleChanged: {
                        itemSettingModel.itemCode = title
                        checkItemCode()
                    }

                    Row {
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.bottom

                        Text {
                            id: altDrvWarning
                            text: ""
                            font.pixelSize: 10
                            font.bold: true
                            color: "#FF0000"
                            verticalAlignment: Text.AlignVCenter
                            horizontalAlignment: Text.AlignHCenter
                            visible: false
                        }
                    }
                }
            }

            Rectangle {
                id: rectInputType
                anchors.left: parent.left
                anchors.top: rectItem.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 30

                ComboBoxComponent {
                    id: cmbInputType
                    width: 150
                    height: parent.height
                    anchors.left: parent.left
                    popup.height: 80
                    background: Rectangle {
                        color: "#002E4C"
                        radius: 25
                    }
                    indicatorSource: "qrc:/img/indicator_down_white.png"
                    contentItem: Text {
                        text: parent.displayText
                        font.pixelSize: 20
                        verticalAlignment: Text.AlignVCenter;
                        horizontalAlignment: Text.AlignHCenter;
                        color: "#FFFFFF"
                    }

                    transformOrigin: Item.Center
                    model: ["Analog", "MODBUS"] // , "RTD", "TC"
                    currentIndex: 0
                    onCurrentIndexChanged: {
                        itemSettingModel.commType = cmbInputType.currentIndex

                        if (!isMoved)
                        {
                            if (cmbInputType.currentIndex==1 && itemSettingModel.modbusAddr=="")
                            {
                                itemSettingModel.modbusAddrIdx = 0
                                itemSettingModel.channel = "0"

                                userControl = true
                                cmbModbusAddress.currentIndex = 0
                                cmbModbusCh.currentIndex = 0
                            }
                            if (cmbInputType.currentIndex==0 && itemSettingModel.modbusAddr!="")
                            {
                                itemSettingModel.modbusAddrIdx = -1  // set empty("")
                                itemSettingModel.channel = "1"

                                cmbAnalogChannel.currentIndex = 0
                            }
                        }
                    }
                }

                ComboBoxComponent {
                    id: cmbAnalogChannel
                    width: 390
                    height: parent.height
                    anchors.left: cmbInputType.right
                    anchors.leftMargin: 10
                    popup.height: 200
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                    contentItem: Text {
                        text: parent.displayText
                        font.pixelSize: 18
                        verticalAlignment: Text.AlignVCenter;
                        horizontalAlignment: Text.AlignHCenter;
                        color: "#002E4C"
                    }

                    transformOrigin: Item.Center
                    // model 목록이 16개 이상일 때만 스크롤이 정상 작동한다
                    // 구버전 QT ComboBox 버그
                    model: ["AI-1", "AI-2", "AI-3", "AI-4", "AI-5", "AI-6", "AI-7", "AI-8", "", "", "", "", "", "", "", ""]
                    currentIndex: 0
                    visible: (cmbInputType.currentIndex==1)?false:true
                    
                    onCurrentIndexChanged: {
                        if(cmbAnalogChannel.currentIndex !== -1 && cmbInputType.currentIndex !== 1)
                        {
                            if (!isMoved)
                                itemSettingModel.channel = model[currentIndex].split("-")[1]
                        }
                    }
                }

                ComboBoxComponent {
                    id: cmbModbusAddress
                    width: 190
                    height: parent.height
                    anchors.left: cmbInputType.right
                    anchors.leftMargin: 10
                    popup.height: 200
                    background: Rectangle {
                        color: "#EAEAEA"
                    }
                    
                    contentItem: Text {
                        text: parent.displayText
                        font.pixelSize: 18
                        verticalAlignment: Text.AlignVCenter;
                        horizontalAlignment: Text.AlignHCenter;
                        color: "#002E4C"
                    }

                    transformOrigin: Item.Center
                    model: {
                        if (modbusAddrList.length > 15)
                            modbusAddrList
                        else
                        {
                            var tmpList = modbusAddrList.slice()
                            // model 목록이 16개 이상일 때만 스크롤이 정상 작동한다
                            // 구버전 QT ComboBox 버그
                            for (var i=tmpList.length; i<16; i++)
                                tmpList.push("")

                            tmpList
                        }
                    }
                    currentIndex: 0
                    visible: (cmbInputType.currentIndex == 1)?true:false
                    onCurrentIndexChanged: {
                        if((model[currentIndex] !== "") && (cmbModbusAddress.currentIndex !== -1))
                        {
                            itemSettingModel.modbusAddrIdx = cmbModbusAddress.currentIndex
                            if (!isMoved)
                            {
                                userControl = true
                                cmbModbusCh.currentIndex = 0
                            }
                        }
                    }
                }

                ComboBoxComponent {
                    id: cmbModbusCh
                    width: 190
                    height: parent.height
                    anchors.left: cmbModbusAddress.right
                    anchors.leftMargin: 10
                    popup.height: 200
                    background: Rectangle {
                        color: "#EAEAEA"
                    }

                    Connections {
                        target: cmbModbusCh.popup

                        onVisibleChanged: {
                            if (cmbModbusCh.popup.visible)
                                userControl = true
                        }
                    }

                    contentItem: Text {
                        id: txtModbusCh
                        text: parent.displayText
                        font.pixelSize: 18
                        verticalAlignment: Text.AlignVCenter;
                        horizontalAlignment: Text.AlignHCenter;
                        color: "#002E4C"
                    }

                    transformOrigin: Item.Center
                    model: {
                        if (modbusChList.length > 15)
                            modbusChList
                        else
                        {
                            var tmpList = modbusChList
                            // model 목록이 16개 이상일 때만 스크롤이 정상 작동한다
                            // 구버전 QT ComboBox 버그
                            for (var i=tmpList.length; i<16; i++)
                                tmpList.push("")

                            tmpList
                        }
                    }
                    currentIndex: 0
                    visible: (cmbInputType.currentIndex == 1) ? true : false

                    onVisibleChanged: {
                        isLoaded = true
                    }

                    onCurrentIndexChanged: {
                        // 주의: 이벤트 발생 시점 속성값을 print 해보면 currentIndex만 바뀌고
                        // currentText, displayText 등은 이전 값으로 남아있으므로 (Qt 구버전 버그, 원래는 바뀌어야 함)
                        // 속성 사용에 주의해야 한다

                        // 첫 화면 입장할 때, cmbInputType이 변경될 때 등등 Component가 렌더링(visible이 활성화)되면
                        // currentIndex: 0 설정 여부와 상관없이 무조건 1번 currentIndex를 0으로 초기화하는 과정을 거치는데
                        // 변경 타이밍이 매번 다르게 들어온다(QT 버그)

                        // 새 항목으로 이동, 추가, 삭제할 때 0 초기화 상황
                        // 1. Component rendering이 먼저되어 0 초기화 이후 loadcomponent가 호출되는 상황
                        //     => 원하는 값으로 정상 덮어쓰기 되기 때문에 그대로 사용
                        // 2. loadcomponent가 먼저 호출되고 이후 Component가 rendering되어 0으로 덮어쓰는 상황
                        //     => 2번째 입력 무시
                        if (!isMoved && isLoaded)
                        {
                            if (!userControl)
                            {
                                isLoaded = false

                                cmbModbusCh.currentIndex = parseInt(itemSettingModel.channel)

                                return
                            }
                        }

                        // 그 외 0 초기화 상황
                        // loadcomponent에서 할당하거나 사용자가 제어할 때만 입력을 허용
                        if (loadModbusCh || userControl)
                        {
                            loadModbusCh = false
                            userControl = false

                            if((model[currentIndex] !== "") && (cmbModbusCh.currentIndex !== -1))
                            {
                                if (!isMoved)
                                {
                                    switch (slaveType)
                                    {
                                    case 0:  // CT-8, AI-2
                                        itemSettingModel.channel = model[currentIndex].split("-")[1];
                                        break;
                                    case 1:  // CT-8, AI-8
                                        if (currentIndex < 8)
                                            itemSettingModel.channel = (parseInt(model[currentIndex].split("-")[1]) - 1).toString();
                                        else
                                            itemSettingModel.channel = (parseInt(model[currentIndex].split("-")[1]) + 7).toString();
                                        break;
                                    case 2:  // CT-12, AI-4
                                        if (currentIndex < 12)
                                            itemSettingModel.channel = (parseInt(model[currentIndex].split("-")[1]) - 1).toString();
                                        else
                                            itemSettingModel.channel = (parseInt(model[currentIndex].split("-")[1]) + 11).toString();
                                        break;
                                    case 3:  // AI-16
                                        itemSettingModel.channel = (parseInt(model[currentIndex].split("-")[1]) - 1).toString();
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }

            Rectangle {
                id: rectConversion
                anchors.left: parent.left
                anchors.top: rectInputType.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 30

                Label {
                    id: lblConversion
                    width: 100
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "환산값"
                    horizontalAlignment: Text.AlignHCenter
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }

                Label {
                    id: lblOutMin
                    width: 35
                    height: parent.height
                    anchors.left: lblConversion.right
                    anchors.leftMargin: 10
                    color: "#002E4C"
                    text: "최소"
                    horizontalAlignment: Text.AlignHCenter

                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 15
                }

                TextFieldComponent {
                    id: txtOutMin
                    width: 100
                    height: parent.height
                    anchors.left: lblOutMin.right
                    anchors.leftMargin: 5
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 20
                    color: "#EAEAEA"

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 5
                        popupKeyboard.type = 1
                        popupKeyboard.context_id = txtOutMin
                    }

                    // onTextChanged: {
                    onInnerTextChanged: {
                        itemSettingModel.outMin = txtOutMin.innerTxt
                    }
                }

                Label {
                    id: lblOutMax
                    width: 35
                    height: parent.height
                    anchors.left: txtOutMin.right
                    anchors.leftMargin: 10
                    color: "#002E4C"
                    text: "최대"
                    horizontalAlignment: Text.AlignHCenter

                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 15
                }

                TextFieldComponent {
                    id: txtOutMax
                    width: 100
                    height: parent.height
                    anchors.left: lblOutMax.right
                    anchors.leftMargin: 5
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 20
                    color: "#002E4C"
                    
                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 5
                        popupKeyboard.type = 0
                        popupKeyboard.context_id = txtOutMax
                    }

                    // onTextChanged: {
                    onInnerTextChanged: {
                        itemSettingModel.outMax = txtOutMax.innerTxt
                    }
                }

                Label {
                    id: lblStdMin
                    width: 35
                    height: parent.height
                    anchors.left: txtOutMax.right
                    anchors.leftMargin: 10
                    color: "#002E4C"
                    text: "기준"

                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 15
                }

                TextFieldComponent {
                    id: txtStdMin
                    width: 100
                    height: parent.height
                    anchors.left: lblStdMin.right
                    anchors.leftMargin: 5
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 20
                    color: "#002E4C"

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 5
                        popupKeyboard.type = 0
                        popupKeyboard.context_id = txtStdMin
                    }

                    // onTextChanged: {
                    onInnerTextChanged: {
                        itemSettingModel.stdMin = txtStdMin.innerTxt
                    }
                }
            }

            Rectangle {
                id: rectSendMaintenance
                anchors.left: parent.left
                anchors.top: rectConversion.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 30

                Label {
                    id: lblSend
                    width: 100
                    height: parent.height
                    color: "#FFFFFF"
                    text: "전송유무"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 20
                    verticalAlignment: Text.AlignVCenter
                }

                ButtonComponent {
                    id: btnSend
                    width: 160
                    height: parent.height
                    anchors.left: lblSend.right
                    anchors.leftMargin: 10

                    title: (itemSettingModel.send==0)?qsTr("아니요"):qsTr("예")
                    onBtnRelease:
                    {
                        if(itemSettingModel.send === 0)
                        {
                            btnSend.title = qsTr("예")
                            itemSettingModel.send = 1
                            btnSend.btnNormalColor = "#002E4C"
                            btnSend.normalTxtColor = "#FFFFFF"
                            btnSend.btnPressedColor = "#EAEAEA"
                            btnSend.pressedTxtColor = "#002E4C"
                        }
                        else
                        {
                            btnSend.title = qsTr("아니요")
                            itemSettingModel.send = 0
                            btnSend.btnNormalColor = "#EAEAEA"
                            btnSend.normalTxtColor = "#002E4C"
                            btnSend.btnPressedColor = "#002E4C"
                            btnSend.pressedTxtColor = "#FFFFFF"
                        }
                    }
                }

                Label {
                    id: lblMaintenance
                    width: 100
                    height: parent.height
                    anchors.left: btnSend.right
                    anchors.leftMargin: 10
                    color: "#FFFFFF"
                    text: "점검유무"
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: 20
                }

                ButtonComponent {
                    id: btnMaintenance
                    width: 160
                    height: parent.height
                    anchors.left: lblMaintenance.right
                    anchors.leftMargin: 10

                    title: (itemSettingModel.status==0)?qsTr("아니요"):qsTr("예")
                    onBtnRelease:
                    {
                        if(itemSettingModel.status === 0)
                        {
                            btnMaintenance.title = qsTr("예")
                            itemSettingModel.status = 8
                            btnMaintenance.btnNormalColor = "#FF0000"
                            btnMaintenance.normalTxtColor = "#FFFFFF"
                            btnMaintenance.btnPressedColor = "#EAEAEA"
                            btnMaintenance.pressedTxtColor = "#002E4C"
                        }
                        else
                        {
                            btnMaintenance.title = qsTr("아니요")
                            itemSettingModel.status = 0
                            btnMaintenance.btnNormalColor = "#EAEAEA"
                            btnMaintenance.normalTxtColor = "#002E4C"
                            btnMaintenance.btnPressedColor = "#FF0000"
                            btnMaintenance.pressedTxtColor = "#FFFFFF"
                        }
                    }
                }
            }

            Rectangle {
                id: rectAddrRelationship
                anchors.left: parent.left
                anchors.top: rectSendMaintenance.bottom
                anchors.topMargin: 10
                width: parent.width
                height: 30

                Label {
                    id: lblSendAddr
                    width: 100
                    height: parent.height
                    anchors.left: parent.left
                    color: "#FFFFFF"
                    text: "Send ADDR."
                    background: Rectangle {
                        color: "#002E4C"
                    }
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 15
                    verticalAlignment: Text.AlignVCenter
                }

                TextFieldComponent {
                    id: txtModbusSendAddr
                    width: 160
                    height: parent.height
                    anchors.left: lblSendAddr.right
                    anchors.leftMargin: 10
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: 20
                    color: "#002E4C"
                    innerTxt: "65535"

                    onClicked: {
                        popupKeyboard.open()
                        popupKeyboard.context_txt = ""
                        popupKeyboard.max_text_count = 5
                        popupKeyboard.type = 0
                        popupKeyboard.context_id = txtModbusSendAddr
                    }
                    
                    // onTextChanged: {
                    onInnerTextChanged: {
                        if(txtModbusSendAddr.innerTxt === "")
                            itemSettingModel.modbusSendAddr = -1
                        else
                            itemSettingModel.modbusSendAddr = txtModbusSendAddr.innerTxt
                    }
                }

                ButtonComponent {
                    id: btnRelation
                    width: 270
                    height: parent.height
                    anchors.left: txtModbusSendAddr.right
                    anchors.leftMargin: 10
                    title: qsTr("관계정보 설정하기")
                    fontSize: 25
                    visible: {
                        if((facType === 1) || (facType === 2))
                            true
                        else
                            false
                    }
                    onBtnRelease:
                    {
                        itemRepPopup.curStack = itemSettingModel.stackCode
                        itemRepPopup.curItem = itemSettingModel.facCode + itemSettingModel.facNumber
                        itemRepPopup.ctxId = btnRelation
                        itemRepPopup.title = qsTr("관계정보 설정하기")
                        itemRepPopup.open()
                        itemRepPopup.curIndex = itemSettingModel.curIndex
                    }
                }
            }

        }

        // ------------------------------------------------------------
        Image {
            id: imgLeftArrow
            anchors.left: parent.left
            anchors.leftMargin: 50
            anchors.verticalCenter: parent.verticalCenter
            z:5
            source: "qrc:/img/arrow_left.png"

            property bool isCanceled: false

            visible: (itemSettingModel.curIndex == 0)?false:true
            MouseArea{
                x: -20
                y: -40
                width: 80
                height: 80
                anchors.rightMargin: -39
                anchors.leftMargin: -26
                anchors.bottomMargin: -134
                anchors.topMargin: -84
                anchors.fill: parent

                onPressed: {
                    imgLeftArrow.isCanceled = false
                    parent.source = "qrc:/img/arrow_left_clicked.png"
                }
                onReleased: {
                    if(!imgLeftArrow.isCanceled)
                    {
                        isMoved = true
                        itemSettingModel.goToPrevItem()
                    }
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
            anchors.rightMargin: 50
            anchors.verticalCenter: parent.verticalCenter
            z:5
            source: "qrc:/img/arrow_right.png"

            property bool isCanceled: false

            visible: ((itemSettingModel.curIndex+1) < itemSettingModel.totalCnt)?true:false
            MouseArea{
                x: -10
                y: -40
                width: 80
                height: 80
                anchors.leftMargin: -32
                anchors.topMargin: -84
                anchors.rightMargin: -32
                anchors.bottomMargin: -135
                anchors.fill: parent

                onPressed: {
                    imgRightArrow.isCanceled = false
                    parent.source = "qrc:/img/arrow_right_clicked.png"
                }
                onReleased: {
                    if(!imgRightArrow.isCanceled)
                    {
                        isMoved = true
                        itemSettingModel.goToNextItem()
                    }
                    parent.source = "qrc:/img/arrow_right.png"
                }
                onExited: {
                    imgRightArrow.isCanceled = true
                }
            }
        }

        // ------------------------------------------------------------
        Rectangle {
            id: rectBtn
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: contentFrame.bottom
            anchors.topMargin: 15
            width: 320
            height: 40
            z: 6

            ButtonComponent {
                id: btnAdd
                width: 100
                height: parent.height
                title: qsTr("추가")
                btnNormalColor: "#EAEAEA"
                normalTxtColor: "#002E4C"
                btnPressedColor: "#002E4C"
                pressedTxtColor: "#FFFFFF"
                fontSize: 25
                onBtnClicked: {
                    itemSettingModel.addItem()
                }
            }

            ButtonComponent {
                id: btnDel
                width: 100
                height: parent.height
                anchors.left: btnAdd.right
                anchors.leftMargin: 10
                title: qsTr("삭제")
                btnNormalColor: "#EAEAEA"
                normalTxtColor: "#002E4C"
                btnPressedColor: "#002E4C"
                pressedTxtColor: "#FFFFFF"
                fontSize: 25
                onBtnClicked: {
                    isMoved = true
                    itemSettingModel.deleteItem()
                }
            }

            ButtonComponent {
                id: btnSave
                width: 100
                height: parent.height
                anchors.left: btnDel.right
                anchors.leftMargin: 10
                title: qsTr("저장")
                btnNormalColor: "#EAEAEA"
                normalTxtColor: "#002E4C"
                btnPressedColor: "#002E4C"
                pressedTxtColor: "#FFFFFF"
                fontSize: 25
                onBtnClicked: {
                    checkPassword.open()
                }
            }
        }
    }

    footer: Footer{}

    function loadComponent()
    {
        if (itemSettingModel.totalCnt == 0)
        {
            titleFrame.subject = title + " ( 0 / 0 )"
            cmbStack.currentIndex = -1
        }
        else
        {
            titleFrame.subject = title + " ( " + (itemSettingModel.curIndex+1) + " / " + itemSettingModel.totalCnt + " )"
            cmbStack.currentIndex = itemSettingModel.stackIdx
        }
            cmbDrvMode.currentIndex = itemSettingModel.drvMode
            cmbInputType.currentIndex = itemSettingModel.commType

            if (cmbInputType.currentIndex == 1)
            {
                if (itemSettingModel.modbusAddrIdx == -1)
                {
                    confirmPopup.isNotice = true
                    confirmPopup.what = qsTr("이 항목에 지정된\nMODBUS 주소 " + itemSettingModel.modbusAddr + "번을\n먼저 추가해 주세요.")
                    confirmPopup.open()

                    itemSettingModel.modbusAddrIdx = 0
                    itemSettingModel.channel = "0"

                    userControl = true
                    cmbModbusAddress.currentIndex = 0
                    cmbModbusCh.currentIndex = 0
                }
                else
                    cmbModbusAddress.currentIndex = itemSettingModel.modbusAddrIdx
            }

            facType = itemSettingModel.facType

            switch(facType)
            {
            case 0:     btnFacility.title = qsTr("배출시설");    break;
            case 1:     btnFacility.title = qsTr("방지시설");    break;
            case 2:     btnFacility.title = qsTr("송풍시설");    break;
            default:    btnFacility.title = qsTr("시설선택");    break;
            }

            btnFacilityCode.title = itemSettingModel.facCode
            txtFacNumber.innerTxt = itemSettingModel.facNumber
            txtFacNumber2.innerTxt = itemSettingModel.facNumber2

            var itemCode = itemSettingModel.itemCode
            btnItem.title = itemDescList[itemCodeList.indexOf(itemCode)] + " (" +
                            itemCodeList[itemCodeList.indexOf(itemCode)] + ")"

            checkItemCode()

    //        txtInputMin.text = itemSettingModel.min
    //        txtInputMax.text = itemSettingModel.max
            txtStdMin.innerTxt = itemSettingModel.stdMin

            txtOutMin.innerTxt = itemSettingModel.outMin
            txtOutMax.innerTxt = itemSettingModel.outMax

            if(cmbInputType.currentIndex == 1)
            {
                if(parseInt(itemSettingModel.channel) != -1)
                {
                    loadModbusCh = true
                    cmbModbusCh.currentIndex = parseInt(itemSettingModel.channel)
                }
            }
            else if (cmbInputType.currentIndex === 0)
            {
                if(parseInt(itemSettingModel.channel) != -1)
                    cmbAnalogChannel.currentIndex = parseInt(itemSettingModel.channel) - 1
                else  // Be used when addItem, deleteItem
                {
                    itemSettingModel.modbusAddrIdx = -1
                    cmbAnalogChannel.currentIndex = 0
                    itemSettingModel.channel = "1"
                }
            }

            var status = itemSettingModel.status
            btnMaintenance.title = (status === 0)?qsTr("아니요"):qsTr("예")
            btnMaintenance.btnPressedColor = (status === 0)?"#93996E":"#CF9B61"
            btnMaintenance.btnNormalColor = (status === 0)?"#7D7D7D":"#002E4C"

            var send = itemSettingModel.send
            btnSend.title = (send === 0)?qsTr("아니요"):qsTr("예")
            btnSend.btnNormalColor = (itemSettingModel.send === 0)?"#EAEAEA":"#002E4C"
            btnSend.normalTxtColor = (itemSettingModel.send === 0)?"#002E4C":"#FFFFFF"
            btnSend.btnPressedColor = (itemSettingModel.send === 0)?"#002E4C":"#EAEAEA"
            btnSend.pressedTxtColor = (itemSettingModel.send === 0)?"#FFFFFF":"#002E4C"

            btnMaintenance.btnNormalColor = (itemSettingModel.status === 0)?"#EAEAEA":"#FF0000"
            btnMaintenance.normalTxtColor = (itemSettingModel.status === 0)?"#002E4C":"#FFFFFF"
            btnMaintenance.btnPressedColor = (itemSettingModel.status === 0)?"#FF0000":"#EAEAEA"
            btnMaintenance.pressedTxtColor = (itemSettingModel.status === 0)?"#FFFFFF":"#002E4C"

            txtModbusSendAddr.innerTxt = (itemSettingModel.modbusSendAddr === -1)?"":itemSettingModel.modbusSendAddr

    //        var conv = itemSettingModel.outUse
    //        btnConversion.title = (conv)?qsTr("예"):qsTr("아니요")
    //        btnConversion.btnPressedColor = ( conv=== 0)?"#93996E":"#CF9B61"
    //        btnConversion.btnNormalColor= (conv === 0)?"#7D7D7D":"#002E4C"

    //        cmbRepCode.currentIndex = repFacCodeList.indexOf(itemSettingModel.repFacCode)
        // }

            isMoved = false
    }

    function warningItemCode()
    {
        if (altDrvWarning.visible)
        {
            itemWarningPopup.msg = qsTr("1. 운전모드 변경 시 기존 전류 항목을 먼저 삭제해주세요.\n" +
                                        "2. 중복 아이템을 추가할 수 없습니다.")
            // itemWarningPopup.visible = true
            itemWarningPopup.open()
            // header.visible = false
            // footer.visible = false
        }
        else
        {
            itemWarningPopup.msg = qsTr("");
            // itemWarningPopup.visible = false
            itemWarningPopup.close()
        }
    }

    function checkItemCode()
    {
        if (itemSettingModel.totalCnt > 1)
        {
            var isDiff = itemSettingModel.checkDrvMode()

            if (isDiff)
            {
                altDrvWarning.text = qsTr("다른 운전모드가 적용되어 있습니다.")
                altDrvWarning.visible = true

                return
            }

            var isExists = itemSettingModel.checkDupItem()

            if (isExists)
            {
                altDrvWarning.text = qsTr(btnItem.title + "가 이미 존재합니다.")
                altDrvWarning.visible = true
            }
            else
            {
                altDrvWarning.text = qsTr("")
                altDrvWarning.visible = false
            }
        }
    }

    function syncItemCode()
    {
        itemCodeList = itemSettingModel.getCurItemCodeList(itemSettingModel.drvMode)
        itemDescList = itemSettingModel.getCurItemDescList(itemSettingModel.drvMode)

        if (itemSettingModel.drvMode === ItemSettingModel.E_DRIVE_MODE_ALTER &&
            itemSettingModel.itemCode === "A")
        {
            btnItem.title = itemDescList[itemCodeList.indexOf("b")] + " (" +
                            itemCodeList[itemCodeList.indexOf("b")] + ")"
        }
        else if (itemSettingModel.drvMode === ItemSettingModel.E_DRIVE_MODE_NORMAL &&
                ["b", "c", "e", "f"].indexOf(itemSettingModel.itemCode) >= 0)
        {
            btnItem.title = itemDescList[itemCodeList.indexOf("A")] + " (" +
                            itemCodeList[itemCodeList.indexOf("A")] + ")"
        }
        else
        {
            checkItemCode()
        }
    }
}
