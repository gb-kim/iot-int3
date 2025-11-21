import QtQuick 2.0
import QtQuick.Window 2.0
import QtQuick.Controls 2.0
//import QtQuick.VirtualKeyboard 2.0
//import QtQuick.VirtualKeyboard.Settings 2.0

import "common"
import "./monitor"
import "./factory"
import "common/GlobalConsts.js" as GConsts

ApplicationWindow {
    width : GConsts.screenWidth
    height: GConsts.screenHeight
    visible: true

    property bool enableQtVirtualKeyboard: true

    property var mainScreen : {
        if(!factorySettingModel.facStatus)
            "factory/FactorySystemTime.qml"
        else
        {
            "monitor/MonitorOverall.qml"
        }
    }

    StackView {
        id: stackView
        anchors.fill: parent

        // disable stackview animation effect ( ref: https://youonlyliveonce1.tistory.com/20?category=712090 )
        replaceEnter: Transition { PropertyAnimation {
                property: "opacity"
                from: 1
                to:1
                duration: 0
        }}
        replaceExit: Transition { PropertyAnimation {
                property: "opacity"
                from: 1
                to:1
                duration: 0
        }}
        pushEnter: Transition { PropertyAnimation {
                property: "opacity"
                from: 1
                to:1
                duration: 0
        }}
        pushExit: Transition { PropertyAnimation {
                property: "opacity"
                from: 1
                to:1
                duration: 0
        }}
        popEnter: Transition { PropertyAnimation {
                property: "opacity"
                from: 1
                to:1
                duration: 0
        }}
        popExit: Transition { PropertyAnimation {
                property: "opacity"
                from: 1
                to:1
                duration:0
        }}


        initialItem: mainScreen
//        initialItem: MainMenu{}
    }

    /*  Keyboard input panel.
        The keyboard is anchored to the bottom of the application.
    */

//    InputPanel {
//        id: inputPanel
//        z: 89
//        y: stackView.height

//        x: 10
//        width: 780

//        //anchors.left: parent.left
//        //anchors.right: parent.right



//        states: State {
//            name: "visible"
//            /*  The visibility of the InputPanel can be bound to the Qt.inputMethod.visible property,
//                but then the handwriting input panel and the keyboard input panel can be visible
//                at the same time. Here the visibility is bound to InputPanel.active property instead,
//                which allows the handwriting panel to control the visibility when necessary.
//            */
//            //when: inputPanel.active
//            when: enableQtVirtualKeyboard && inputPanel.active
//            PropertyChanges {
//                target: inputPanel
//                y: stackView.height - inputPanel.height
//            }
//        }
//        transitions: Transition {
//            id: inputPanelTransition
//            from: ""
//            to: "visible"
//            reversible: true
//            enabled: !VirtualKeyboardSettings.fullScreenMode
//            ParallelAnimation {
//                NumberAnimation {
//                    properties: "y"
//                    duration: 250
//                    easing.type: Easing.InOutQuad
//                }
//            }
//        }
//        Binding {
//            target: InputContext
//            property: "animating"
//            value: inputPanelTransition.running
//        }
//        AutoScroller {}
//    }

//    Binding {
//        target: VirtualKeyboardSettings
//        property: "fullScreenMode"
//        value: stackView.height > 0 && (stackView.width / stackView.height) > (16.0 / 9.0)
//    }
}
