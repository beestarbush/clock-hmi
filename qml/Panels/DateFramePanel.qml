import QtQuick

import Components

RoundPanel {
    id: dateFramePanel

    backgroundColor: Color.black
    property color textColor: Color.white

    signal clicked()

    RoundImage {
        anchors.fill: parent
        source: clockClient.activeBackgroundUrl
        imageOpacity: clockClient.activeBackgroundOpacity
    }

    Item {
        id: dateContainer
        anchors.fill: parent

        property bool hasDateParts: clockClient.localYear > 0 && clockClient.localMonth > 0 &&
                                    clockClient.localDay > 0 && clockClient.localDayOfWeek > 0
        property var monthNames: ["", "January", "February", "March", "April", "May", "June",
                                  "July", "August", "September", "October", "November", "December"]
        property var dayNames: ["", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"]

        Text {
            anchors.bottom: dayText.top
            anchors.bottomMargin: Value.defaultMargin
            anchors.horizontalCenter: parent.horizontalCenter
            text: dateContainer.hasDateParts ? dateContainer.dayNames[clockClient.localDayOfWeek].toUpperCase() : ""
            font.pixelSize: Value.largeTextSize
            font.bold: true
            color: dateFramePanel.textColor
        }

        Text {
            id: dayText
            anchors.centerIn: parent
            text: dateContainer.hasDateParts ? clockClient.localDay : "--"
            font.pixelSize: parent.width * 0.36
            font.bold: true
            color: dateFramePanel.textColor
        }

        Rectangle {
            id: separator
            anchors.top: dayText.bottom
            anchors.topMargin: Value.defaultMargin * 0.35
            anchors.horizontalCenter: parent.horizontalCenter
            width: parent.width * 0.6
            height: 2
            radius: 1
            color: dateFramePanel.textColor
            opacity: 0.5
            visible: dateContainer.hasDateParts
        }

        Text {
            anchors.top: separator.bottom
            anchors.topMargin: Value.defaultMargin * 0.35
            anchors.horizontalCenter: parent.horizontalCenter
            text: dateContainer.hasDateParts
                  ? (dateContainer.monthNames[clockClient.localMonth] + " " + clockClient.localYear).toUpperCase()
                  : clockClient.displayDate
            font.pixelSize: Value.largeTextSize
            font.bold: true
            color: dateFramePanel.textColor
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: dateFramePanel.clicked()
    }
}
