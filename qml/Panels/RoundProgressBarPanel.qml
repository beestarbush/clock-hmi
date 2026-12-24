import QtQuick

import Components

// Concentric circular progress rings for TimeElapsed (years/weeks, days, hours, minutes, seconds).
RoundPanel {
    id: progressPanel

    property color barColor: Color.green1
    property color textColor: Color.white
    property int barThickness: width / 35

    readonly property int totalDays: parseInt(clockClient.breakdownDays) || 0
    readonly property int daysInCurrentYear: totalDays % 365
    readonly property int weeksInCurrentYear: Math.floor(daysInCurrentYear / 7)
    readonly property int remainingDays: clockClient.breakdownYears > 0
                                         ? (daysInCurrentYear % 7)
                                         : clockClient.breakdownDaysInWeek

    backgroundColor: Color.black

    signal clicked()

    RoundImage {
        anchors.fill: parent
        source: clockClient.activeBackgroundUrl
        imageOpacity: clockClient.activeBackgroundOpacity
    }

    Item {
        anchors.fill: parent

        RoundProgressBar {
            id: secondsBar
            anchors.fill: parent
            color: Qt.darker(progressPanel.barColor, 1.9)
            thickness: progressPanel.barThickness
            showLabel: false
            progress: parseInt(clockClient.breakdownSeconds) || 0
            divisor: 60
        }

        RoundProgressBar {
            id: minutesBar
            anchors.centerIn: parent
            width: secondsBar.width - (progressPanel.barThickness * 2)
            height: width
            color: Qt.darker(progressPanel.barColor, 1.6)
            thickness: progressPanel.barThickness
            progress: parseInt(clockClient.breakdownMinutes) || 0
            divisor: 60
        }

        RoundProgressBar {
            id: hoursBar
            anchors.centerIn: parent
            width: minutesBar.width - (progressPanel.barThickness * 2)
            height: width
            color: Qt.darker(progressPanel.barColor, 1.3)
            thickness: progressPanel.barThickness
            progress: parseInt(clockClient.breakdownHours) || 0
            divisor: 24
        }

        RoundProgressBar {
            id: daysBar
            anchors.centerIn: parent
            width: hoursBar.width - (progressPanel.barThickness * 2)
            height: width
            color: progressPanel.barColor
            thickness: progressPanel.barThickness
            progress: clockClient.breakdownYears > 0
                      ? ((parseInt(clockClient.breakdownDays) || 0) % 365)
                      : clockClient.breakdownDaysInWeek
            divisor: clockClient.breakdownYears > 0 ? 365 : 7
        }

        Text {
            id: centerValue
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.verticalCenter
            font.pixelSize: progressPanel.width * 0.13
            color: progressPanel.textColor
            font.bold: true
            text: clockClient.breakdownYears > 0 ? clockClient.breakdownYears : clockClient.breakdownWeeks
        }

        Text {
            id: centerLabel
            anchors.top: centerValue.bottom
            anchors.horizontalCenter: centerValue.horizontalCenter
            color: progressPanel.textColor
            font.pixelSize: progressPanel.width * 0.06
            text: clockClient.breakdownYears > 0 ? "jaar" : "weken"
        }

        // Ported from app master commit 1bf78ec: week and day subtext below center label.
        Text {
            anchors.top: centerLabel.bottom
            anchors.topMargin: progressPanel.width * 0.02
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width * 0.65
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            color: progressPanel.textColor
            font.pixelSize: progressPanel.width * 0.035
            text: clockClient.breakdownYears > 0
                  ? (progressPanel.weeksInCurrentYear + " " +
                     (progressPanel.weeksInCurrentYear === 1 ? "week" : "weken") + " en " +
                     progressPanel.remainingDays + " " +
                     (progressPanel.remainingDays === 1 ? "dag" : "dagen"))
                  : (progressPanel.remainingDays + " " +
                     (progressPanel.remainingDays === 1 ? "dag" : "dagen"))
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: progressPanel.clicked()
    }
}
