import QtQuick
import QtQuick.Layouts

import Components

// Full-screen diagnostics overlay opened by holding the Version dialog for 2 seconds.
Rectangle {
    id: debugPanel
    color: "#141a22"

    signal closeRequested()

    property int activeTab: 0

    Component.onCompleted: clockClient.refreshDiagnostics()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        RowLayout {
            Layout.fillWidth: true

            Text {
                Layout.fillWidth: true
                text: "Diagnostics  •  " + clockClient.displayDate + " " + clockClient.displayTime
                color: Color.white
                font.pixelSize: Value.defaultTextSize
                font.bold: true
            }

            Rectangle {
                width: 110
                height: 44
                radius: 22
                color: Color.green1
                Text {
                    anchors.centerIn: parent
                    text: "Close"
                    color: Color.white
                    font.pixelSize: Value.smallTextSize
                    font.bold: true
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: debugPanel.closeRequested()
                }
            }
        }

        Row {
            spacing: 12
            Repeater {
                model: ["Services", "State", "Actions"]
                delegate: Rectangle {
                    width: 150
                    height: 44
                    radius: 8
                    color: debugPanel.activeTab === index ? Color.green1 : Color.darkGray
                    Text {
                        anchors.centerIn: parent
                        text: modelData
                        color: Color.white
                        font.pixelSize: Value.smallTextSize
                        font.bold: debugPanel.activeTab === index
                    }
                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            debugPanel.activeTab = index
                            if (index === 0) clockClient.refreshDiagnostics()
                        }
                    }
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 12
            color: "#0b0e12"

            // Tab 0: Attached service versions & health
            Text {
                visible: debugPanel.activeTab === 0
                anchors.fill: parent
                anchors.margins: 20
                text: clockClient.serviceVersionsText
                color: Color.lightGray
                font.family: "monospace"
                font.pixelSize: 22
                lineHeight: 1.4
            }

            // Tab 1: Live clock-core & environment state
            Text {
                visible: debugPanel.activeTab === 1
                anchors.fill: parent
                anchors.margins: 20
                text: "Connected : " + (clockClient.connected ? "yes" : "no") +
                      "\nRevision  : " + clockClient.revision +
                      "\nUptime    : " + clockClient.uptimeSeconds + " s" +
                      "\nTimezone  : " + clockClient.timezone +
                      "\nActive App: " + clockClient.activeApp + " (" + clockClient.activeWatchface + ")" +
                      "\nVolume    : desired=" + clockClient.volumeDesired + "% actual=" + clockClient.volumeActual + "% (" + clockClient.audioStatus + ")" +
                      "\nBrightness: desired=" + clockClient.brightnessDesired + "% actual=" + clockClient.brightnessActual + "% (" + clockClient.backlightStatus + ")" +
                      "\nSensors   : " + clockClient.co2Text + "  |  " + clockClient.tempText + "  |  " + clockClient.humidityText +
                      "\nWebapp URL: " + clockClient.webappUrl +
                      "\nOccurrences: " + clockClient.recordedOccurrences
                color: Color.lightGray
                font.family: "monospace"
                font.pixelSize: 19
                lineHeight: 1.45
            }

            // Tab 2: Quick diagnostic actions
            Column {
                visible: debugPanel.activeTab === 2
                anchors.centerIn: parent
                spacing: 18

                Repeater {
                    model: [
                        { label: "Refresh Service Versions", action: "diag" },
                        { label: "Refresh Sensors", action: "sensors" },
                        { label: "Next Watchface", action: "next" },
                        { label: "Open Webapp QR Setup", action: "setup" }
                    ]
                    delegate: Rectangle {
                        width: 320
                        height: 54
                        radius: 10
                        color: Color.darkGray
                        Text {
                            anchors.centerIn: parent
                            text: modelData.label
                            color: Color.white
                            font.pixelSize: Value.defaultTextSize
                        }
                        MouseArea {
                            anchors.fill: parent
                            onClicked: {
                                if (modelData.action === "diag") clockClient.refreshDiagnostics()
                                else if (modelData.action === "sensors") clockClient.refreshSensors()
                                else if (modelData.action === "next") clockClient.nextApp()
                                else if (modelData.action === "setup") {
                                    debugPanel.closeRequested()
                                    clockClient.startSetup()
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
