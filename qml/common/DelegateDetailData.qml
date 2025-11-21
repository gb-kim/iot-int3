import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "../common/GlobalConsts.js" as GConsts
import "../common"


Item {
    id : delDetailData
    x:0
    y:0
    width: 800
    height: 30

    property var showType   //  0 : 5sec, 1 : 5min

    property var datetime:""
    property var value:""
    property var dataStatus: ""
    property var operStatus: ""
    property var prevStatus: ""

    Rectangle
    {
        id: bgColor
        x:0
        y:0
        width: parent.width
        height: parent.height
        color: "#FFFFFF"

        Rectangle
        {
            x:10
            y:0
            width: 194
            height: 30
            color: {
                if (typeof(dataStatus) !== "undefined")
                {
                    if(dataStatus==="정상")
                        "#EAEAEA"
                    else
                        "#FF0000"
                }
                else
                    "#002E4C"
            }
            Label {
                id: lblDateTime
                x:0
                y:0
                width: 194
                height: 30
                color: {
                    if (typeof(dataStatus) !== "undefined")
                    {
                        if(dataStatus==="정상")
                            "#002E4C"
                        else
                            "#FFFFFF"
                    }
                    else
                        "#002E4C"
                }
                text: (typeof(datetime) !== "undefined")?datetime:""
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:206
            y:0
            width: 81
            height: 30
            color: {
                if (typeof(dataStatus) !== "undefined")
                {
                    if(dataStatus==="정상")
                        "#EAEAEA"
                    else
                        "#FF0000"
                }
                else
                    "#EAEAEA"
            }

            Label {
                id: lblValue
                x:0
                y:0
                width: 81
                height: 30
                color: {
                    if (typeof(dataStatus) !== "undefined")
                    {
                        if(dataStatus==="정상")
                            "#002E4C"
                        else
                            "#FFFFFF"
                    }
                    else
                        "#002E4C"
                }
                text: (typeof(value) !== "undefined")?value:""
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:289
            y:0
            width: 140
            height: 30
            color: {
                if (typeof(dataStatus) !== "undefined")
                {
                    if(dataStatus==="정상")
                        "#EAEAEA"
                    else
                        "#FF0000"
                }
                else
                    "#EAEAEA"
            }

            Label {
                id: lblStatus
                x:0
                y:0
                width: 140
                height: 30
                color: {
                    if (typeof(dataStatus) !== "undefined")
                    {
                        if(dataStatus==="정상")
                            "#002E4C"
                        else
                            "#FFFFFF"
                    }
                    else
                        "#002E4C"
                }
                text: {
                    (typeof(dataStatus) !== "undefined")?dataStatus:""
                }
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:431
            y:0
            width: 120
            height: 30
            color: {
                if (typeof(dataStatus) !== "undefined")
                {
                    if(dataStatus==="정상")
                        "#EAEAEA"
                    else
                        "#FF0000"
                }
                else
                    "#EAEAEA"
            }

            Label {
                id: lblOperStatus
                x:0
                y:0
                width: 120
                height: 30
                color: {
                    if (typeof(dataStatus) !== "undefined")
                    {
                        if(dataStatus==="정상")
                            "#002E4C"
                        else
                            "#FFFFFF"
                    }
                    else
                        "#002E4C"
                }
                text: (typeof(operStatus) !== "undefined")?operStatus:""
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }

        Rectangle
        {
            x:553
            y:0
            width: 238
            height: 30
            color: {
                if (typeof(dataStatus) !== "undefined")
                {
                    if(dataStatus==="정상")
                        "#EAEAEA"
                    else
                        "#FF0000"
                }
                else
                    "#EAEAEA"
            }

            Label {
                id: lblPrevStatus
                x:0
                y:0
                width: 238
                height: 30
                color: {
                    if (typeof(dataStatus) !== "undefined")
                    {
                        if(dataStatus==="정상")
                            "#002E4C"
                        else
                            "#FFFFFF"
                    }
                    else
                        "#002E4C"
                }
                text: (typeof(prevStatus) !== "undefined")?prevStatus:""
                font.pointSize: 15
                verticalAlignment: Text.AlignVCenter
                horizontalAlignment: Text.AlignHCenter
            }
        }
    }

}
