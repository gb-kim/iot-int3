import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

import "."
import "../common/GlobalConsts.js" as GConsts

Item{
    id: footerFrame
    width: GConsts.screenWidth
    height: GConsts.footerHeight

    property string curSource: "qrc:/img/menu_default.png"
    property bool isCanceled: false

    Rectangle {
        width: parent.width
        height: 33
        anchors.bottomMargin: 5

        Image{
            id: menuBottom
            source: curSource
            visible: true
            anchors.horizontalCenter: parent.horizontalCenter

            MouseArea{
                id: imgHistory
                width: 260
                height: parent.height
                anchors.left: parent.left
                
                onPressed: {
                    isCanceled = false
                    parent.source = "qrc:/img/menu_history.png"
                }
                onReleased: {
                    if(!isCanceled)
                    {
                        curSource = "qrc:/img/menu_setting.png"
                        stack.StackView.view.replace(stackView.get(0), GConsts.SCREEN_MENU_DETAIL, {viewType: 0}, StackView.PopTransition)
                    }
                    else
                    {
                        parent.source = curSource
                    }
                }
                onExited: {
                    isCanceled = true
                }
            }

            MouseArea{
                id: imgSetting
                width: 260
                height: parent.height
                anchors.left: imgHistory.right
                onPressed: {
                    isCanceled = false
                    parent.source = "qrc:/img/menu_setting.png"
                }
                onReleased: {
                    if(!isCanceled)
                    {
                        curSource = "qrc:/img/menu_setting.png"
                        stack.StackView.view.replace(stackView.get(0), GConsts.SCREEN_MENU_DETAIL, {viewType: 1}, StackView.PopTransition)
                    }
                    else
                    {
                        parent.source = curSource
                    }
                }
                onExited: {
                    isCanceled = true
                }
            }

            MouseArea{
                y: -10
                id: imgPower
                width: 260
                height: parent.height
                anchors.left: imgSetting.right
                onPressed: {
                    isCanceled = false
                    parent.source = "qrc:/img/menu_power.png"
                }
                onReleased: {
                    if(!isCanceled)
                    {
                        curSource = "qrc:/img/menu_power.png"
                        stack.StackView.view.replace(stackView.get(0), GConsts.SCREEN_MENU_DETAIL, {viewType: 2}, StackView.PopTransition)
                    }
                    else
                    {
                        parent.source = curSource
                    }
                }
                onExited: {
                    isCanceled = true
                }
            }
        }
    }
}
