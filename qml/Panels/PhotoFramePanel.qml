import QtQuick

import Components

RoundPanel {
    id: photoFramePanel

    backgroundColor: Color.black

    signal clicked()

    RoundImage {
        anchors.fill: parent
        source: clockClient.activeBackgroundUrl
        imageOpacity: clockClient.activeBackgroundOpacity
    }

    Text {
        visible: clockClient.activeBackgroundUrl === ""
        anchors.centerIn: parent
        text: "No photo configured"
        color: Color.lightGray
        font.pixelSize: Value.largeTextSize
    }

    MouseArea {
        anchors.fill: parent
        onClicked: photoFramePanel.clicked()
    }
}
