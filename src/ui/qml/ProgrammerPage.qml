import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Calculator.Application

FocusScope {
    id: page

    required property AppContext app
    readonly property ProgrammerController prog: app.programmer
    property bool showBits: false
    /// Yatay telefonda ekran solda, tuşlar sağda durur.
    readonly property bool sideBySide: height < 420 && width > 560

    function focusInput() { display.input.forceActiveFocus() }

    function press(key) {
        if (key.action === "evaluate") prog.evaluate()
        else if (key.action === "clear") prog.clear()
        else if (key.action === "backspace") prog.backspace()
        else prog.input(key.token)
    }

    function handleKey(event) {
        const ctrl = event.modifiers & (Qt.ControlModifier | Qt.MetaModifier)
        if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter || event.text === "=") prog.evaluate()
        else if (event.key === Qt.Key_Escape) prog.clear()
        else if (event.key === Qt.Key_Backspace) prog.backspace()
        else if (ctrl && event.key === Qt.Key_C) prog.copy(prog.base)
        else if (!ctrl && event.text.length === 1 && event.text > " ") {
            const map = { "*": "×", "/": "÷", "-": "−", "&": " AND ", "|": " OR ", "^": " XOR ", "~": "NOT ", "%": " MOD " }
            const text = map[event.text] ?? event.text.toUpperCase()
            if (/^[0-9A-F]$/.test(text) && !prog.isDigitEnabled(text)) return
            prog.input(text)
        } else return
        event.accepted = true
    }

    readonly property var keys: [
        { label: "AND", token: " AND " }, { label: "OR", token: " OR " }, { label: "XOR", token: " XOR " },
        { label: "NOT", token: "NOT " }, { label: "NAND", token: " NAND " }, { label: "NOR", token: " NOR " },
        { label: "SHL", token: " SHL " }, { label: "SHR", token: " SHR " }, { label: "ROL", token: " ROL " },
        { label: "ROR", token: " ROR " }, { label: "MOD", token: " MOD " }, { label: "AC", action: "clear" },
        { label: "A", token: "A", digit: true }, { label: "B", token: "B", digit: true },
        { label: "7", token: "7", digit: true }, { label: "8", token: "8", digit: true },
        { label: "9", token: "9", digit: true }, { label: "÷", token: "÷", kind: "operator" },
        { label: "C", token: "C", digit: true }, { label: "D", token: "D", digit: true },
        { label: "4", token: "4", digit: true }, { label: "5", token: "5", digit: true },
        { label: "6", token: "6", digit: true }, { label: "×", token: "×", kind: "operator" },
        { label: "E", token: "E", digit: true }, { label: "F", token: "F", digit: true },
        { label: "1", token: "1", digit: true }, { label: "2", token: "2", digit: true },
        { label: "3", token: "3", digit: true }, { label: "−", token: "−", kind: "operator" },
        { label: "(", token: "(" }, { label: ")", token: ")" },
        { icon: "backspace", action: "backspace" }, { label: "0", token: "0", digit: true },
        { label: "+", token: "+", kind: "operator" }, { label: "=", action: "evaluate", kind: "equals" }
    ]

    GridLayout {
        anchors.fill: parent
        anchors.margins: 12
        columns: page.sideBySide ? 2 : 1
        rowSpacing: 10
        columnSpacing: 10

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: page.sideBySide
            Layout.preferredWidth: 1
            spacing: 10

            ExpressionDisplay {
                id: display
                Layout.fillWidth: true
                Layout.preferredHeight: page.height < 620 ? 104 : 128
                focus: true
                editor: page.prog.editor
                error: page.prog.error
                onKeyPressed: (event) => page.handleKey(event)
                onCopyRequested: page.prog.copy(page.prog.base)
                badges: [
                    SegmentedControl {
                        compact: true
                        model: ["64", "32", "16", "8"]
                        currentIndex: [64, 32, 16, 8].indexOf(page.prog.bits)
                        onActivated: (index) => page.prog.bits = [64, 32, 16, 8][index]
                    },
                    SegmentedControl {
                        compact: true
                        model: [qsTr("Signed"), qsTr("Unsigned")]
                        currentIndex: page.prog.isSigned ? 0 : 1
                        onActivated: (index) => page.prog.isSigned = index === 0
                    }
                ]
            }

            Card {
                // Küçük pencerede bit ızgarasına yer açılır.
                visible: !page.showBits || page.height > 620
                Layout.fillWidth: true
                implicitHeight: bases.implicitHeight + 12
                ColumnLayout {
                    id: bases
                    anchors.fill: parent
                    anchors.margins: 6
                    spacing: 0
                    Repeater {
                        model: [
                            { name: "HEX", base: 16, value: page.prog.hex },
                            { name: "DEC", base: 10, value: page.prog.dec },
                            { name: "OCT", base: 8, value: page.prog.oct },
                            { name: "BIN", base: 2, value: page.prog.bin }
                        ]
                        delegate: AbstractButton {
                            id: baseRow
                            required property var modelData
                            readonly property bool current: page.prog.base === modelData.base
                            Layout.fillWidth: true
                            implicitHeight: Math.max(34, valueText.implicitHeight + 10)
                            focusPolicy: Qt.NoFocus
                            onClicked: page.prog.base = modelData.base
                            onPressAndHold: page.prog.copy(modelData.base)
                            background: Rectangle {
                                radius: 8
                                color: baseRow.current ? Theme.accentSoft : baseRow.down ? Theme.keyPressedOverlay : "transparent"
                            }
                            contentItem: RowLayout {
                                spacing: 12
                                Text {
                                    Layout.leftMargin: 8
                                    Layout.preferredWidth: 36
                                    text: baseRow.modelData.name
                                    color: baseRow.current ? Theme.accent : Theme.textMuted
                                    font.pixelSize: 12
                                    font.weight: Font.Bold
                                }
                                Text {
                                    id: valueText
                                    Layout.fillWidth: true
                                    Layout.rightMargin: 8
                                    horizontalAlignment: Text.AlignRight
                                    text: baseRow.modelData.value
                                    color: Theme.text
                                    font.family: Theme.monoFamily
                                    font.pixelSize: baseRow.modelData.base === 2 ? 13 : 15
                                    wrapMode: Text.WrapAnywhere
                                }
                            }
                        }
                    }
                }
            }

            RowLayout {
                visible: !page.sideBySide
                Layout.fillWidth: true
                Text {
                    text: qsTr("Bits")
                    color: Theme.textMuted
                    font.pixelSize: 13
                }
                Item { Layout.fillWidth: true }
                AppSwitch {
                    id: bitsSwitch
                    checked: page.showBits
                    onToggled: page.showBits = checked
                    focusPolicy: Qt.NoFocus
                }
            }

            GridLayout {
                id: bitGrid
                visible: page.showBits && !page.sideBySide
                Layout.fillWidth: true
                columns: 16
                rowSpacing: 2
                columnSpacing: 2
                Repeater {
                    model: page.prog.bits
                    delegate: AbstractButton {
                        id: bitButton
                        required property int index
                        readonly property int bitIndex: page.prog.bits - 1 - index
                        readonly property bool on: { void page.prog.hex; return page.prog.bit(bitIndex) }
                        Layout.fillWidth: true
                        implicitHeight: 26
                        focusPolicy: Qt.NoFocus
                        onClicked: page.prog.toggleBit(bitIndex)
                        Accessible.name: qsTr("Bit %1").arg(bitIndex)
                        hoverEnabled: true
                        background: Rectangle {
                            radius: 4
                            color: bitButton.on ? Theme.accent : Theme.keyFunction
                        }
                        contentItem: Text {
                            text: bitButton.on ? "1" : "0"
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            color: bitButton.on ? Theme.accentText : Theme.textMuted
                            font.family: Theme.monoFamily
                            font.pixelSize: 11
                        }
                    }
                }
            }
        }

        GridLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            Layout.fillHeight: true
            columns: 6
            rowSpacing: 6
            columnSpacing: 6
            uniformCellWidths: true
            uniformCellHeights: true
            Repeater {
                model: page.keys
                delegate: CalcButton {
                    required property var modelData
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: 24
                    text: modelData.label ?? ""
                    iconName: modelData.icon ?? ""
                    kind: modelData.kind ?? (modelData.digit ? "number" : "function")
                    enabled: { void page.prog.base; return !modelData.digit || page.prog.isDigitEnabled(modelData.token) }
                    fontScale: 0.85
                    onClicked: page.press(modelData)
                }
            }
        }
    }
}
