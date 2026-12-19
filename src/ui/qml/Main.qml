import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import Calculator.Application

ApplicationWindow {
    id: window

    required property AppContext app

    width: 440
    height: 780
    minimumWidth: 340
    minimumHeight: 600
    visible: true
    // Mobilde durum çubuğunun arkası da boyanır; içerik güvenli alanda kalır.
    flags: app.isMobile ? Qt.Window | Qt.ExpandedClientAreaHint | Qt.NoTitleBarBackgroundHint : Qt.Window
    title: qsTr("Calculator")
    color: Theme.background

    readonly property bool wide: width >= 820
    onWideChanged: if (wide) historyDrawer.close()
    readonly property bool railVisible: width >= 1080
    readonly property int page: Math.max(0, Math.min(app.settings.page, pages.length - 1))
    readonly property bool historyAvailable: page <= 1

    readonly property var pages: [
        { title: qsTr("Standard"), icon: "standard" },
        { title: qsTr("Scientific"), icon: "scientific" },
        { title: qsTr("Programmer"), icon: "programmer" },
        { title: qsTr("Graphing"), icon: "graph" },
        { title: qsTr("Converter"), icon: "converter" },
        { title: qsTr("Date"), icon: "date" }
    ]

    function selectPage(index) {
        app.settings.page = index
        navDrawer.close()
        Qt.callLater(() => stack.children[index]?.focusInput?.())
    }

    Binding { target: Theme; property: "mode"; value: window.app.settings.theme }
    Binding { target: Theme; property: "accentIndex"; value: window.app.settings.accent }

    palette {
        window: Theme.surface
        windowText: Theme.text
        base: Theme.surfaceRaised
        text: Theme.text
        button: Theme.keyFunction
        buttonText: Theme.text
        highlight: Theme.accent
        highlightedText: Theme.accentText
        mid: Theme.border
        light: Theme.surface
        dark: Theme.textMuted
        toolTipBase: Theme.surfaceRaised
        toolTipText: Theme.text
        placeholderText: Theme.textMuted
    }

    Repeater {
        model: window.pages.length
        delegate: Item {
            required property int index
            Shortcut {
                sequence: "Ctrl+" + (index + 1)
                onActivated: window.selectPage(index)
            }
        }
    }
    Shortcut {
        sequence: "Ctrl+H"
        enabled: window.historyAvailable
        onActivated: window.wide ? (sidePanel.collapsed = !sidePanel.collapsed) : historyDrawer.open()
    }
    Shortcut {
        sequences: [StandardKey.Preferences]
        onActivated: settingsDialog.open()
    }

    header: Rectangle {
        implicitHeight: (window.height < 440 ? 44 : 56) + window.SafeArea.margins.top
        color: Theme.background

        RowLayout {
            anchors.fill: parent
            anchors.topMargin: window.SafeArea.margins.top
            anchors.leftMargin: 8 + window.SafeArea.margins.left
            anchors.rightMargin: 8 + window.SafeArea.margins.right
            spacing: 4

            IconButton {
                visible: !window.railVisible
                iconName: "menu"
                hint: qsTr("Modes")
                onClicked: navDrawer.open()
            }
            Text {
                Layout.fillWidth: true
                Layout.leftMargin: window.railVisible ? 12 : 4
                text: window.pages[window.page].title
                color: Theme.text
                font.pixelSize: 20
                font.weight: Font.DemiBold
                elide: Text.ElideRight
            }
            IconButton {
                visible: window.historyAvailable
                iconName: "history"
                selected: window.wide && !sidePanel.collapsed
                hint: qsTr("History")
                onClicked: window.wide ? (sidePanel.collapsed = !sidePanel.collapsed) : historyDrawer.open()
            }
            IconButton {
                visible: !window.railVisible
                iconName: "settings"
                hint: qsTr("Settings")
                onClicked: settingsDialog.open()
            }
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        NavList {
            visible: window.railVisible
            Layout.fillWidth: false
            Layout.preferredWidth: 220
            Layout.maximumWidth: 220
            Layout.fillHeight: true
            Layout.margins: 8
            pages: window.pages
            currentIndex: window.page
            onSelected: (index) => window.selectPage(index)
            onSettingsRequested: settingsDialog.open()
        }

        StackLayout {
            id: stack
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: window.page

            CalculatorPage { app: window.app; scientific: false }
            CalculatorPage { app: window.app; scientific: true }
            ProgrammerPage { app: window.app }
            GraphPage { app: window.app }
            ConverterPage { app: window.app }
            DatePage { app: window.app }
        }

        Rectangle {
            id: sidePanel
            property bool collapsed: false
            visible: window.wide && window.historyAvailable && !collapsed
            Layout.preferredWidth: 340
            Layout.fillHeight: true
            color: Theme.surface
            border.color: Theme.border

            HistoryPanel {
                anchors.fill: parent
                app: window.app
                onUsed: window.selectPage(window.page)
            }
        }
    }

    Drawer {
        id: navDrawer
        focus: true
        width: Math.min(300, window.width * 0.8) + window.SafeArea.margins.left
        height: window.height
        edge: Qt.LeftEdge
        background: Rectangle { color: Theme.surface }

        NavList {
            anchors.fill: parent
            anchors.margins: 8
            anchors.topMargin: 16
            pages: window.pages
            currentIndex: window.page
            onSelected: (index) => window.selectPage(index)
            onSettingsRequested: {
                navDrawer.close()
                settingsDialog.open()
            }
        }
    }

    Drawer {
        id: historyDrawer
        focus: true
        width: window.width
        height: window.height * 0.72
        edge: Qt.BottomEdge
        interactive: !window.wide && window.historyAvailable
        background: Rectangle {
            color: Theme.surface
            radius: 20
            Rectangle {
                anchors.horizontalCenter: parent.horizontalCenter
                y: 8
                width: 40
                height: 4
                radius: 2
                color: Theme.border
            }
            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: 20
                color: Theme.surface
            }
        }

        HistoryPanel {
            anchors.fill: parent
            anchors.topMargin: 12
            app: window.app
            onUsed: {
                historyDrawer.close()
                window.selectPage(window.page)
            }
        }
    }

    SettingsDialog {
        id: settingsDialog
        safeTop: window.SafeArea.margins.top
        safeBottom: window.SafeArea.margins.bottom
        app: window.app
    }

    Component.onCompleted: Qt.callLater(() => stack.children[window.page]?.focusInput?.())
}
