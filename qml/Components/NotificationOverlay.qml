import QtQuick

import Components

Item {
    id: overlay
    visible: clockClient.hasToast

    Rectangle {
        width: parent.width * 0.72
        height: 76
        radius: 14
        anchors.top: parent.top
        anchors.topMargin: parent.height * 0.14
        anchors.horizontalCenter: parent.horizontalCenter
        color: clockClient.toastPriority === "warning" ? "#7c2d12" : "#1e3a5f"
        border.color: Color.yellow
        border.width: 2

        Row {
            anchors.fill: parent
            anchors.margins: 12
            spacing: 12

            Column {
                width: parent.width - 96
                anchors.verticalCenter: parent.verticalCenter
                Text {
                    text: "[" + clockClient.toastPriority.toUpperCase() + "] " + clockClient.toastTitle
                    color: Color.white
                    font.pixelSize: Value.smallTextSize
                    font.bold: true
                    elide: Text.ElideRight
                    width: parent.width
                }
                Text {
                    text: clockClient.toastBody
                    color: Color.lightGray
                    font.pixelSize: 15
                    elide: Text.ElideRight
                    width: parent.width
                }
            }

            Rectangle {
                width: 80
                height: 36
                radius: 8
                color: Color.darkGray
                anchors.verticalCenter: parent.verticalCenter
                Text {
                    anchors.centerIn: parent
                    text: "Dismiss"
                    color: Color.white
                    font.pixelSize: 14
                }
                MouseArea {
                    anchors.fill: parent
                    onClicked: clockClient.dismissToast()
                }
            }
        }
    }
}
