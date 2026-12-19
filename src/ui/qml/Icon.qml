import QtQuick
import QtQuick.Shapes

/// 24×24 ızgarada çizilmiş çizgi ikonlar. Dış dosya ya da yazı tipi gerektirmez.
Item {
    id: root

    property string name
    property color color: Theme.text
    property real size: 22
    property real strokeWidth: 1.9

    implicitWidth: size
    implicitHeight: size

    readonly property var paths: ({
        "menu": "M4 6h16M4 12h16M4 18h16",
        "history": "M3.5 12a8.5 8.5 0 1 0 2.6-6.1L3.5 8.5M3.5 3.5v5h5M12 7.5V12l3 2",
        "settings": "M4 6h9M17 6h3M15 4v4M4 12h3M11 12h9M9 10v4M4 18h11M19 18h1M17 16v4",
        "backspace": "M21 5H9.5L3 12l6.5 7H21a1 1 0 0 0 1-1V6a1 1 0 0 0-1-1zM11.5 9l6 6M17.5 9l-6 6",
        "standard": "M7 3h10a2 2 0 0 1 2 2v14a2 2 0 0 1-2 2H7a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2zM8.5 7h7v3h-7zM9 14h.01M12 14h.01M15 14h.01M9 17.5h.01M12 17.5h.01M15 17.5h.01",
        "scientific": "M3 13h3l3.5 7L15 4h6M14 13l5 5M19 13l-5 5",
        "programmer": "M8 7l-5 5 5 5M16 7l5 5-5 5M14 4l-4 16",
        "graph": "M3 3v18h18M7 15c2-7 4-7 6-2s4 4 6-5",
        "converter": "M7 4L3 8l4 4M3 8h14M17 20l4-4-4-4M21 16H7",
        "date": "M5 5h14a2 2 0 0 1 2 2v12a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2V7a2 2 0 0 1 2-2zM3 10h18M8 3v4M16 3v4",
        "close": "M6 6l12 12M18 6L6 18",
        "trash": "M4 7h16M10 11v6M14 11v6M6 7l1 13h10l1-13M9 7V4h6v3",
        "search": "M11 4a7 7 0 1 0 0 14 7 7 0 0 0 0-14zM20 20l-4-4",
        "plus": "M12 5v14M5 12h14",
        "minus": "M5 12h14",
        "copy": "M9 9h11v11H9zM5 15H4V4h11v1",
        "paste": "M8 4H6a2 2 0 0 0-2 2v14a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V6a2 2 0 0 0-2-2h-2M9 2h6v4H9zM9 13h6M9 17h4",
        "swap": "M7 3v14M3 13l4 4 4-4M17 21V7M13 11l4-4 4 4",
        "target": "M12 3v3M12 18v3M3 12h3M18 12h3M12 7a5 5 0 1 0 0 10 5 5 0 0 0 0-10z",
        "variable": "M8 4C6 4 5 5 5 7v2l-2 3 2 3v2c0 2 1 3 3 3M16 4c2 0 3 1 3 3v2l2 3-2 3v2c0 2-1 3-3 3M10 9l4 6M14 9l-4 6",
        "chevronLeft": "M15 6l-6 6 6 6",
        "chevronRight": "M9 6l6 6-6 6",
        "chevronDown": "M6 9l6 6 6-6",
        "check": "M5 12.5l4.5 4.5L19 7.5",
        "zoomIn": "M11 4a7 7 0 1 0 0 14 7 7 0 0 0 0-14zM20 20l-4-4M11 8v6M8 11h6",
        "zoomOut": "M11 4a7 7 0 1 0 0 14 7 7 0 0 0 0-14zM20 20l-4-4M8 11h6"
    })

    Shape {
        anchors.centerIn: parent
        width: 24
        height: 24
        scale: root.size / 24
        preferredRendererType: Shape.CurveRenderer

        ShapePath {
            strokeColor: root.color
            strokeWidth: root.strokeWidth
            fillColor: "transparent"
            capStyle: ShapePath.RoundCap
            joinStyle: ShapePath.RoundJoin
            PathSvg { path: root.paths[root.name] ?? "" }
        }
    }
}
