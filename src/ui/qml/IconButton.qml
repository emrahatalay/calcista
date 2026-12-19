import QtQuick
import QtQuick.Controls.Basic

ToolButton {
    id: control

    property string iconName
    /// Üzerine gelince çıkan ve ekran okuyucunun okuduğu açıklama.
    property string hint
    property color iconColor: Theme.text
    property bool selected: false

    focusPolicy: Qt.NoFocus
    implicitWidth: 40
    implicitHeight: 40
    hoverEnabled: true
    Accessible.name: hint

    // Ekli ToolTip özelliği QtQuick.Controls ana modülünü gerektirir; Basic bileşeni yeter.
    ToolTip {
        visible: control.hovered && text !== ""
        delay: 600
        text: control.hint
    }

    contentItem: Icon {
        name: control.iconName
        color: control.selected ? Theme.accent : control.iconColor
        size: 22
        opacity: control.enabled ? 1 : 0.4
    }

    background: Rectangle {
        radius: Theme.radiusSmall
        color: control.selected ? Theme.accentSoft
             : control.down ? Theme.keyPressedOverlay
             : control.hovered ? Qt.alpha(Theme.text, 0.05) : "transparent"
    }
}
