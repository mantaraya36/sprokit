// import QtQuick 1.0 // to target S60 5th Edition or Maemo 5
import QtQuick 1.1

Item {
	id:modBaseItem
	width:5
	height:5
	property int speakerWidth: 30
	property bool showName: false

	Rectangle {
		id: modRect
		width: (sizeRect.x*2) + (sizeRect.width)
		height: width
		anchors.verticalCenter: modBaseItem.top
		anchors.horizontalCenter: modBaseItem.left
		color: "#33003887"
		radius: width/2
		MouseArea {
			anchors.fill: parent
			drag.target: modBaseItem
			drag.axis: Drag.XandYAxis
		}
	}

	property string modulatorName: "X"
	Rectangle {
		color: "#00000000"
		border.color: "#33003887"
		width: modRect.width/2
		height: width
		radius: width / 2
		anchors.horizontalCenter: modRect.horizontalCenter
		anchors.verticalCenter: modRect.verticalCenter
	}

	Text {
		visible: modBaseItem.showName
		anchors.verticalCenter: modRect.verticalCenter
		anchors.horizontalCenter: modRect.horizontalCenter
		text: modulatorName
		color: "blue"
	}
	Rectangle {
		id: sizeRect
//		anchors.horizontalCenter: modRect.horizontalCenter
		border.color: "black"
		x: 20
		y: 0
		width: 6
		height: 6

		MouseArea {
			anchors.fill: parent
			drag.target: sizeRect
			drag.axis: Drag.XAxis
			drag.minimumX: 15
		}
	}
}
