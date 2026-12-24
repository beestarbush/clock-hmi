import QtQuick
import QtQuick.Layouts

import Components

RoundPanel {
    id: countdownPanel

    backgroundColor: Color.black
    property color textColor: Color.lightGray
    property int valueTextSize: width * 0.095
    property int labelTextSize: width * 0.045

    signal clicked()

    Column {
        anchors.centerIn: parent
        spacing: Value.defaultMargin

        GridLayout {
            columns: 2
            anchors.horizontalCenter: parent.horizontalCenter
            visible: !clockClient.breakdownFinished

            Text {
                text: clockClient.breakdownDays
                font.pixelSize: countdownPanel.valueTextSize
                font.bold: true
                color: countdownPanel.textColor
                horizontalAlignment: Text.AlignRight
                Layout.fillWidth: true
                Layout.rightMargin: Value.defaultMargin
            }
            Text { text: "Days"; font.pixelSize: countdownPanel.labelTextSize; color: countdownPanel.textColor }

            Text {
                text: clockClient.breakdownHours
                font.pixelSize: countdownPanel.valueTextSize
                font.bold: true
                color: countdownPanel.textColor
                horizontalAlignment: Text.AlignRight
                Layout.fillWidth: true
                Layout.rightMargin: Value.defaultMargin
            }
            Text { text: "Hours"; font.pixelSize: countdownPanel.labelTextSize; color: countdownPanel.textColor }

            Text {
                text: clockClient.breakdownMinutes
                font.pixelSize: countdownPanel.valueTextSize
                font.bold: true
                color: countdownPanel.textColor
                horizontalAlignment: Text.AlignRight
                Layout.fillWidth: true
                Layout.rightMargin: Value.defaultMargin
            }
            Text { text: "Minutes"; font.pixelSize: countdownPanel.labelTextSize; color: countdownPanel.textColor }

            Text {
                text: clockClient.breakdownSeconds
                font.pixelSize: countdownPanel.valueTextSize
                font.bold: true
                color: countdownPanel.textColor
                horizontalAlignment: Text.AlignRight
                Layout.fillWidth: true
                Layout.rightMargin: Value.defaultMargin
            }
            Text { text: "Seconds"; font.pixelSize: countdownPanel.labelTextSize; color: countdownPanel.textColor }
        }

        Text {
            visible: clockClient.breakdownFinished
            anchors.horizontalCenter: parent.horizontalCenter
            text: "FINISHED"
            color: Color.green1
            font.pixelSize: Value.extraLargeTextSize
            font.bold: true
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: countdownPanel.clicked()
    }
}
