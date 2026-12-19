import QtQuick
import QtQuick.Controls.Basic

/// Seçenekler arasında tek seçim: DEG/RAD/GRAD, taban, sözcük uzunluğu…
Rectangle {
    id: root

    property var model: []
    property int currentIndex: 0
    property bool compact: false
    signal activated(int index)

    implicitHeight: compact ? 30 : 36
    implicitWidth: row.implicitWidth + 6
    radius: height / 2
    color: Theme.keyFunction

    Row {
        id: row
        anchors.fill: parent
        anchors.margins: 3

        Repeater {
            model: root.model
            delegate: AbstractButton {
                id: segment
                required property int index
                required property var modelData

                focusPolicy: Qt.NoFocus
                width: Math.max(implicitWidth, (root.width - 6) / root.model.length)
                height: row.height
                implicitWidth: label.implicitWidth + (root.compact ? 16 : 24)
                onClicked: root.activated(index)

                background: Rectangle {
                    radius: height / 2
                    color: segment.index === root.currentIndex ? Theme.segmentSelected : "transparent"
                    border.width: segment.index === root.currentIndex && !Theme.dark ? 1 : 0
                    border.color: Theme.border
                    Behavior on color { ColorAnimation { duration: Theme.animationDuration } }
                }
                contentItem: Text {
                    id: label
                    text: segment.modelData
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: root.compact ? 12 : 13
                    font.weight: segment.index === root.currentIndex ? Font.DemiBold : Font.Normal
                    color: segment.index === root.currentIndex ? Theme.text : Theme.textMuted
                }
            }
        }
    }
}
