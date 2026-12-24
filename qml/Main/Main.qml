import QtQuick

import Components
import Panels

// 720x1280 portrait dual-round display matching the original clock-app layout.
Window {
    id: window

    width: 720
    height: 1280
    visible: true
    title: qsTr("Bee Clock")
    color: Color.black

    UpperMainPanel {
        id: upperMainPanel
        width: Math.min(window.width, window.height)
        height: width
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.top: parent.top
        lowerMenuOverlay: lowerMainPanel.menuOverlay
    }

    LowerMainPanel {
        id: lowerMainPanel
        width: Math.min(window.width, window.height) / 1.93
        height: width
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
    }

    Connections {
        target: lowerMainPanel.menuOverlay
        function onOpenDebugPanel() {
            debugPanelLoader.active = true
        }
    }

    Loader {
        id: debugPanelLoader
        anchors.fill: parent
        active: false
        z: 2000
        sourceComponent: DebugPanel {
            onCloseRequested: debugPanelLoader.active = false
        }
    }
}
