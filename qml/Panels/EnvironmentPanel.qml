import QtQuick

import Components

RoundPanel {
    id: environmentPanel

    backgroundColor: Color.black

    signal clicked()

    Column {
        anchors.centerIn: parent
        spacing: Value.largeMargin

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: clockClient.activeTitle
            color: Color.green1
            font.pixelSize: Value.largeTextSize
            font.bold: true
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 42

            Column {
                spacing: 8
                Text { text: "CO₂"; color: Color.lightGray; font.pixelSize: Value.defaultTextSize; anchors.horizontalCenter: parent.horizontalCenter }
                Text { text: clockClient.co2Text; color: Color.white; font.pixelSize: 40; font.bold: true; anchors.horizontalCenter: parent.horizontalCenter }
            }
            Column {
                spacing: 8
                Text { text: "Temp"; color: Color.lightGray; font.pixelSize: Value.defaultTextSize; anchors.horizontalCenter: parent.horizontalCenter }
                Text { text: clockClient.tempText; color: Color.white; font.pixelSize: 40; font.bold: true; anchors.horizontalCenter: parent.horizontalCenter }
            }
            Column {
                spacing: 8
                Text { text: "Humidity"; color: Color.lightGray; font.pixelSize: Value.defaultTextSize; anchors.horizontalCenter: parent.horizontalCenter }
                Text { text: clockClient.humidityText; color: Color.white; font.pixelSize: 40; font.bold: true; anchors.horizontalCenter: parent.horizontalCenter }
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: environmentPanel.clicked()
    }
}
