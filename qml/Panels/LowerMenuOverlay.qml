import QtQuick
import BeeMedia 1.0

import Components

// Lower circular menu overlay matching the original LowerMenuOverlay:
// - Volume & Brightness: press-and-hold circular button (color interpolates gray -> green1,
//   flips increment/decrement direction on release).
// - Customize: scannable QR code to open the webapp.
// - Notifications: displays active alerts with Dismiss, or "No notifications".
// - Version: shows candidate version & connection status.
Circle {
    id: lowerOverlay

    color: Color.black

    // Mode: "none" | "volume" | "brightness" | "customize" | "notifications" | "version"
    property string mode: "none"
    visible: mode !== "none"

    signal openDebugPanel()

    function lerpColor(a, b, t) {
        return Qt.rgba(
            a.r + (b.r - a.r) * t,
            a.g + (b.g - a.g) * t,
            a.b + (b.b - a.b) * t,
            a.a + (b.a - a.a) * t
        )
    }

    // 1. Volume press-and-hold circular button
    Circle {
        id: volumeButton
        anchors.fill: parent
        visible: lowerOverlay.mode === "volume"

        property bool incrementMode: true
        property real value: clockClient.volumeDesired

        color: lowerOverlay.lerpColor(Color.gray, Color.green1, value / 100.0)

        Text {
            anchors.centerIn: parent
            text: Math.round(volumeButton.value) + "%"
            color: Color.white
            font.pixelSize: Value.extraLargeTextSize
            font.bold: true
        }

        Timer {
            id: volumeHoldTimer
            interval: 60
            repeat: true
            running: false
            onTriggered: {
                if (volumeButton.incrementMode) {
                    volumeButton.value = Math.min(100, volumeButton.value + 1)
                } else {
                    volumeButton.value = Math.max(0, volumeButton.value - 1)
                }
                clockClient.setVolume(Math.round(volumeButton.value))
            }
        }

        MouseArea {
            anchors.fill: parent
            onPressed: {
                volumeButton.value = clockClient.volumeDesired
                volumeHoldTimer.start()
            }
            onReleased: {
                volumeHoldTimer.stop()
                volumeButton.incrementMode = !volumeButton.incrementMode
            }
            onCanceled: volumeHoldTimer.stop()
        }
    }

    // 2. Brightness press-and-hold circular button
    Circle {
        id: brightnessButton
        anchors.fill: parent
        visible: lowerOverlay.mode === "brightness"

        property bool incrementMode: true
        property real value: clockClient.brightnessDesired

        color: lowerOverlay.lerpColor(Color.gray, Color.green1, value / 100.0)

        Text {
            anchors.centerIn: parent
            text: Math.round(brightnessButton.value) + "%"
            color: Color.white
            font.pixelSize: Value.extraLargeTextSize
            font.bold: true
        }

        Timer {
            id: brightnessHoldTimer
            interval: 60
            repeat: true
            running: false
            onTriggered: {
                if (brightnessButton.incrementMode) {
                    brightnessButton.value = Math.min(100, brightnessButton.value + 1)
                } else {
                    brightnessButton.value = Math.max(0, brightnessButton.value - 1)
                }
                clockClient.setBrightness(Math.round(brightnessButton.value))
            }
        }

        MouseArea {
            anchors.fill: parent
            onPressed: {
                brightnessButton.value = clockClient.brightnessDesired
                brightnessHoldTimer.start()
            }
            onReleased: {
                brightnessHoldTimer.stop()
                brightnessButton.incrementMode = !brightnessButton.incrementMode
            }
            onCanceled: brightnessHoldTimer.stop()
        }
    }

    // 3. Customize -> QR code to open the webapp
    Item {
        anchors.fill: parent
        visible: lowerOverlay.mode === "customize"

        Text {
            id: qrLabel
            anchors.bottom: qrBox.top
            anchors.bottomMargin: 12
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Scan to customize"
            color: Color.lightGray
            font.pixelSize: Value.smallTextSize
            font.bold: true
        }

        Rectangle {
            id: qrBox
            anchors.centerIn: parent
            anchors.verticalCenterOffset: 10
            width: Math.min(parent.width, parent.height) * 0.56
            height: width
            radius: 10
            color: Color.white

            QrCode {
                anchors.fill: parent
                anchors.margins: 8
                text: clockClient.webappUrl
            }
        }
    }

    // 4. Notifications viewer
    Item {
        anchors.fill: parent
        visible: lowerOverlay.mode === "notifications"

        Text {
            visible: !clockClient.hasToast
            anchors.centerIn: parent
            text: "No notifications"
            color: Color.lightGray
            font.pixelSize: Value.defaultTextSize
            font.bold: true
        }

        Column {
            visible: clockClient.hasToast
            anchors.centerIn: parent
            width: parent.width * 0.78
            spacing: 12

            Text {
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: "[" + clockClient.toastPriority.toUpperCase() + "] " + clockClient.toastTitle
                color: Color.yellow
                font.pixelSize: Value.defaultTextSize
                font.bold: true
                wrapMode: Text.Wrap
            }

            Text {
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                text: clockClient.toastBody
                color: Color.lightGray
                font.pixelSize: Value.smallTextSize
                wrapMode: Text.Wrap
            }

            Rectangle {
                anchors.horizontalCenter: parent.horizontalCenter
                width: 120
                height: 40
                radius: 20
                color: Color.darkGray
                Text {
                    anchors.centerIn: parent
                    text: "Dismiss"
                    color: Color.white
                    font.pixelSize: Value.smallTextSize
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: clockClient.dismissToast()
                }
            }
        }
    }

    // 5. Version dialog (hold 2 seconds to open DebugPanel)
    Item {
        anchors.fill: parent
        visible: lowerOverlay.mode === "version"

        Timer {
            id: debugHoldTimer
            interval: 2000
            repeat: false
            running: false
            onTriggered: lowerOverlay.openDebugPanel()
        }

        MouseArea {
            anchors.fill: parent
            onPressed: debugHoldTimer.start()
            onReleased: debugHoldTimer.stop()
            onCanceled: debugHoldTimer.stop()
        }

        Text {
            anchors.centerIn: parent
            width: parent.width - Value.defaultMargin
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            text: clockClient.version
            color: Color.lightGray
            font.pixelSize: Value.largeTextSize
            font.bold: true
        }
    }
}
