import QtQuick

import Components

// Ported from app/src/qml/Panels/CanaryPanel.qml: canary rotates from upright (0 deg)
// to upside-down (180 deg) as CO2 rises from goodThreshold to dangerThreshold.
RoundPanel {
    id: canaryPanel

    property color textColor: "white"
    property int goodThreshold: 400
    property int dangerThreshold: 1000

    backgroundColor: Color.black

    signal clicked()

    RoundImage {
        anchors.fill: parent
        source: clockClient.activeBackgroundUrl
        imageOpacity: clockClient.activeBackgroundOpacity
    }

    property real co2PartsPerMillion: clockClient.co2Ppm
    property real temperatureCelsius: clockClient.temperatureC
    property real humidityPercentage: clockClient.humidityPct

    property real factor: {
        var range = dangerThreshold - goodThreshold
        if (range <= 0) return 0
        return Math.max(0.0, Math.min(1.0, (co2PartsPerMillion - goodThreshold) / range))
    }

    Item {
        id: canaryItem

        width: parent.width / 2
        height: width
        clip: true

        x: parent.width / 2 - width * (290 / 512)
        y: parent.height / 2 - height * (453 / 511)

        transform: Rotation {
            origin.x: canaryItem.width * (290 / 512)
            origin.y: canaryItem.height * (453 / 511)
            angle: canaryPanel.factor * 180

            Behavior on angle {
                SpringAnimation { spring: 1.5; damping: 0.4 }
            }
        }

        Image {
            anchors.fill: parent
            source: "../Resources/Icons/canary.png"
            fillMode: Image.PreserveAspectFit
            smooth: true
            mipmap: true
        }
    }

    Column {
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 28
        spacing: 6

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: clockClient.co2Text
            font.pixelSize: Value.largeTextSize
            font.bold: true
            color: canaryPanel.textColor
            style: Text.Outline
            styleColor: Qt.rgba(0, 0, 0, 0.4)
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 16

            Text {
                text: clockClient.tempText
                font.pixelSize: Value.defaultTextSize
                color: canaryPanel.textColor
                style: Text.Outline
                styleColor: Qt.rgba(0, 0, 0, 0.4)
            }
            Text {
                text: clockClient.humidityText
                font.pixelSize: Value.defaultTextSize
                color: canaryPanel.textColor
                style: Text.Outline
                styleColor: Qt.rgba(0, 0, 0, 0.4)
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: canaryPanel.clicked()
    }
}
