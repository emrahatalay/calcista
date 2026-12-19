import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Calculator.Application

Item {
    id: page

    required property AppContext app
    readonly property ConverterController conv: app.converter

    // Telefonda ekran klavyesi kendiliğinden açılmasın; kullanıcı alana dokununca açılır.
    function focusInput() { if (!app.isMobile) inputField.forceActiveFocus() }

    Flickable {
        anchors.fill: parent
        contentHeight: content.implicitHeight + 24
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        ColumnLayout {
            id: content
            x: 12
            y: 12
            width: Math.min(parent.width - 24, 640)
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 12

            Flow {
                Layout.fillWidth: true
                spacing: 6
                Repeater {
                    model: page.conv.categories
                    delegate: AbstractButton {
                        id: chip
                        required property int index
                        required property string modelData
                        readonly property bool current: index === page.conv.category
                        implicitHeight: 34
                        implicitWidth: chipText.implicitWidth + 24
                        focusPolicy: Qt.NoFocus
                        onClicked: page.conv.category = index
                        background: Rectangle {
                            radius: height / 2
                            color: chip.current ? Theme.accent : Theme.keyFunction
                        }
                        contentItem: Text {
                            id: chipText
                            text: chip.modelData
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            color: chip.current ? Theme.accentText : Theme.text
                            font.pixelSize: 13
                            font.weight: chip.current ? Font.DemiBold : Font.Normal
                        }
                    }
                }
            }

            Card {
                Layout.fillWidth: true
                implicitHeight: fromColumn.implicitHeight + 32
                ColumnLayout {
                    id: fromColumn
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 10
                    Text { text: qsTr("From"); color: Theme.textMuted; font.pixelSize: 12 }
                    AppComboBox {
                        Layout.fillWidth: true
                        model: page.conv.units
                        currentIndex: page.conv.fromUnit
                        onActivated: (index) => page.conv.fromUnit = index
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        AppTextField {
                            id: inputField
                            Layout.fillWidth: true
                            implicitHeight: 56
                            font.pixelSize: 26
                            text: page.conv.input
                            inputMethodHints: Qt.ImhFormattedNumbersOnly
                            onTextEdited: page.conv.input = text
                            Accessible.name: qsTr("Value to convert")
                        }
                        Text {
                            text: page.conv.fromSymbol
                            color: Theme.textMuted
                            font.pixelSize: 18
                        }
                    }
                }
            }

            IconButton {
                Layout.alignment: Qt.AlignHCenter
                iconName: "swap"
                hint: qsTr("Swap units")
                onClicked: page.conv.swap()
                background: Rectangle {
                    radius: 20
                    color: Theme.accentSoft
                }
                iconColor: Theme.accent
            }

            Card {
                Layout.fillWidth: true
                implicitHeight: toColumn.implicitHeight + 32
                ColumnLayout {
                    id: toColumn
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 10
                    Text { text: qsTr("To"); color: Theme.textMuted; font.pixelSize: 12 }
                    AppComboBox {
                        Layout.fillWidth: true
                        model: page.conv.units
                        currentIndex: page.conv.toUnit
                        onActivated: (index) => page.conv.toUnit = index
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        TextEdit {
                            Layout.fillWidth: true
                            readOnly: true
                            selectByMouse: true
                            text: page.conv.output || "—"
                            color: Theme.accent
                            selectionColor: Theme.accent
                            selectedTextColor: Theme.accentText
                            font.pixelSize: 30
                            font.weight: Font.Medium
                            font.features: { "tnum": 1 }
                            wrapMode: TextEdit.WrapAnywhere
                        }
                        Text {
                            text: page.conv.toSymbol
                            color: Theme.textMuted
                            font.pixelSize: 18
                        }
                    }
                }
            }

            Text {
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
                text: page.conv.formula
                color: Theme.textMuted
                font.pixelSize: 13
                wrapMode: Text.WrapAnywhere
            }
        }
    }
}
