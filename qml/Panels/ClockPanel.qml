import QtQuick

import Components

RoundPanel {
    id: clockPanel

    backgroundColor: Color.black

    signal clicked()

    RoundImage {
        anchors.fill: parent
        source: clockClient.activeBackgroundUrl
        imageOpacity: clockClient.activeBackgroundOpacity
    }

    Clock {
        id: clock
        anchors.centerIn: parent
        width: parent.width - (Value.defaultMargin * 2)
        height: width
        hourColor: clockClient.activeHourColor
        minuteColor: clockClient.activeMinuteColor
        secondColor: clockClient.activeSecondColor
    }

    MouseArea {
        anchors.fill: parent
        onClicked: clockPanel.clicked()
    }
}
