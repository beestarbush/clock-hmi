import QtQuick

import Components

// Transparent-center RingMenu matching the original UpperMenuOverlay:
// tapping the center closes the menu; selecting an icon opens its dialog in LowerMenuOverlay.
Item {
    id: overlay

    signal close()

    property Item lowerOverlay
    property int selectedMenu: 0

    function syncLower() {
        if (!lowerOverlay) return
        if (!visible) {
            lowerOverlay.mode = "none"
            return
        }
        if (selectedMenu === 1) lowerOverlay.mode = "volume"
        else if (selectedMenu === 2) lowerOverlay.mode = "brightness"
        else if (selectedMenu === 3) lowerOverlay.mode = "customize"
        else if (selectedMenu === 4) lowerOverlay.mode = "notifications"
        else if (selectedMenu === 5) lowerOverlay.mode = "version"
        else lowerOverlay.mode = "none"
    }

    onVisibleChanged: syncLower()
    onSelectedMenuChanged: syncLower()

    ListModel {
        id: ringModel
        ListElement { label: "Home"; icon: "../Resources/Icons/home.svg" }
        ListElement { label: "Volume"; icon: "../Resources/Icons/speaker.svg" }
        ListElement { label: "Brightness"; icon: "../Resources/Icons/brightness.svg" }
        ListElement { label: "Customize"; icon: "../Resources/Icons/customize.svg" }
        ListElement { label: "Notifications"; icon: "../Resources/Icons/notifications.svg" }
        ListElement { label: "Version"; icon: "../Resources/Icons/version.svg" }
    }

    RingMenu {
        id: mainRingMenu
        anchors.fill: parent
        model: ringModel
        onItemSelected: function(idx) {
            if (!overlay.visible) return
            overlay.selectedMenu = idx
        }

        // Transparent center: tap anywhere inside the ring to close the menu.
        Circle {
            anchors.centerIn: parent
            width: mainRingMenu.width - 200
            height: width
            color: "transparent"

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    overlay.close()
                    mainRingMenu.reset()
                }
            }
        }
    }
}
