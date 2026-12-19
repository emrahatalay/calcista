import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Calculator.Application

Item {
    id: page

    required property AppContext app
    readonly property DateController dates: app.dates
    property int mode: 0

    function focusInput() {}

    component Stat: ColumnLayout {
        property string value
        property string caption
        spacing: 0
        Text {
            text: parent.value
            color: Theme.text
            font.pixelSize: 28
            font.weight: Font.DemiBold
            font.features: { "tnum": 1 }
        }
        Text {
            text: parent.caption
            color: Theme.textMuted
            font.pixelSize: 13
        }
    }

    Flickable {
        anchors.fill: parent
        contentHeight: content.implicitHeight + 24
        clip: true
        boundsBehavior: Flickable.StopAtBounds

        ColumnLayout {
            id: content
            y: 12
            width: Math.min(parent.width - 24, 640)
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 12

            SegmentedControl {
                Layout.fillWidth: true
                model: [qsTr("Difference between dates"), qsTr("Add or subtract")]
                currentIndex: page.mode
                onActivated: (index) => page.mode = index
            }

            ColumnLayout {
                visible: page.mode === 0
                Layout.fillWidth: true
                spacing: 12

                DateField {
                    Layout.fillWidth: true
                    label: qsTr("From")
                    date: page.dates.fromDate
                    onPicked: (date) => page.dates.fromDate = date
                }
                DateField {
                    Layout.fillWidth: true
                    label: qsTr("To")
                    date: page.dates.toDate
                    onPicked: (date) => page.dates.toDate = date
                }

                Card {
                    Layout.fillWidth: true
                    implicitHeight: diff.implicitHeight + 32
                    ColumnLayout {
                        id: diff
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 14

                        Text {
                            Layout.fillWidth: true
                            text: page.dates.totalDays === 0 ? qsTr("Same day")
                                : [qsTr("%n year(s)", "", page.dates.years),
                                   qsTr("%n month(s)", "", page.dates.months),
                                   qsTr("%n day(s)", "", page.dates.days)]
                                  .filter((part, i) => [page.dates.years, page.dates.months, page.dates.days][i] > 0)
                                  .join(", ")
                            color: Theme.accent
                            font.pixelSize: 22
                            font.weight: Font.DemiBold
                            wrapMode: Text.WordWrap
                        }
                        GridLayout {
                            Layout.fillWidth: true
                            columns: 3
                            uniformCellWidths: true
                            Stat { Layout.fillWidth: true; value: page.dates.totalDays.toLocaleString(Qt.locale(Qt.uiLanguage), 'f', 0); caption: qsTr("days") }
                            Stat { Layout.fillWidth: true; value: page.dates.weeks.toLocaleString(Qt.locale(Qt.uiLanguage), 'f', 0); caption: qsTr("weeks") }
                            Stat { Layout.fillWidth: true; value: page.dates.weekdays.toLocaleString(Qt.locale(Qt.uiLanguage), 'f', 0); caption: qsTr("weekdays") }
                        }
                    }
                }
            }

            ColumnLayout {
                visible: page.mode === 1
                Layout.fillWidth: true
                spacing: 12

                DateField {
                    Layout.fillWidth: true
                    label: qsTr("Start date")
                    date: page.dates.baseDate
                    onPicked: (date) => page.dates.baseDate = date
                }
                SegmentedControl {
                    Layout.fillWidth: true
                    model: [qsTr("Add"), qsTr("Subtract")]
                    currentIndex: page.dates.subtract ? 1 : 0
                    onActivated: (index) => page.dates.subtract = index === 1
                }
                GridLayout {
                    Layout.fillWidth: true
                    columns: page.width > 480 ? 3 : 1
                    columnSpacing: 12
                    NumberStepper {
                        Layout.fillWidth: true
                        label: qsTr("Years")
                        value: page.dates.addYears
                        to: 1000
                        onEdited: (value) => page.dates.addYears = value
                    }
                    NumberStepper {
                        Layout.fillWidth: true
                        label: qsTr("Months")
                        value: page.dates.addMonths
                        to: 10000
                        onEdited: (value) => page.dates.addMonths = value
                    }
                    NumberStepper {
                        Layout.fillWidth: true
                        label: qsTr("Days")
                        value: page.dates.addDays
                        to: 100000
                        onEdited: (value) => page.dates.addDays = value
                    }
                }
                Card {
                    Layout.fillWidth: true
                    implicitHeight: 96
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 2
                        Text { text: qsTr("Result"); color: Theme.textMuted; font.pixelSize: 12 }
                        Text {
                            text: page.dates.resultDate.toLocaleDateString(Qt.locale(Qt.uiLanguage), "d MMMM yyyy, dddd")
                            color: Theme.accent
                            font.pixelSize: 22
                            font.weight: Font.DemiBold
                            wrapMode: Text.WordWrap
                            Layout.fillWidth: true
                        }
                    }
                }
            }
        }
    }
}
