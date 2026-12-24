import QtQuick

import Components

// Analog clock face driven directly by org.bee.Clock time properties (no polling timer).
Circle {
	id: clock

	color: Color.transparent

	property int hours: clockClient.localHour
	property int minutes: clockClient.localMinute
	property int seconds: clockClient.localSecond

	readonly property int hourHandWidthScale: 25
	readonly property int minuteHandWidthScale: 30
	readonly property int secondHandWidthScale: 35
	readonly property int centerPointScale: 15

	property alias hourColor: hourPointer.color
	property alias minuteColor: minutePointer.color
	property alias secondColor: secondPointer.color

	Rectangle {
		id: minutePointer
		width: parent.width / minuteHandWidthScale
		height: clock.height / 2.5
		anchors.horizontalCenter: clock.horizontalCenter
		y: clock.height / 2 - height

		color: Color.blue
		radius: 3

		transformOrigin: Item.Bottom
		transform: Rotation {
			origin.x: minutePointer.width / 2
			origin.y: minutePointer.height
			angle: (clock.minutes * 6)

			Behavior on angle {
				SpringAnimation {
					spring: 2
					damping: 0.2
					modulus: 360
				}
			}
		}
	}

	Rectangle {
		id: hourPointer
		width: parent.width / hourHandWidthScale
		height: clock.height / 4
		anchors.horizontalCenter: clock.horizontalCenter
		y: clock.height / 2 - height

		color: Color.red
		radius: 3

		transform: Rotation {
			origin.x: hourPointer.width / 2
			origin.y: hourPointer.height
			angle: (clock.hours * 30) + (clock.minutes * 0.5)

			Behavior on angle {
				SpringAnimation {
					spring: 2
					damping: 0.2
					modulus: 360
				}
			}
		}
	}

	Rectangle {
		id: secondPointer
		width: parent.width / secondHandWidthScale
		height: clock.height / 2
		anchors.horizontalCenter: clock.horizontalCenter
		y: clock.height / 2 - height

		color: Color.green1
		radius: 3

		transform: Rotation {
			origin.x: secondPointer.width / 2
			origin.y: secondPointer.height
			angle: (clock.seconds * 6)

			Behavior on angle {
				SpringAnimation {
					spring: 2
					damping: 0.2
					modulus: 360
				}
			}
		}
	}

	Circle {
		id: centerPoint
		width: parent.width / centerPointScale
		height: width
		anchors.centerIn: parent

		color: Color.darkGray
	}
}
