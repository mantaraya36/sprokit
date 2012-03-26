// import QtQuick 1.0 // to target S60 5th Edition or Maemo 5
import QtQuick 1.1

Rectangle {
	id: speakerCanvas
	width: 300
	height: 300
	color: "#d3dbd1"
	property bool locked:true

	Rectangle {
		id:lockRect
		width: 15
		height: 15
		border.color: "black"
		color: speakerCanvas.locked ? "red": "#00000000"
		anchors.right: parent.right
		anchors.rightMargin: 5
		anchors.bottom: parent.bottom
		anchors.bottomMargin: 5

		MouseArea {
			anchors.fill: parent
			onClicked: {
				speakerCanvas.locked = !speakerCanvas.locked
			}
		}
	}
}
