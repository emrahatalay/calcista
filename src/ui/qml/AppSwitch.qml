import QtQuick
import QtQuick.Controls.Basic

Switch {
    id: control

    focusPolicy: Qt.NoFocus
    padding: 0
    implicitWidth: 46
    implicitHeight: 28
    contentItem: null

    indicator: Rectangle {
        anchors.fill: parent
        radius: height / 2
        color: control.checked ? Theme.accent : Theme.keyFunction
        border.width: control.checked ? 0 : 1
        border.color: Theme.border
        Behavior on color { ColorAnimation { duration: Theme.animationDuration } }

        Rectangle {
            x: control.checked ? parent.width - width - 3 : 3
            anchors.verticalCenter: parent.verticalCenter
            width: 22
            height: 22
            radius: 11
            color: control.checked ? Theme.accentText : Theme.textMuted
            Behavior on x { NumberAnimation { duration: Theme.animationDuration; easing.type: Easing.OutCubic } }
        }
    }
}
