import QtQuick

import Components
import Panels

Circle {
    id: upperMainPanel

    color: Color.black
    property Item lowerMenuOverlay

    PanelContainer {
        id: panelContainer
        anchors.fill: parent
        currentIndex: clockClient.setupComplete ? 0 : 1

        WatchfacesPanel {
            id: watchfacesPanel
            anchors.fill: parent
            onClicked: menuOverlay.visible = true
        }

        SetupPanel {
            id: setupPanel
            anchors.fill: parent
            lowerOverlay: upperMainPanel.lowerMenuOverlay
            onFinished: panelContainer.currentIndex = 0
        }
    }

    UpperMenuOverlay {
        id: menuOverlay
        visible: false
        anchors.fill: parent
        lowerOverlay: upperMainPanel.lowerMenuOverlay
        onClose: {
            menuOverlay.visible = false
            if (upperMainPanel.lowerMenuOverlay) upperMainPanel.lowerMenuOverlay.mode = "none"
        }
    }

    NotificationOverlay {
        id: notificationOverlay
        anchors.fill: parent
        z: 1000
    }
}
