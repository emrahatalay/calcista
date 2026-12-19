import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

/// Mod listesi. Çekmece içinde ve geniş ekranda kalıcı yan menü olarak kullanılır.
ColumnLayout {
    id: root

    property var pages: []
    property int currentIndex: 0
    signal selected(int index)
    signal settingsRequested()

    spacing: 4

    Text {
        Layout.margins: 12
        Layout.bottomMargin: 8
        text: qsTr("Calculator")
        color: Theme.text
        font.pixelSize: 22
        font.weight: Font.Bold
    }

    Repeater {
        model: root.pages
        delegate: AbstractButton {
            id: item
            required property int index
            required property var modelData
            Layout.fillWidth: true
            implicitHeight: 46
            focusPolicy: Qt.NoFocus
            hoverEnabled: true
            onClicked: root.selected(index)

            background: Rectangle {
                radius: Theme.radiusSmall
                color: item.index === root.currentIndex ? Theme.accentSoft
                     : item.hovered ? Qt.alpha(Theme.text, 0.05) : "transparent"
            }
            contentItem: RowLayout {
                spacing: 12
                Icon {
                    Layout.leftMargin: 12
                    Layout.alignment: Qt.AlignVCenter
                    name: item.modelData.icon
                    color: item.index === root.currentIndex ? Theme.accent : Theme.textMuted
                }
                Text {
                    Layout.fillWidth: true
                    text: item.modelData.title
                    color: item.index === root.currentIndex ? Theme.accent : Theme.text
                    font.pixelSize: 15
                    font.weight: item.index === root.currentIndex ? Font.DemiBold : Font.Normal
                }
            }
        }
    }

    Item { Layout.fillHeight: true }

    AbstractButton {
        id: settingsItem
        Layout.fillWidth: true
        implicitHeight: 46
        focusPolicy: Qt.NoFocus
        hoverEnabled: true
        onClicked: root.settingsRequested()
        background: Rectangle {
            radius: Theme.radiusSmall
            color: settingsItem.hovered ? Qt.alpha(Theme.text, 0.05) : "transparent"
        }
        contentItem: RowLayout {
            spacing: 12
            Icon {
                Layout.leftMargin: 12
                Layout.alignment: Qt.AlignVCenter
                name: "settings"
                color: Theme.textMuted
            }
            Text {
                Layout.fillWidth: true
                text: qsTr("Settings")
                color: Theme.text
                font.pixelSize: 15
            }
        }
    }
}
