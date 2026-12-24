import QtQuick
import BeeMedia 1.0

import Components

// Simplified QR-first setup panel: initial setup, app CRUD, and media management
// live in the webapp; the HMI shows a scannable QR code and URL to open it.
RoundPanel {
    id: setupPanel

    backgroundColor: Color.black
    property Item lowerOverlay

    signal finished()

    onVisibleChanged: {
        if (visible && lowerOverlay) lowerOverlay.mode = "none"
    }

    Column {
        anchors.centerIn: parent
        spacing: 20

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Configure via Webapp"
            color: Color.green1
            font.pixelSize: Value.largeTextSize
            font.bold: true
        }

        Rectangle {
            anchors.horizontalCenter: parent.horizontalCenter
            width: 280
            height: 280
            radius: 14
            color: Color.white

            QrCode {
                anchors.fill: parent
                anchors.margins: 10
                text: clockClient.webappUrl
            }
        }

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: clockClient.webappUrl
            color: Color.lightGray
            font.pixelSize: Value.defaultTextSize
        }

        Rectangle {
            anchors.horizontalCenter: parent.horizontalCenter
            width: 160
            height: 52
            radius: 26
            color: Color.green1

            Text {
                anchors.centerIn: parent
                text: "Done"
                color: Color.white
                font.pixelSize: Value.defaultTextSize
                font.bold: true
            }

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    clockClient.completeSetup()
                    setupPanel.finished()
                }
            }
        }
    }
}
