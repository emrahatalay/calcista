import QtQuick
import QtQuick.Controls.Basic

/// Tuş takımı düğmesi. kind: "number", "function", "operator", "equals", "toggle"
AbstractButton {
    id: control

    property string kind: "number"
    property string iconName
    property bool active: false
    property real fontScale: 1.0

    focusPolicy: Qt.NoFocus
    implicitWidth: 64
    implicitHeight: 52
    hoverEnabled: true

    readonly property color baseColor: {
        if (kind === "equals" || (kind === "toggle" && active))
            return Theme.accent
        if (kind === "operator")
            return Theme.keyOperator
        if (kind === "number")
            return Theme.keyNumber
        return Theme.keyFunction
    }
    readonly property color labelColor: {
        if (kind === "equals" || (kind === "toggle" && active))
            return Theme.accentText
        if (kind === "operator")
            return Theme.accent
        return Theme.text
    }

    contentItem: Item {
        Text {
            anchors.centerIn: parent
            visible: !control.iconName
            text: control.text
            color: control.enabled ? control.labelColor : Theme.textMuted
            opacity: control.enabled ? 1 : 0.45
            font.pixelSize: Math.max(13, Math.min(control.height * 0.4, control.width * 0.3, 30)) * control.fontScale
                            * (control.text.length > 4 ? 0.72 : 1)
            font.weight: control.kind === "number" ? Font.Normal : Font.Medium
            font.features: { "tnum": 1 }
        }
        Icon {
            anchors.centerIn: parent
            visible: !!control.iconName
            name: control.iconName
            color: control.labelColor
            size: Math.min(26, control.height * 0.45)
        }
    }

    background: Rectangle {
        radius: Math.min(Theme.radius, control.height / 2.6)
        color: control.baseColor
        border.width: Theme.dark || control.kind !== "number" ? 0 : 1
        border.color: Theme.border

        Rectangle {
            anchors.fill: parent
            radius: parent.radius
            color: Theme.keyPressedOverlay
            opacity: control.down ? 1 : (control.hovered ? 0.5 : 0)
            Behavior on opacity { NumberAnimation { duration: Theme.animationDuration } }
        }
    }

    scale: down ? 0.96 : 1
    Behavior on scale { NumberAnimation { duration: 90; easing.type: Easing.OutQuad } }
}
