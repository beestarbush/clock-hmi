import QtQuick

import Components

Panel {
    id: watchfacesPanel

    signal clicked()

    PanelContainer {
        id: container
        anchors.fill: parent

        currentIndex: {
            if (clockClient.activeWatchface === "analog-clock") return 0
            if (clockClient.activeWatchface === "seven-segment") return 1
            if (clockClient.activeWatchface === "countdown-timer") return 2
            if (clockClient.activeWatchface === "round-progress-bar") return 3
            if (clockClient.activeWatchface === "canary-face") return 4
            if (clockClient.activeWatchface === "date-frame") return 5
            if (clockClient.activeWatchface === "photo-frame") return 6
            return 0
        }

        ClockPanel {
            onClicked: watchfacesPanel.clicked()
            backgroundColor: clockClient.activeBaseColor
        }
        SevenSegmentPanel {
            onClicked: watchfacesPanel.clicked()
        }
        CountdownPanel {
            onClicked: watchfacesPanel.clicked()
            backgroundColor: clockClient.activeBaseColor
            textColor: clockClient.activeAccentColor
        }
        RoundProgressBarPanel {
            onClicked: watchfacesPanel.clicked()
            barColor: clockClient.activeBaseColor
            textColor: clockClient.activeAccentColor
        }
        CanaryPanel {
            onClicked: watchfacesPanel.clicked()
            textColor: clockClient.activeAccentColor
        }
        DateFramePanel {
            onClicked: watchfacesPanel.clicked()
            textColor: clockClient.activeAccentColor
        }
        PhotoFramePanel {
            onClicked: watchfacesPanel.clicked()
        }
    }
}
