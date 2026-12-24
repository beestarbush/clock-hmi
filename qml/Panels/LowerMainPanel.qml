import QtQuick

import Components
import Panels

Circle {
    id: lowerMainPanel

    color: Color.black
    property alias menuOverlay: menuOverlay

    PanelContainer {
        id: panelContainer
        anchors.fill: parent
        currentIndex: 0

        PendulumPanel {
            id: pendulumPanel
        }
    }

    LowerMenuOverlay {
        id: menuOverlay
        anchors.fill: parent
    }
}
