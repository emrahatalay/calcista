import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Calculator.Application

/// Geçmiş ve değişkenler. Geniş ekranda yan panel, dar ekranda alttan açılan çekmece.
Item {
    id: root

    required property AppContext app
    signal used()

    property int tab: 0

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            SegmentedControl {
                Layout.fillWidth: true
                model: [qsTr("History"), qsTr("Variables")]
                currentIndex: root.tab
                onActivated: (index) => root.tab = index
            }
            IconButton {
                visible: root.tab === 0 && !root.app.history.isEmpty
                iconName: "trash"
                hint: qsTr("Clear history")
                onClicked: confirmClear.open()
            }
        }

        AppTextField {
            Layout.fillWidth: true
            visible: root.tab === 0 && !root.app.history.isEmpty
            placeholderText: qsTr("Search history")
            text: root.app.history.filter
            onTextEdited: root.app.history.filter = text
            leftPadding: 38
            Icon {
                x: 10
                anchors.verticalCenter: parent.verticalCenter
                name: "search"
                size: 18
                color: Theme.textMuted
            }
        }

        ListView {
            id: historyList
            visible: root.tab === 0
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 2
            model: root.app.history
            section.property: "section"
            section.delegate: Text {
                required property string section
                width: ListView.view.width
                topPadding: 10
                bottomPadding: 4
                leftPadding: 4
                text: section
                color: Theme.textMuted
                font.pixelSize: 12
                font.weight: Font.DemiBold
            }
            ScrollIndicator.vertical: ScrollIndicator {}

            delegate: ItemDelegate {
                id: entry
                required property int index
                required property string expression
                required property string result
                required property string time
                width: ListView.view.width
                padding: 10
                hoverEnabled: true
                onClicked: {
                    root.app.calculator.recallExpression(index)
                    root.used()
                }
                onPressAndHold: entryMenu.popup()
                TapHandler {
                    acceptedButtons: Qt.RightButton
                    onTapped: entryMenu.popup()
                }

                background: Rectangle {
                    radius: Theme.radiusSmall
                    color: entry.down ? Theme.keyPressedOverlay : entry.hovered ? Qt.alpha(Theme.text, 0.04) : "transparent"
                }
                contentItem: ColumnLayout {
                    spacing: 2
                    Text {
                        Layout.fillWidth: true
                        horizontalAlignment: Text.AlignRight
                        text: entry.expression + " ="
                        color: Theme.textMuted
                        font.pixelSize: 14
                        wrapMode: Text.WrapAnywhere
                    }
                    Text {
                        Layout.fillWidth: true
                        horizontalAlignment: Text.AlignRight
                        text: entry.result
                        color: Theme.text
                        font.pixelSize: 20
                        font.weight: Font.Medium
                        font.features: { "tnum": 1 }
                        wrapMode: Text.WrapAnywhere
                    }
                }

                Menu {
                    id: entryMenu
                    MenuItem {
                        text: qsTr("Use expression")
                        onTriggered: { root.app.calculator.recallExpression(entry.index); root.used() }
                    }
                    MenuItem {
                        text: qsTr("Insert result")
                        onTriggered: { root.app.calculator.recallResult(entry.index); root.used() }
                    }
                    MenuItem {
                        text: qsTr("Delete")
                        onTriggered: root.app.history.remove(entry.index)
                    }
                }
            }

            Text {
                anchors.centerIn: parent
                width: parent.width - 32
                visible: historyList.count === 0
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: root.app.history.isEmpty ? qsTr("Your calculations will appear here.") : qsTr("No matches.")
                color: Theme.textMuted
                font.pixelSize: 14
            }
        }

        RowLayout {
            visible: root.tab === 1
            Layout.fillWidth: true
            AppTextField {
                id: variableName
                Layout.fillWidth: true
                placeholderText: qsTr("Save current value as…")
                inputMethodHints: Qt.ImhNoPredictiveText | Qt.ImhNoAutoUppercase
                maximumLength: 24
                onAccepted: saveVariable.clicked()
            }
            IconButton {
                id: saveVariable
                iconName: "check"
                iconColor: Theme.accent
                enabled: variableName.text.trim() !== ""
                Accessible.name: qsTr("Save variable")
                onClicked: if (root.app.calculator.storeVariable(variableName.text)) variableName.clear()
            }
        }

        ListView {
            id: variableList
            visible: root.tab === 1
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 2
            model: root.app.variables

            delegate: ItemDelegate {
                id: variable
                required property int index
                required property string name
                required property string value
                width: ListView.view.width
                padding: 10
                onClicked: {
                    root.app.calculator.insertVariable(name)
                    root.used()
                }
                background: Rectangle {
                    radius: Theme.radiusSmall
                    color: variable.down ? Theme.keyPressedOverlay : "transparent"
                }
                contentItem: RowLayout {
                    Text {
                        text: variable.name
                        color: Theme.accent
                        font.pixelSize: 17
                        font.weight: Font.DemiBold
                    }
                    Text {
                        Layout.fillWidth: true
                        horizontalAlignment: Text.AlignRight
                        text: variable.value
                        color: Theme.text
                        font.pixelSize: 17
                        elide: Text.ElideLeft
                    }
                    IconButton {
                        iconName: "close"
                        implicitWidth: 32
                        implicitHeight: 32
                        iconColor: Theme.textMuted
                        onClicked: root.app.variables.remove(variable.index)
                    }
                }
            }

            Text {
                anchors.centerIn: parent
                width: parent.width - 32
                visible: variableList.count === 0
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: qsTr("Assign a variable in any calculation, for example: r = 5\nThen use it: π×r^2")
                color: Theme.textMuted
                font.pixelSize: 14
                lineHeight: 1.3
            }
        }
    }

    Dialog {
        id: confirmClear
        width: Math.min(340, (Overlay.overlay?.width ?? 340) - 32)
        focus: true
        anchors.centerIn: Overlay.overlay
        modal: true
        title: qsTr("Clear history?")
        standardButtons: Dialog.Cancel | Dialog.Ok
        onAccepted: root.app.history.clear()
        contentItem: Text {
            padding: 12
            wrapMode: Text.WordWrap
            font.pixelSize: 14
            text: qsTr("All saved calculations will be deleted.")
            color: Theme.text
        }
        background: Rectangle {
            radius: Theme.radius
            color: Theme.surface
            border.color: Theme.border
        }
    }
}
