import QtQuick

import Components

// Ported from app/src/qml/Panels/SevenSegmentPanel.qml:
// 5-digit Days readout centered on top, with HH / MM / SS half-scale below.
RoundPanel {
    id: sevenSegmentPanel

    property real daysToTimeAspectRatio: 0.5
    property color segmentColor: clockClient.activeAccentColor
    property bool initialized: clockClient.activeInitialized

    backgroundColor: clockClient.activeBaseColor

    signal clicked()

    RoundImage {
        anchors.fill: parent
        source: clockClient.activeBackgroundUrl
        imageOpacity: clockClient.activeBackgroundOpacity
    }

    Item {
        anchors.fill: parent
        visible: sevenSegmentPanel.initialized

        Item {
            id: daysSegments
            property int number: parseInt(clockClient.breakdownDays) || 0
            property int digitCount: 5
            property int spacing: 10
            property int digitWidth: 100
            property int digitHeight: 200
            property string numberString: number.toString().padStart(digitCount, "0")

            anchors.centerIn: parent
            width: digitCount * (digitWidth + spacing)
            height: digitHeight

            Row {
                spacing: daysSegments.spacing
                Repeater {
                    model: daysSegments.digitCount
                    SevenSegmentDisplay {
                        width: daysSegments.digitWidth
                        height: daysSegments.digitHeight
                        digit: parseInt(daysSegments.numberString.charAt(index)) || 0
                        color: sevenSegmentPanel.segmentColor
                    }
                }
            }
        }

        Item {
            id: hoursSegments
            property string numberString: clockClient.breakdownHours.padStart(2, "0")
            property int spacing: 10
            property int digitWidth: daysSegments.digitWidth * sevenSegmentPanel.daysToTimeAspectRatio
            property int digitHeight: daysSegments.digitHeight * sevenSegmentPanel.daysToTimeAspectRatio

            anchors.top: daysSegments.bottom
            anchors.left: daysSegments.left
            anchors.leftMargin: Value.defaultMargin
            width: 2 * (digitWidth + spacing)
            height: digitHeight

            Row {
                spacing: hoursSegments.spacing
                Repeater {
                    model: 2
                    SevenSegmentDisplay {
                        width: hoursSegments.digitWidth
                        height: hoursSegments.digitHeight
                        digit: parseInt(hoursSegments.numberString.charAt(index)) || 0
                        color: sevenSegmentPanel.segmentColor
                    }
                }
            }
        }

        Item {
            id: minutesSegments
            property string numberString: clockClient.breakdownMinutes.padStart(2, "0")
            property int spacing: 10
            property int digitWidth: daysSegments.digitWidth * sevenSegmentPanel.daysToTimeAspectRatio
            property int digitHeight: daysSegments.digitHeight * sevenSegmentPanel.daysToTimeAspectRatio

            anchors.top: daysSegments.bottom
            anchors.horizontalCenter: daysSegments.horizontalCenter
            width: 2 * (digitWidth + spacing)
            height: digitHeight

            Row {
                spacing: minutesSegments.spacing
                Repeater {
                    model: 2
                    SevenSegmentDisplay {
                        width: minutesSegments.digitWidth
                        height: minutesSegments.digitHeight
                        digit: parseInt(minutesSegments.numberString.charAt(index)) || 0
                        color: sevenSegmentPanel.segmentColor
                    }
                }
            }
        }

        Item {
            id: secondsSegments
            property string numberString: clockClient.breakdownSeconds.padStart(2, "0")
            property int spacing: 10
            property int digitWidth: daysSegments.digitWidth * sevenSegmentPanel.daysToTimeAspectRatio
            property int digitHeight: daysSegments.digitHeight * sevenSegmentPanel.daysToTimeAspectRatio

            anchors.top: daysSegments.bottom
            anchors.right: daysSegments.right
            anchors.rightMargin: Value.defaultMargin
            width: 2 * (digitWidth + spacing)
            height: digitHeight

            Row {
                spacing: secondsSegments.spacing
                Repeater {
                    model: 2
                    SevenSegmentDisplay {
                        width: secondsSegments.digitWidth
                        height: secondsSegments.digitHeight
                        digit: parseInt(secondsSegments.numberString.charAt(index)) || 0
                        color: sevenSegmentPanel.segmentColor
                    }
                }
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: sevenSegmentPanel.clicked()
    }
}
