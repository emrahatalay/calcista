import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

/// Geliştiricinin GitHub profili; tıklanınca tarayıcıda açılır. Resim uygulamaya gömülüdür.
AbstractButton {
    id: root

    readonly property string userName: "emrahatalay"
    readonly property url profileUrl: "https://github.com/" + userName

    text: "Emrah Atalay"
    padding: 12
    hoverEnabled: true
    focusPolicy: Qt.TabFocus
    Accessible.name: qsTr("Open the GitHub profile of %1").arg(text)
    Accessible.role: Accessible.Link
    onClicked: Qt.openUrlExternally(profileUrl)

    HoverHandler { cursorShape: Qt.PointingHandCursor }

    background: Rectangle {
        radius: Theme.radius
        color: root.down ? Theme.accentSoft : Theme.surfaceRaised
        border.width: root.visualFocus ? 2 : 1
        border.color: root.hovered || root.visualFocus ? Theme.accent : Theme.border
    }

    contentItem: RowLayout {
        spacing: 12

        Image {
            Layout.preferredWidth: 48
            Layout.preferredHeight: 48
            source: "../images/author.png"
            smooth: true
            mipmap: true
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2
            Text {
                Layout.fillWidth: true
                text: root.text
                color: Theme.text
                font.pixelSize: 15
                font.weight: Font.DemiBold
                elide: Text.ElideRight
            }
            Text {
                Layout.fillWidth: true
                text: "github.com/" + root.userName
                color: Theme.accent
                font.pixelSize: 13
                elide: Text.ElideRight
            }
        }

        Icon {
            name: "chevronRight"
            color: Theme.textMuted
            size: 18
        }
    }
}
