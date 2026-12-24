import QtQuick
import BeeMedia 1.0

// Renders a Store-backed static image or animated GIF clipped cleanly to a circle.
Item {
    id: root
    property string source: ""
    property real imageOpacity: 1.0

    visible: source !== ""

    RoundAnimatedImage {
        anchors.fill: parent
        source: root.source
        opacity: root.imageOpacity
    }
}
