pragma Singleton
import QtQuick

/// Renkler, ölçüler ve yazı tipleri. Açık/koyu mod ve vurgu rengi ayarlardan bağlanır.
QtObject {
    id: theme

    /// 0: sistem, 1: açık, 2: koyu
    property int mode: 0
    property int accentIndex: 0

    readonly property bool dark: mode === 2 || (mode === 0 && Qt.styleHints.colorScheme === Qt.ColorScheme.Dark)

    readonly property var accents: [
        { name: "Indigo", light: "#4F5BEA", dark: "#7C88FF" },
        { name: "Teal", light: "#0E9384", dark: "#2ED3B7" },
        { name: "Amber", light: "#D9730D", dark: "#FDA44B" },
        { name: "Rose", light: "#E0315B", dark: "#FB6F8C" },
        { name: "Violet", light: "#7A47E0", dark: "#A98BFA" },
        { name: "Green", light: "#16A34A", dark: "#4ADE80" }
    ]
    readonly property color accent: accents[Math.max(0, Math.min(accentIndex, accents.length - 1))][dark ? "dark" : "light"]
    readonly property color accentText: dark ? "#141414" : "#FFFFFF"
    /// Seçili satır ve işlem tuşu zemini. Koyu temada nötr gri kalır; vurgu yalnızca yazı ve ikondadır.
    readonly property color accentSoft: dark ? "#434343" : Qt.alpha(accent, 0.12)

    readonly property color background: dark ? "#242424" : "#F3F4F7"
    readonly property color surface: dark ? "#2C2C2C" : "#FFFFFF"
    readonly property color surfaceRaised: dark ? "#343434" : "#F8F9FB"
    readonly property color border: dark ? "#414141" : "#E3E6EC"
    readonly property color text: dark ? "#EEEEEE" : "#151922"
    readonly property color textMuted: dark ? "#A3A3A3" : "#6A7285"
    readonly property color danger: dark ? "#FF7A7A" : "#D92D20"

    readonly property color keyNumber: dark ? "#383838" : "#FFFFFF"
    readonly property color keyFunction: dark ? "#2F2F2F" : "#E9ECF2"
    readonly property color keyOperator: accentSoft
    readonly property color segmentSelected: dark ? "#4D4D4D" : "#FFFFFF"
    readonly property color keyPressedOverlay: dark ? Qt.rgba(1, 1, 1, 0.08) : Qt.rgba(0, 0, 0, 0.06)

    readonly property var curveColors: dark
        ? ["#7C88FF", "#FB6F8C", "#2ED3B7", "#FDA44B", "#A98BFA"]
        : ["#4F5BEA", "#E0315B", "#0E9384", "#D9730D", "#7A47E0"]

    readonly property int radius: 14
    readonly property int radiusSmall: 10
    readonly property int spacing: 8
    readonly property int animationDuration: 140

    readonly property string monoFamily: Qt.platform.os === "windows" ? "Consolas"
        : (Qt.platform.os === "osx" || Qt.platform.os === "ios") ? "Menlo" : "monospace"
}
