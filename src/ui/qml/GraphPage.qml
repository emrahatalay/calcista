import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Calculator.Application
import Calculator.Ui

Item {
    id: page

    required property AppContext app
    readonly property GraphController graph: app.graph
    readonly property bool sideBySide: width > 760

    function focusInput() {}

    GridLayout {
        anchors.fill: parent
        anchors.margins: 12
        columns: page.sideBySide ? 2 : 1
        rowSpacing: 10
        columnSpacing: 10

        Card {
            Layout.fillWidth: !page.sideBySide
            Layout.preferredWidth: page.sideBySide ? 320 : -1
            Layout.fillHeight: page.sideBySide
            Layout.preferredHeight: page.sideBySide ? -1 : functions.implicitHeight + 24

            ColumnLayout {
                id: functions
                anchors.fill: parent
                anchors.margins: 12
                spacing: 8

                Repeater {
                    model: page.graph.count
                    delegate: ColumnLayout {
                        id: row
                        required property int index
                        Layout.fillWidth: true
                        spacing: 2

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 8
                            Rectangle {
                                implicitWidth: 12
                                implicitHeight: 12
                                radius: 6
                                color: Theme.curveColors[row.index % Theme.curveColors.length]
                            }
                            Text {
                                text: "y" + (row.index + 1) + " ="
                                color: Theme.textMuted
                                font.pixelSize: 14
                            }
                            AppTextField {
                                Layout.fillWidth: true
                                implicitHeight: 40
                                placeholderText: qsTr("e.g. sin(x)")
                                text: page.graph.expressions[row.index] ?? ""
                                inputMethodHints: Qt.ImhNoAutoUppercase | Qt.ImhNoPredictiveText
                                onTextEdited: page.graph.setExpression(row.index, text)
                            }
                            IconButton {
                                iconName: "close"
                                iconColor: Theme.textMuted
                                implicitWidth: 32
                                implicitHeight: 32
                                onClicked: page.graph.remove(row.index)
                            }
                        }
                        Text {
                            Layout.leftMargin: 20
                            visible: text !== ""
                            text: page.graph.errors[row.index] ?? ""
                            color: Theme.danger
                            font.pixelSize: 12
                        }
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    Button {
                        visible: page.graph.count < page.graph.maxCount
                        flat: true
                        focusPolicy: Qt.NoFocus
                        onClicked: page.graph.add()
                        contentItem: RowLayout {
                            spacing: 6
                            Icon { name: "plus"; color: Theme.accent; size: 18 }
                            Text {
                                text: qsTr("Add function")
                                color: Theme.accent
                                font.pixelSize: 14
                                font.weight: Font.DemiBold
                            }
                        }
                        background: null
                    }
                    Item { Layout.fillWidth: true }
                    SegmentedControl {
                        compact: true
                        model: ["RAD", "DEG"]
                        currentIndex: page.graph.radians ? 0 : 1
                        onActivated: (index) => page.graph.radians = index === 0
                    }
                }

                Item { Layout.fillHeight: true; visible: page.sideBySide }
            }
        }

        Card {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            GraphView {
                id: view
                anchors.fill: parent
                anchors.margins: 1
                controller: page.graph
                curveColors: Theme.curveColors
                axisColor: Theme.textMuted
                gridColor: Theme.dark ? "#3D3D3D" : "#E6E9EF"
                labelColor: Theme.textMuted
                backgroundColor: Theme.surface
                decimalSeparator: page.app.settings.decimalSeparator

                DragHandler {
                    id: drag
                    target: null
                    property point last
                    onActiveChanged: last = centroid.position
                    onCentroidChanged: {
                        if (!active) return
                        view.pan(centroid.position.x - last.x, centroid.position.y - last.y)
                        last = centroid.position
                    }
                }
                PinchHandler {
                    target: null
                    property real lastScale: 1
                    onActiveChanged: lastScale = 1
                    onActiveScaleChanged: {
                        view.zoom(activeScale / lastScale, centroid.position.x, centroid.position.y)
                        lastScale = activeScale
                    }
                }
                WheelHandler {
                    target: null
                    onWheel: (event) => view.zoom(Math.pow(1.0015, event.angleDelta.y), point.position.x, point.position.y)
                }
                HoverHandler {
                    id: hover
                    onPointChanged: view.traceX = hovered ? point.position.x : -1
                    onHoveredChanged: if (!hovered) view.traceX = -1
                }
                TapHandler {
                    onTapped: (eventPoint) => view.traceX = view.traceX >= 0 && !hover.hovered ? -1 : eventPoint.position.x
                }
            }

            Column {
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.margins: 10
                spacing: 6
                Repeater {
                    model: [
                        { icon: "zoomIn", run: () => view.zoom(1.5, view.width / 2, view.height / 2) },
                        { icon: "zoomOut", run: () => view.zoom(1 / 1.5, view.width / 2, view.height / 2) },
                        { icon: "target", run: () => view.reset() }
                    ]
                    delegate: IconButton {
                        required property var modelData
                        iconName: modelData.icon
                        onClicked: modelData.run()
                        background: Rectangle {
                            radius: Theme.radiusSmall
                            color: Theme.surfaceRaised
                            border.color: Theme.border
                        }
                    }
                }
            }
        }
    }
}
