import QtQuick

import Components

RoundPanel {
    id: pendulumPanel

    anchors.fill: parent
    backgroundColor: clockClient.pendulumBgColor

    Pendulum {
        id: pendulum
        anchors.fill: parent
        rodColor: clockClient.pendulumRodColor
        bobColor: clockClient.pendulumBobColor
        active: clockClient.connected
    }

    Connections {
        target: clockClient
        function onTicked(tickPhase) {
            pendulum.tick(tickPhase)
        }
    }
}
