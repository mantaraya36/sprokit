// import QtQuick 1.0 // to target S60 5th Edition or Maemo 5
import QtQuick 1.1

Item {
	id:speakerItem
	width:10
	height:10
	property bool locked: parent.locked

	property string speakerName: "X"

	Rectangle {
		id: speakerRect
		width: 30
		height: 30
		anchors.verticalCenter: speakerItem.top
		anchors.horizontalCenter: speakerItem.left
		color: "#33003887"
		radius: 5
		border.color: "black"
		MouseArea {
			anchors.fill: parent
			drag.target: speakerItem
			drag.axis: Drag.XandYAxis
			drag.minimumX: 0
			drag.minimumY: 0
			enabled: !speakerItem.locked
		}
	}

	Text {
		anchors.verticalCenter: speakerRect.verticalCenter
		anchors.horizontalCenter: speakerRect.horizontalCenter
		text: speakerName
	}
}
