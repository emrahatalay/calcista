import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Calculator.Application

/// Standart ve bilimsel mod. Bilimsel tuşlar dikey ekranda üstte, yatayda solda durur.
FocusScope {
    id: page

    required property AppContext app
    property bool scientific: false
    property bool second: false

    readonly property CalculatorController calc: app.calculator
    readonly property AppSettings settings: app.settings
    readonly property bool sideBySide: scientific && width > height * 1.15 && width > 640
    readonly property bool shortScreen: height < 420
    readonly property string sep: settings.decimalSeparator

    function focusInput() { display.input.forceActiveFocus() }

    function press(key) {
        if (key.action === "evaluate") calc.evaluate()
        else if (key.action === "clear") calc.clear()
        else if (key.action === "backspace") calc.backspace()
        else if (key.action === "negate") calc.negate()
        else if (key.action === "second") page.second = !page.second
        else {
            const alt = page.second && key.alt ? key.alt : key
            calc.input(alt.token)
            if (key.alt && page.second) page.second = false
        }
    }

    function handleKey(event) {
        const ctrl = event.modifiers & (Qt.ControlModifier | Qt.MetaModifier)
        if (!ctrl && event.text === "=" && calc.canAssign()) {
            calc.input("=")
        } else if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter || (!ctrl && event.text === "=")) {
            calc.evaluate()
        } else if (event.key === Qt.Key_Escape) {
            calc.clear()
        } else if (event.key === Qt.Key_Backspace) {
            const range = display.selectedRange()
            if (range) calc.editor.removeRange(range[0], range[1])
            else calc.backspace()
        } else if (event.key === Qt.Key_Delete) {
            const range = display.selectedRange()
            if (range) calc.editor.removeRange(range[0], range[1])
            else calc.editor.removeRange(calc.editor.cursorPosition, calc.editor.cursorPosition + 1)
        } else if (ctrl && event.key === Qt.Key_C && !display.selectedRange()) {
            calc.copyResult()
        } else if (ctrl && event.key === Qt.Key_V) {
            calc.paste()
        } else if (!ctrl && event.text.length === 1 && event.text >= " ") {
            const map = { "*": "×", "/": "÷", "-": "−", "x": scientific ? "x" : "×" }
            let text = map[event.text] ?? event.text
            if (text === "." || text === ",")
                text = sep === "," ? "," : (text === "." ? "." : ",")
            const range = display.selectedRange()
            if (range) calc.editor.removeRange(range[0], range[1])
            calc.input(text)
        } else {
            return
        }
        event.accepted = true
    }

    readonly property var standardTop: [
        { label: "(", token: "(", kind: "function" },
        { label: ")", token: ")", kind: "function" },
        { label: "x²", token: "^2", kind: "function" },
        { label: "√", token: "√", kind: "function" }
    ]
    readonly property var numberKeys: [
        { label: "AC", action: "clear", kind: "function" },
        { icon: "backspace", action: "backspace", kind: "function" },
        { label: "%", token: "%", kind: "function" },
        { label: "÷", token: "÷", kind: "operator" },
        { label: "7", token: "7" }, { label: "8", token: "8" }, { label: "9", token: "9" },
        { label: "×", token: "×", kind: "operator" },
        { label: "4", token: "4" }, { label: "5", token: "5" }, { label: "6", token: "6" },
        { label: "−", token: "−", kind: "operator" },
        { label: "1", token: "1" }, { label: "2", token: "2" }, { label: "3", token: "3" },
        { label: "+", token: "+", kind: "operator" },
        { label: "±", action: "negate" }, { label: "0", token: "0" }, { label: sep, token: sep },
        { label: "=", action: "evaluate", kind: "equals" }
    ]
    readonly property var scientificKeys: [
        { label: "2nd", action: "second", kind: "toggle" },
        { label: "sin", token: "sin(", alt: { label: "sin⁻¹", token: "asin(" } },
        { label: "cos", token: "cos(", alt: { label: "cos⁻¹", token: "acos(" } },
        { label: "tan", token: "tan(", alt: { label: "tan⁻¹", token: "atan(" } },
        { label: "π", token: "π", alt: { label: "Ans", token: "Ans" } },
        { label: "x²", token: "^2", alt: { label: "x³", token: "^3" } },
        { label: "xʸ", token: "^", alt: { label: "ʸ√x", token: "root(" } },
        { label: "√", token: "√", alt: { label: "∛", token: "cbrt(" } },
        { label: "ln", token: "ln(", alt: { label: "eˣ", token: "e^" } },
        { label: "log", token: "log(", alt: { label: "10ˣ", token: "10^" } },
        { label: "(", token: "(" }, { label: ")", token: ")" },
        { label: settings.argumentSeparator, token: settings.argumentSeparator },
        { label: "n!", token: "!" },
        { label: "1/x", token: "^(−1)" },
        { label: "|x|", token: "abs(", alt: { label: "⌊x⌋", token: "floor(" } },
        { label: "mod", token: " mod " },
        { label: "EE", token: "E" },
        { label: "nCr", token: "nCr(", alt: { label: "nPr", token: "nPr(" } },
        { label: "e", token: "e", alt: { label: "φ", token: "φ" } }
    ]

    component KeyGrid: GridLayout {
        id: grid
        property var keys: []
        rowSpacing: 6
        columnSpacing: 6
        uniformCellWidths: true
        uniformCellHeights: true

        Repeater {
            model: grid.keys
            delegate: CalcButton {
                required property var modelData
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumHeight: 26
                text: page.second && modelData.alt ? modelData.alt.label : (modelData.label ?? "")
                iconName: modelData.icon ?? ""
                kind: modelData.kind ?? (page.scientific && grid.columns === 5 ? "function" : "number")
                active: modelData.action === "second" && page.second
                fontScale: grid.columns === 5 ? 0.82 : 1
                onClicked: page.press(modelData)
                Accessible.name: modelData.label ?? modelData.icon
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 10

        ExpressionDisplay {
            id: display
            Layout.fillWidth: true
            Layout.preferredHeight: page.shortScreen ? 104
                : Math.max(112, page.height * (page.scientific && !page.sideBySide ? 0.22 : 0.28))
            focus: true
            editor: page.calc.editor
            caption: page.calc.lastExpression
            preview: page.calc.preview
            error: page.calc.error
            showingResult: page.calc.showingResult
            onKeyPressed: (event) => page.handleKey(event)
            onCopyRequested: page.calc.copyResult()

            badges: [
                SegmentedControl {
                    visible: page.scientific
                    compact: true
                    model: ["DEG", "RAD", "GRAD"]
                    currentIndex: page.settings.angleUnit
                    onActivated: (index) => page.settings.angleUnit = index
                },
                Item { Layout.fillWidth: true },
                Rectangle {
                    visible: page.calc.hasMemory
                    radius: 8
                    color: Theme.accentSoft
                    implicitHeight: 26
                    implicitWidth: memoryLabel.implicitWidth + 16
                    Text {
                        id: memoryLabel
                        anchors.centerIn: parent
                        text: "M " + page.calc.memory
                        color: Theme.accent
                        font.pixelSize: 12
                        font.weight: Font.DemiBold
                    }
                },
                IconButton {
                    iconName: "copy"
                    implicitWidth: 32
                    implicitHeight: 32
                    hint: qsTr("Copy result")
                    onClicked: page.calc.copyResult()
                }
            ]
        }

        RowLayout {
            visible: !page.shortScreen
            Layout.fillWidth: true
            spacing: 4
            Repeater {
                model: [
                    { label: "MC", run: () => page.calc.memoryClear(), needsMemory: true },
                    { label: "MR", run: () => page.calc.memoryRecall(), needsMemory: true },
                    { label: "M+", run: () => page.calc.memoryAdd() },
                    { label: "M−", run: () => page.calc.memorySubtract() }
                ]
                delegate: AbstractButton {
                    id: memoryButton
                    required property var modelData
                    Layout.fillWidth: true
                    implicitHeight: 32
                    focusPolicy: Qt.NoFocus
                    enabled: !modelData.needsMemory || page.calc.hasMemory
                    onClicked: modelData.run()
                    contentItem: Text {
                        text: memoryButton.modelData.label
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        color: Theme.textMuted
                        opacity: memoryButton.enabled ? 1 : 0.4
                        font.pixelSize: 13
                        font.weight: Font.Medium
                    }
                    background: Rectangle {
                        radius: 8
                        color: memoryButton.down ? Theme.keyPressedOverlay : "transparent"
                    }
                }
            }
        }

        GridLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            columns: page.sideBySide ? 2 : 1
            rowSpacing: 10
            columnSpacing: 10

            KeyGrid {
                visible: page.scientific
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredHeight: page.sideBySide ? -1 : 4
                Layout.preferredWidth: 5
                columns: 5
                keys: page.scientificKeys
            }

            KeyGrid {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredHeight: page.sideBySide ? -1 : (page.scientific ? 5 : 6)
                Layout.preferredWidth: 4
                columns: 4
                keys: page.scientific ? page.numberKeys : page.standardTop.concat(page.numberKeys)
            }
        }
    }
}
