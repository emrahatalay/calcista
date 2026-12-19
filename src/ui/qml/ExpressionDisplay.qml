import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Calculator.Application

/// İfade ekranı. Metin her zaman ExpressionEditor'dan gelir; klavye olayları
/// keyPressed sinyaliyle sayfaya iletilir, böylece tuşlar ve klavye aynı yoldan geçer.
Card {
    id: root

    required property ExpressionEditor editor
    property string caption
    property string preview
    property string error
    property bool showingResult: false
    property alias badges: badgeRow.data
    readonly property alias input: textInput

    signal keyPressed(var event)
    signal copyRequested()

    function selectedRange() {
        return textInput.selectionStart !== textInput.selectionEnd ? [textInput.selectionStart, textInput.selectionEnd] : null
    }

    /// Kısa ekranda üst satır (önceki ifade) gizlenir, ölçüler küçülür.
    readonly property bool compact: height < 158
    readonly property int maxFontSize: compact ? 34 : 52

    implicitHeight: 160

    TapHandler {
        onTapped: textInput.forceActiveFocus()
        onLongPressed: root.copyRequested()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.leftMargin: 16
        anchors.rightMargin: 16
        anchors.topMargin: root.compact ? 6 : 16
        anchors.bottomMargin: root.compact ? 6 : 12
        spacing: root.compact ? 0 : 4

        RowLayout {
            id: badgeRow
            Layout.fillWidth: true
            spacing: 6
        }

        Item { Layout.fillHeight: true }

        Text {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignRight
            text: root.caption
            color: Theme.textMuted
            font.pixelSize: 16
            elide: Text.ElideLeft
            // Önizleme ya da hata varken alçak kartta üçüncü satıra yer yoktur.
            visible: text !== "" && !root.compact && (root.height >= 190 || (root.preview === "" && root.error === ""))
        }

        TextMetrics {
            id: metrics
            font.pixelSize: root.maxFontSize
            font.weight: Font.Light
            text: textInput.text
        }

        TextInput {
            id: textInput
            Layout.fillWidth: true
            Layout.preferredHeight: root.compact ? 42 : 64
            horizontalAlignment: TextInput.AlignRight
            verticalAlignment: TextInput.AlignVCenter
            clip: true
            readOnly: true
            cursorVisible: activeFocus
            selectByMouse: true
            persistentSelection: false
            color: root.showingResult ? Theme.accent : Theme.text
            selectionColor: Theme.accent
            selectedTextColor: Theme.accentText
            font.weight: Font.Light
            font.features: { "tnum": 1 }
            font.pixelSize: Math.max(24, Math.min(root.maxFontSize, root.maxFontSize * width / Math.max(1, metrics.advanceWidth + 12)))
            text: root.editor.text
            Accessible.name: qsTr("Expression")

            Behavior on font.pixelSize { NumberAnimation { duration: 90 } }
            Behavior on color { ColorAnimation { duration: Theme.animationDuration } }

            cursorDelegate: Rectangle {
                width: 2
                color: Theme.accent
                visible: textInput.activeFocus
                SequentialAnimation on opacity {
                    loops: Animation.Infinite
                    running: textInput.activeFocus
                    NumberAnimation { to: 0; duration: 500; easing.type: Easing.InOutQuad }
                    NumberAnimation { to: 1; duration: 500; easing.type: Easing.InOutQuad }
                }
            }

            onCursorPositionChanged: if (root.editor.cursorPosition !== cursorPosition) root.editor.cursorPosition = cursorPosition
            Connections {
                target: root.editor
                function onCursorPositionChanged() {
                    if (textInput.cursorPosition !== root.editor.cursorPosition)
                        textInput.cursorPosition = root.editor.cursorPosition
                }
                function onTextChanged() { textInput.cursorPosition = root.editor.cursorPosition }
            }

            Keys.onPressed: (event) => root.keyPressed(event)
        }

        Text {
            Layout.fillWidth: true
            Layout.preferredHeight: root.compact ? 20 : 26
            horizontalAlignment: Text.AlignRight
            text: root.error !== "" ? root.error : (root.preview !== "" ? "= " + root.preview : "")
            color: root.error !== "" ? Theme.danger : Theme.textMuted
            font.pixelSize: root.compact ? 15 : 20
            font.features: { "tnum": 1 }
            elide: Text.ElideLeft
            opacity: text !== "" ? 1 : 0
            Behavior on opacity { NumberAnimation { duration: Theme.animationDuration } }
        }
    }
}
