import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Calculator.Application

Popup {
    id: root
    focus: true

    required property AppContext app
    readonly property AppSettings settings: app.settings
    /// Telefonda tüm ekranı kaplar; bu boşluklar çentik ve gezinme çubuğu içindir.
    property real safeTop: 0
    property real safeBottom: 0
    readonly property bool fullScreen: app.isMobile && (Overlay.overlay?.width ?? 0) < 600

    modal: true
    padding: 0
    topPadding: fullScreen ? safeTop : 0
    bottomPadding: fullScreen ? safeBottom : 0
    anchors.centerIn: Overlay.overlay
    width: fullScreen ? Overlay.overlay.width : Math.min(560, (Overlay.overlay?.width ?? 560) - 32)
    height: fullScreen ? Overlay.overlay.height : Math.min(720, (Overlay.overlay?.height ?? 720) - 32)

    Overlay.modal: Rectangle { color: Qt.rgba(0, 0, 0, 0.45) }
    background: Rectangle {
        radius: root.fullScreen ? 0 : Theme.radius
        color: Theme.surface
        border.width: root.fullScreen ? 0 : 1
        border.color: Theme.border
    }

    component Section: Text {
        Layout.topMargin: 16
        color: Theme.accent
        font.pixelSize: 12
        font.weight: Font.Bold
        font.capitalization: Font.AllUppercase
    }

    component SettingRow: RowLayout {
        property string label
        property string hint
        default property alias control: holder.data
        Layout.fillWidth: true
        spacing: 12
        ColumnLayout {
            Layout.fillWidth: true
            spacing: 2
            Text {
                Layout.fillWidth: true
                text: parent.parent.label
                color: Theme.text
                font.pixelSize: 15
                wrapMode: Text.WordWrap
            }
            Text {
                Layout.fillWidth: true
                visible: text !== ""
                text: parent.parent.hint
                color: Theme.textMuted
                font.pixelSize: 12
                wrapMode: Text.WordWrap
            }
        }
        Item {
            id: holder
            implicitWidth: childrenRect.width
            implicitHeight: childrenRect.height
        }
    }

    contentItem: ColumnLayout {
        spacing: 0

        RowLayout {
            Layout.fillWidth: true
            Layout.margins: 16
            Text {
                Layout.fillWidth: true
                text: qsTr("Settings")
                color: Theme.text
                font.pixelSize: 20
                font.weight: Font.Bold
            }
            IconButton {
                iconName: "close"
                onClicked: root.close()
            }
        }

        Flickable {
            Layout.fillWidth: true
            Layout.fillHeight: true
            contentHeight: body.implicitHeight + 24
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            ScrollIndicator.vertical: ScrollIndicator {}

            ColumnLayout {
                id: body
                x: 16
                width: parent.width - 32
                spacing: 12

                Section { text: qsTr("Appearance") }
                SettingRow {
                    label: qsTr("Theme")
                    SegmentedControl {
                        model: [qsTr("System"), qsTr("Light"), qsTr("Dark")]
                        currentIndex: root.settings.theme
                        onActivated: (index) => root.settings.theme = index
                    }
                }
                SettingRow {
                    label: qsTr("Accent color")
                    Row {
                        spacing: 8
                        Repeater {
                            model: Theme.accents
                            delegate: AbstractButton {
                                id: swatch
                                required property int index
                                required property var modelData
                                width: 30
                                height: 30
                                focusPolicy: Qt.NoFocus
                                onClicked: root.settings.accent = index
                                Accessible.name: modelData.name
                                background: Rectangle {
                                    radius: 15
                                    color: swatch.modelData[Theme.dark ? "dark" : "light"]
                                    border.width: swatch.index === root.settings.accent ? 3 : 0
                                    border.color: Theme.text
                                }
                            }
                        }
                    }
                }
                SettingRow {
                    label: qsTr("Language")
                    AppComboBox {
                        implicitWidth: 180
                        model: [qsTr("System"), "Türkçe", "English"]
                        currentIndex: ["", "tr", "en"].indexOf(root.settings.language)
                        onActivated: (index) => root.settings.language = ["", "tr", "en"][index]
                    }
                }

                Section { text: qsTr("Numbers") }
                SettingRow {
                    label: qsTr("Decimal separator")
                    hint: qsTr("With a decimal comma, function arguments are separated by ;")
                    SegmentedControl {
                        model: [qsTr("Auto"), "1.5", "1,5"]
                        currentIndex: root.settings.decimalMode
                        onActivated: (index) => root.settings.decimalMode = index
                    }
                }
                SettingRow {
                    label: qsTr("Number format")
                    AppComboBox {
                        implicitWidth: 180
                        model: [qsTr("Automatic"), qsTr("Fixed"), qsTr("Scientific"), qsTr("Engineering")]
                        currentIndex: root.settings.notation
                        onActivated: (index) => root.settings.notation = index
                    }
                }
                SettingRow {
                    label: root.settings.notation === 0 ? qsTr("Significant digits") : qsTr("Decimal places")
                    NumberStepper {
                        width: 160
                        readonly property bool significant: root.settings.notation === 0
                        value: significant ? root.settings.precision : root.settings.decimals
                        from: significant ? 4 : 0
                        to: 32
                        onEdited: (value) => {
                            if (significant) root.settings.precision = value
                            else root.settings.decimals = value
                        }
                    }
                }
                SettingRow {
                    label: qsTr("Digit grouping")
                    hint: qsTr("Show thousands separators in results")
                    AppSwitch {
                        checked: root.settings.grouping
                        onToggled: root.settings.grouping = checked
                    }
                }
                SettingRow {
                    label: qsTr("Angle unit")
                    SegmentedControl {
                        model: ["DEG", "RAD", "GRAD"]
                        currentIndex: root.settings.angleUnit
                        onActivated: (index) => root.settings.angleUnit = index
                    }
                }

                Section { text: qsTr("History") }
                SettingRow {
                    label: qsTr("Save history")
                    hint: qsTr("Keep calculations after the app is closed")
                    AppSwitch {
                        checked: root.settings.keepHistory
                        onToggled: root.settings.keepHistory = checked
                    }
                }

                Section { visible: !root.app.isMobile; text: qsTr("Keyboard") }
                Text {
                    visible: !root.app.isMobile
                    Layout.fillWidth: true
                    text: qsTr("Enter: calculate · Esc: clear · %1C: copy result · %1V: paste · %1 1…6: switch mode · %1H: history").arg(Qt.platform.os === "osx" ? "⌘" : "Ctrl+")
                    color: Theme.textMuted
                    font.pixelSize: 13
                    wrapMode: Text.WordWrap
                    lineHeight: 1.3
                }

                Section { text: qsTr("About") }
                Text {
                    Layout.fillWidth: true
                    text: qsTr("Calculator %1").arg(root.app.version)
                    color: Theme.textMuted
                    font.pixelSize: 13
                }
                AuthorLink { Layout.fillWidth: true }
            }
        }
    }
}
