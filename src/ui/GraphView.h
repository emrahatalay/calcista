#pragma once

#include <GraphController.h>

#include <QColor>
#include <QPointer>
#include <QQuickPaintedItem>
#include <QtQml/qqmlregistration.h>

namespace calc::ui {

/// Koordinat düzlemi ve fonksiyon eğrileri. Kaydırma ve yakınlaştırma QML'deki
/// işleyicilerden pan()/zoom() ile gelir.
class GraphView : public QQuickPaintedItem {
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(calc::app::GraphController *controller READ controller WRITE setController NOTIFY controllerChanged)
    Q_PROPERTY(QList<QColor> curveColors MEMBER m_curveColors NOTIFY appearanceChanged)
    Q_PROPERTY(QColor axisColor MEMBER m_axisColor NOTIFY appearanceChanged)
    Q_PROPERTY(QColor gridColor MEMBER m_gridColor NOTIFY appearanceChanged)
    Q_PROPERTY(QColor labelColor MEMBER m_labelColor NOTIFY appearanceChanged)
    Q_PROPERTY(QColor backgroundColor MEMBER m_backgroundColor NOTIFY appearanceChanged)
    Q_PROPERTY(QString decimalSeparator MEMBER m_decimalSeparator NOTIFY appearanceChanged)
    /// İz sürme çizgisinin piksel konumu; < 0 ise gizli.
    Q_PROPERTY(qreal traceX MEMBER m_traceX NOTIFY appearanceChanged)

public:
    explicit GraphView(QQuickItem *parent = nullptr);

    [[nodiscard]] app::GraphController *controller() const { return m_controller; }
    void setController(app::GraphController *controller);

    void paint(QPainter *painter) override;

    Q_INVOKABLE void pan(qreal dx, qreal dy);
    /// factor > 1 yakınlaştırır; (px, py) sabit kalan nokta.
    Q_INVOKABLE void zoom(qreal factor, qreal px, qreal py);
    Q_INVOKABLE void reset();

signals:
    void controllerChanged();
    void appearanceChanged();

private:
    [[nodiscard]] double toScreenX(double x) const;
    [[nodiscard]] double toScreenY(double y) const;
    [[nodiscard]] double toWorldX(double px) const;
    [[nodiscard]] QString label(double value, double step) const;
    void drawGrid(QPainter *painter) const;
    void drawCurve(QPainter *painter, int index) const;
    void drawTrace(QPainter *painter) const;

    QPointer<app::GraphController> m_controller;
    double m_centerX = 0.0;
    double m_centerY = 0.0;
    double m_pixelsPerUnit = 40.0;
    QList<QColor> m_curveColors;
    QColor m_axisColor = Qt::gray;
    QColor m_gridColor = Qt::lightGray;
    QColor m_labelColor = Qt::gray;
    QColor m_backgroundColor = Qt::white;
    QString m_decimalSeparator = QStringLiteral(".");
    qreal m_traceX = -1;
};

} // namespace calc::ui
