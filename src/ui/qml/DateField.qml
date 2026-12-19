import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

/// Tarih gösteren düğme; tıklanınca ay takvimi açılır.
AbstractButton {
    id: root

    property date date: new Date()
    property string label
    signal picked(date date)

    implicitHeight: 64
    implicitWidth: 200
    focusPolicy: Qt.NoFocus
    onClicked: {
        grid.month = root.date.getMonth()
        grid.year = root.date.getFullYear()
        picker.open()
    }

    background: Rectangle {
        radius: Theme.radiusSmall
        color: root.down ? Theme.keyPressedOverlay : Theme.surfaceRaised
        border.color: picker.visible ? Theme.accent : Theme.border
        border.width: picker.visible ? 2 : 1
    }

    contentItem: RowLayout {
        spacing: 12
        Icon {
            Layout.leftMargin: 12
            name: "date"
            color: Theme.accent
        }
        ColumnLayout {
            spacing: 2
            Layout.fillWidth: true
            Text {
                text: root.label
                color: Theme.textMuted
                font.pixelSize: 12
            }
            Text {
                text: root.date.toLocaleDateString(Qt.locale(Qt.uiLanguage), Locale.LongFormat)
                color: Theme.text
                font.pixelSize: 16
                font.weight: Font.Medium
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
        }
    }

    Popup {
        id: picker
        focus: true
        y: root.height + 6
        width: Math.min(340, Overlay.overlay ? Overlay.overlay.width - 24 : 340)
        padding: 12
        modal: true
        dim: false

        background: Rectangle {
            radius: Theme.radius
            color: Theme.surface
            border.color: Theme.border
        }

        contentItem: ColumnLayout {
            spacing: 8

            RowLayout {
                IconButton {
                    iconName: "chevronLeft"
                    onClicked: {
                        if (grid.month === 0) { grid.month = 11; grid.year -= 1 } else grid.month -= 1
                    }
                }
                Text {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    text: Qt.locale(Qt.uiLanguage).standaloneMonthName(grid.month) + " " + grid.year
                    color: Theme.text
                    font.pixelSize: 15
                    font.weight: Font.DemiBold
                }
                IconButton {
                    iconName: "chevronRight"
                    onClicked: {
                        if (grid.month === 11) { grid.month = 0; grid.year += 1 } else grid.month += 1
                    }
                }
            }

            DayOfWeekRow {
                Layout.fillWidth: true
                locale: grid.locale
                delegate: Text {
                    required property string shortName
                    text: shortName
                    horizontalAlignment: Text.AlignHCenter
                    color: Theme.textMuted
                    font.pixelSize: 12
                }
            }

            MonthGrid {
                id: grid
                Layout.fillWidth: true
                // Hücreler yüksekliğini ızgaradan alır; ızgaranınki açıkça verilmeli.
                Layout.preferredHeight: 6 * 36
                locale: Qt.locale(Qt.uiLanguage)
                onClicked: (date) => {
                    root.picked(date)
                    picker.close()
                }
                delegate: Rectangle {
                    id: cell
                    required property var model
                    readonly property bool selected: model.day === root.date.getDate()
                        && model.month === root.date.getMonth() && model.year === root.date.getFullYear()
                    implicitHeight: 36
                    radius: 18
                    color: selected ? Theme.accent : "transparent"
                    border.width: model.today && !selected ? 1 : 0
                    border.color: Theme.accent
                    Text {
                        anchors.centerIn: parent
                        text: cell.model.day
                        color: cell.selected ? Theme.accentText : Theme.text
                        opacity: cell.model.month === grid.month ? 1 : 0.35
                        font.pixelSize: 14
                    }
                }
            }

            Button {
                id: todayButton
                Layout.alignment: Qt.AlignRight
                flat: true
                text: qsTr("Today")
                onClicked: {
                    root.picked(new Date())
                    picker.close()
                }
                contentItem: Text {
                    text: todayButton.text
                    color: Theme.accent
                    font.pixelSize: 14
                    font.weight: Font.DemiBold
                }
                background: null
            }
        }
    }
}
