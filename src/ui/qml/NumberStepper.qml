import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

/// Etiketli tamsayı girişi ve +/- düğmeleri.
ColumnLayout {
    id: root

    property string label
    property int value: 0
    property int from: 0
    property int to: 9999
    signal edited(int value)

    spacing: 4

    Text {
        visible: text !== ""
        text: root.label
        color: Theme.textMuted
        font.pixelSize: 12
    }
    RowLayout {
        spacing: 4
        IconButton {
            iconName: "minus"
            enabled: root.value > root.from
            onClicked: root.edited(root.value - 1)
        }
        AppTextField {
            Layout.fillWidth: true
            Layout.minimumWidth: 56
            horizontalAlignment: Text.AlignHCenter
            text: root.value
            inputMethodHints: Qt.ImhDigitsOnly
            validator: IntValidator { bottom: root.from; top: root.to }
            onTextEdited: if (acceptableInput) root.edited(parseInt(text))
        }
        IconButton {
            iconName: "plus"
            enabled: root.value < root.to
            onClicked: root.edited(root.value + 1)
        }
    }
}
