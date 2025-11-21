import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts

Item {
    x: 0
    y: 0

    property var item
    property var facType: getText(0)
    property var preventStatus: getText(8)
    property bool isAbnormal: preventStatus == "0"

    Rectangle {
        id: rectTop
        x: 0
        y: 0
        width: parent.width
        height: 102
        radius: 12

        color: {
            var txt = getText(0)
            
            if (isAbnormal)
                "#FF0000"
            else {
                if(txt.indexOf("배출") !== -1)
                    "#002E4C"
                else if(txt.indexOf("방지") !== -1)
                    "#006A99"
                else if(txt.indexOf("송풍") !== -1)
                    "#94E3FF"
                else
                    "#FFFFFF"
            }
        }

        Label{
            id: lblFacName
            x: 10
            y: 13
            width: 140
            height: 18
            color: (isAbnormal) ? "#FFFFFF" : facType.indexOf("송풍")!==-1 ? "#002E4C" : "#FFFFFF"
            text: getText(1) //getText(7)//FacNum
            font.bold: true
            font.pointSize: 14
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
        }

        Label{
            id: lblItem
            x: 150
            y: 13
            width: 80
            height: 17
            color: (isAbnormal) ? "#FFFFFF" : facType.indexOf("송풍")!==-1 ? "#002E4C" : "#FFFFFF"
            text: getText(3)
            font.bold: true
            font.pointSize: 14// getText(1)//facilityName
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
        }

        Label{
            id: lblFacDesc
            x: 10
            y: 36
            width: 110 // 한 줄에 11 Bytes(한글 2 Bytes)
            height: 50
            color: (isAbnormal) ? "#FFFFFF" : facType.indexOf("송풍")!==-1 ? "#002E4C" : "#FFFFFF"
            text: getText(2) // "폐수.폐기물.폐가스 소각"
            font.bold: true
            font.pointSize: 18//itemName
            elide: Text.ElideRight
            wrapMode: Text.WordWrap
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
        }

        Label{
            id: lblValue
            x: 150
            y: 30
            width: 80
            height: 50
            color: (isAbnormal) ? "#FFFFFF" : facType.indexOf("송풍")!==-1 ? "#002E4C" : "#FFFFFF"
            text: (overallModel.viewType===0)?getText(4):getText(5) //  value
            font.bold: true
            font.pointSize: 35
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
        }

        Label {
            id : lblUnit
            x: 182
            y: 73
            width: 48
            height: 20
            color: (isAbnormal) ? "#FFFFFF" : facType.indexOf("송풍")!==-1 ? "#002E4C" : "#FFFFFF"
            text: {
                var dev = getText(3)
                if(overallModel.viewType === 0)
                {
                    if(dev === "적산전력")
                        "kWh"
                    else
                        "mA"
                }
                else
                {
                    if(dev === "온도")
                        "°C"
                    else if (dev === "온도2번")
                        "°C"
                    else if(dev === "차압")
                        "mmH2O"  //  mmH2o
                    else if(dev === "적산전력")
                        "kWh"
                    else if(dev === "pH")
                        "pH"
                    else
                        "A"
                }
            }
            font.pointSize: 20
            font.bold: true
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignRight
        }
    }
    
    Rectangle {
        id:rectBottom
        x:0
        y:105
        width: parent.width
        height: 40
        color:
        {
            var txt = getText(0)
            if(txt.indexOf("배출") !== -1)
                "#002E4C"
            else if(txt.indexOf("방지") !== -1)
                "#004F72"
            else if(txt.indexOf("송풍") !== -1)
                "#94E3FF"
            else
                "#FFFFFF"
        }
        radius: 12

        Label {
            id : lblData
            x: 13
            y:12
            width: 29
            height: 17
            color: facType.indexOf("송풍")!==-1 ? "#002E4C" : "#FFFFFF"
            text: "자료"
            font.pointSize: 13
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
        }

        Image {
            id: imgDataStatus
            x: 48
            y: 9
            source: {
                var txt = getText(6)
                if(txt === "0")
                    "../../img/status_normal.png"
                else if(txt === "1")
                    "../../img/status_abnormal.png"
                else if(txt === "2")
                    "../../img/status_commerr.png"
                else if(txt === "4")
                    "../../img/status_shutdown.png"
                else if(txt === "8")
                    "../../img/status_maintenance.png"
                else
                    ""
            }
        }

        Label {
            id : lblOper
            x: 138
            y:12
            width: 29
            height: 17
            color: facType.indexOf("송풍")!==-1 ? "#002E4C" : "#FFFFFF"
            text: "시설"
            font.pointSize: 13
            verticalAlignment: Text.AlignVCenter
            horizontalAlignment: Text.AlignLeft
        }

        Image {
            id: imgOperStatus
            x: 173
            y: 9
            source: {
                var txt = getText(7)
                if(txt === "0")
                    "../../img/state_off.png"
                else if(txt === "1")
                    "../../img/state_on.png"
                else
                    ""
            }
        }
    }

    function getText(idx)
    {
        var ret = ""
        if (typeof(item) === "undefined")
            ret = ""
        else
        {
            var org = item
            var txt = org.split('|')
            ret = txt[idx]
        }

        return ret
    }
}
