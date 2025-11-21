import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0
import QtCharts 2.0

import "../"
import "../common"
import "../common/GlobalConsts.js" as GConsts

Item {
    id: popupConfig
    objectName: "gasReferenceConfig"
    visible: true
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    title : qsTr("IR SPECTRUM")

    property var settingType
    property var title
    property var offsetValue
    property var gainValue

    property var subject : ""
    property var subject2 : ""

    property var isShowFifth: true

    onOffsetValueChanged: {
        firstOffset.value = offsetValue.toString().charAt(0)
        secondOffset.value = offsetValue.toString().charAt(1)
        thirdOffset.value = offsetValue.toString().charAt(2)
        fourthOffset.value = offsetValue.toString().charAt(3)

        if(settingType !== GConsts.E_ARTIX7_MAIN_OFFSET_GAIN
                || settingType !== GConsts.E_ARTIX7_MAIN_OFFSET_GAIN)
            fifthOffset.value = offsetValue.toString().charAt(4)
    }

    onGainValueChanged: {
        firstGain.value = gainValue.toString().charAt(0)
        secondGain.value = gainValue.toString().charAt(1)
        thirdGain.value = gainValue.toString().charAt(2)
        fourthGain.value = gainValue.toString().charAt(3)
    }

    Rectangle{
        anchors.fill: parent
        color: "#99000000"

        Rectangle{
            x : 80
            y : 67
            width: 641
            height: 383
            color: "#FFFFFF"

            Rectangle {
                id: titleFrame
                x: 10
                y: 10
                width: 620
                height: 50
                color: GConsts.titleframeColor

                Label {
                    color: "#FFFFFF"
                    text: title//(settingType === 0)?"Main Detector Config":"Ref. Detector Config"
                    font.pixelSize: 30
                    anchors.fill: parent
                    anchors.leftMargin: 10
                    anchors.rightMargin: 200
                    verticalAlignment: Text.AlignVCenter
                }

                Button {
                    anchors.fill: parent
                    text: qsTr("Close")
                    anchors.rightMargin: 0
                    anchors.leftMargin: 520
                    font.pixelSize: 25
                    onClicked: {
                        popupConfig.visible = false
                        timer.start()
                    }
                }
            }

            Rectangle {
                id: bodyFrame
                x: 10
                y: 70
                width: 620
                height: 300
                color: GConsts.bodyframeColor
                Rectangle{
                    id : offset
                    Label {
                        x: 8
                        y: 48
                        width: 129
                        height: 50
                        color: "#FFFFFF"
                        text: subject
                        font.pixelSize: 25
                        horizontalAlignment: Text.AlignHCenter
                        background: Rectangle {
                            color: GConsts.bodyframeColor
                        }
                        verticalAlignment: Text.AlignVCenter
                    }

                    VerticalSpinBox{
                        id: firstOffset
                        x: 133
                        y: 8
                        width: 60
                        height: 130
                        max : {
                            if(isShowFifth)
                                6
                            else
                                4
                            }
                        parentId: firstOffset
                    }

                    VerticalSpinBox{
                        id: secondOffset
                        x: 198
                        y: 8
                        width: 60
                        height: 130
                        parentId: secondOffset
                    }

                    VerticalSpinBox{
                        id: thirdOffset
                        x: 263
                        y: 8
                        width: 60
                        height: 130
                        parentId: thirdOffset
                    }

                    VerticalSpinBox{
                        id: fourthOffset
                        x: 328
                        y: 8
                        width: 60
                        height: 130
                        parentId: fourthOffset
                    }

                    VerticalSpinBox{
                        id: fifthOffset
                        x: 393
                        y: 8
                        width: 60
                        height: 130
                        parentId: fifthOffset
                        visible: isShowFifth
                    }
                }

                Rectangle{
                    id : gain
                    visible: {
                        if((settingType === GConsts.E_ARTIX7_MAIN_OFFSET_GAIN)
                                || (settingType === GConsts.E_ARTIX7_REF_OFFSET_GAIN))
                            true
                        else
                            false
                    }

                    Label {
                        x: 8
                        y: 202
                        width: 129
                        height: 50
                        color: "#FFFFFF"
                        text: subject2
                        font.pixelSize: 25
                        horizontalAlignment: Text.AlignHCenter
                        background: Rectangle {
                            color: GConsts.bodyframeColor
                        }
                        verticalAlignment: Text.AlignVCenter
                    }

                    VerticalSpinBox {
                        id: firstGain
                        x: 133
                        y: 162
                        width: 60
                        height: 130
                        max: 4
                        parentId: firstGain
                    }

                    VerticalSpinBox {
                        id: secondGain
                        x: 198
                        y: 162
                        width: 60
                        height: 130
                        parentId: secondGain
                    }

                    VerticalSpinBox {
                        id: thirdGain
                        x: 263
                        y: 162
                        width: 60
                        height: 130
                        parentId: thirdGain
                    }

                    VerticalSpinBox {
                        id: fourthGain
                        x: 328
                        y: 162
                        width: 60
                        height: 130
                        parentId: fourthGain
                    }
                }
                Rectangle {
                    id: seperatorLine
                    x: 16
                    y: 150
                    width: 490
                    height: 2
                    color: "#FFFFFF"
                }

                Button {
                    x : 521
                    y : 8
                    width: 91
                    height: {
                            if((settingType === GConsts.E_ARTIX7_MAIN_OFFSET_GAIN)
                                    || (settingType === GConsts.E_ARTIX7_REF_OFFSET_GAIN))
                                284
                            else
                                142
                    }
                    background: Rectangle { color: parent.down? GConsts.buttonPressedColor : GConsts.buttonDefaultColor }
                    text: qsTr("APPLY")
                    font.pixelSize: 25
                    onClicked: {
                        var offset = (firstOffset.value.toString() + secondOffset.value.toString() + thirdOffset.value.toString() + fourthOffset.value.toString())
                        if(settingType !== GConsts.E_ARTIX7_MAIN_OFFSET_GAIN
                                || settingType !== GConsts.E_ARTIX7_MAIN_OFFSET_GAIN)
                            offset = (firstOffset.value.toString() + secondOffset.value.toString() + thirdOffset.value.toString() + fourthOffset.value.toString() + fifthOffset.value.toString())

                        var gain = (firstGain.value.toString() + secondGain.value.toString() + thirdGain.value.toString() + fourthGain.value.toString())

                        switch(settingType)
                        {
                        case GConsts.E_ARTIX7_MAIN_OFFSET_GAIN:
                            tga50Model.mainOffset = (parseInt(offset) >= 4095)?4095:parseInt(offset)
                            tga50Model.mainGain = (parseInt(gain) >= 4095)?4095:parseInt(gain)
                            offsetValue = getValue2(tga50Model.mainOffset)
                            gainValue = getValue2(tga50Model.mainGain)
                            break;

                        case GConsts.E_ARTIX7_REF_OFFSET_GAIN:
                            tga50Model.refOffset = (parseInt(offset) >= 4095)?4095:parseInt(offset)
                            tga50Model.refGain = (parseInt(gain) >= 4095)?4095:parseInt(gain)
                            offsetValue = getValue2(tga50Model.refOffset)
                            gainValue = getValue2(tga50Model.refGain)
                            break;

                        case GConsts.E_ARTIX7_AVERAGE:
                            tga50Model.artix7Average = (parseInt(offset) >= 65535)?65535:parseInt(offset)
                            offsetValue = getValue(tga50Model.artix7Average)
                            break;

                        case GConsts.E_ARTIX7_DELAY:
                            tga50Model.artix7Delay = (parseInt(offset) >= 65535)?65535:parseInt(offset)
                            offsetValue = getValue(tga50Model.artix7Delay)
                            break;

                        case GConsts.E_ARTIX7_FILTER:
                            tga50Model.artix7Filter = (parseInt(offset) >= 65535)?65535:parseInt(offset)
                            offsetValue = getValue(tga50Model.artix7Filter)
                            break;

                        case GConsts.E_ARTIX7_LASER_OFFSET:
                            tga50Model.artix7RampOffset = (parseInt(offset) >= 65535)?65535:parseInt(offset)
                            offsetValue = getValue(tga50Model.artix7RampOffset)
                            break;

                        case GConsts.E_ARTIX7_RAMP_LEN:
                            tga50Model.artix7RampLen = (parseInt(offset) >= 65535)?65535:parseInt(offset)
                            offsetValue = getValue(tga50Model.artix7RampLen)
                            break;

                        case GConsts.E_ARTIX7_RAMP_AMP:
                            tga50Model.artix7RampAmp = (parseInt(offset) >= 65535)?65535:parseInt(offset)
                            offsetValue = getValue(tga50Model.artix7RampAmp)
                            break;
                        }
                    }
                }
            }
        }
    }
}
