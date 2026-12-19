#include "GraphView.h"

#include <QPainter>
#include <QPainterPath>

#include <algorithm>
#include <cmath>

namespace calc::ui {

namespace {

constexpr double kMinPixelsPerUnit = 1e-6;
constexpr double kMaxPixelsPerUnit = 1e8;
constexpr double kDefaultPixelsPerUnit = 40.0;

/// 1, 2, 5 × 10^n dizisinden, en az minPixels aralıklı ızgara adımı.
double niceStep(double pixelsPerUnit, double minPixels)
{
    const double raw = minPixels / pixelsPerUnit;
    const double magnitude = std::pow(10.0, std::floor(std::log10(raw)));
    for (const double m : {1.0, 2.0, 5.0, 10.0}) {
        if (m * magnitude >= raw)
            return m * magnitude;
    }
    return 10.0 * magnitude;
}

} // namespace

GraphView::GraphView(QQuickItem *parent) : QQuickPaintedItem(parent)
{
    setAntialiasing(true);
    connect(this, &GraphView::appearanceChanged, this, [this] { update(); });
}

void GraphView::setController(app::GraphController *controller)
{
    if (m_controller == controller)
        return;
    if (m_controller)
        disconnect(m_controller, nullptr, this, nullptr);
    m_controller = controller;
    if (m_controller)
        connect(m_controller, &app::GraphController::plotChanged, this, [this] { update(); });
    emit controllerChanged();
    update();
}

double GraphView::toScreenX(double x) const
{
    return width() / 2.0 + (x - m_centerX) * m_pixelsPerUnit;
}

double GraphView::toScreenY(double y) const
{
    return height() / 2.0 - (y - m_centerY) * m_pixelsPerUnit;
}

double GraphView::toWorldX(double px) const
{
    return m_centerX + (px - width() / 2.0) / m_pixelsPerUnit;
}

void GraphView::pan(qreal dx, qreal dy)
{
    m_centerX -= dx / m_pixelsPerUnit;
    m_centerY += dy / m_pixelsPerUnit;
    update();
}

void GraphView::zoom(qreal factor, qreal px, qreal py)
{
    const double worldX = toWorldX(px);
    const double worldY = m_centerY + (height() / 2.0 - py) / m_pixelsPerUnit;
    m_pixelsPerUnit = std::clamp(m_pixelsPerUnit * factor, kMinPixelsPerUnit, kMaxPixelsPerUnit);
    m_centerX = worldX - (px - width() / 2.0) / m_pixelsPerUnit;
    m_centerY = worldY - (height() / 2.0 - py) / m_pixelsPerUnit;
    update();
}

void GraphView::reset()
{
    m_centerX = 0.0;
    m_centerY = 0.0;
    m_pixelsPerUnit = kDefaultPixelsPerUnit;
    update();
}

QString GraphView::label(double value, double step) const
{
    if (std::fabs(value) < step / 2.0)
        return QStringLiteral("0");
    const int decimals = std::max(0, -static_cast<int>(std::floor(std::log10(step))));
    const bool scientific = std::fabs(value) >= 1e6 || decimals > 5;
    QString text = scientific ? QString::number(value, 'g', 3) : QString::number(value, 'f', decimals);
    text.replace(QLatin1Char('.'), m_decimalSeparator);
    text.replace(QLatin1Char('-'), QChar(0x2212));
    return text;
}

void GraphView::drawGrid(QPainter *painter) const
{
    const double step = niceStep(m_pixelsPerUnit, 56.0);
    const double minor = step / 5.0;
    const QColor minorColor = QColor(m_gridColor.red(), m_gridColor.green(), m_gridColor.blue(), m_gridColor.alpha() / 2);

    const auto drawLines = [&](double spacing, const QColor &color) {
        painter->setPen(QPen(color, 1.0));
        for (double x = std::ceil(toWorldX(0) / spacing) * spacing; toScreenX(x) <= width(); x += spacing)
            painter->drawLine(QPointF(toScreenX(x), 0), QPointF(toScreenX(x), height()));
        const double top = m_centerY + height() / 2.0 / m_pixelsPerUnit;
        for (double y = std::floor(top / spacing) * spacing; toScreenY(y) <= height(); y -= spacing)
            painter->drawLine(QPointF(0, toScreenY(y)), QPointF(width(), toScreenY(y)));
    };
    if (minor * m_pixelsPerUnit >= 8.0)
        drawLines(minor, minorColor);
    drawLines(step, m_gridColor);

    // Eksenler ekran dışındaysa kenara yapışık çizilir; etiketler hep okunur kalır.
    const double axisX = std::clamp(toScreenX(0), 0.0, width() - 1.0);
    const double axisY = std::clamp(toScreenY(0), 0.0, height() - 1.0);
    painter->setPen(QPen(m_axisColor, 1.4));
    painter->drawLine(QPointF(axisX, 0), QPointF(axisX, height()));
    painter->drawLine(QPointF(0, axisY), QPointF(width(), axisY));

    QFont font = painter->font();
    font.setPixelSize(11);
    painter->setFont(font);
    painter->setPen(m_labelColor);
    const QFontMetricsF metrics(font);
    const bool labelsBelow = axisY < height() - 20.0;
    for (double x = std::ceil(toWorldX(0) / step) * step; toScreenX(x) <= width(); x += step) {
        if (std::fabs(x) < step / 2.0)
            continue;
        const QString text = label(x, step);
        const double w = metrics.horizontalAdvance(text);
        painter->drawText(QPointF(toScreenX(x) - w / 2.0, labelsBelow ? axisY + 14.0 : axisY - 5.0), text);
    }
    const bool labelsRight = axisX < width() - 48.0;
    const double top = m_centerY + height() / 2.0 / m_pixelsPerUnit;
    for (double y = std::floor(top / step) * step; toScreenY(y) <= height(); y -= step) {
        if (std::fabs(y) < step / 2.0)
            continue;
        const QString text = label(y, step);
        const double w = metrics.horizontalAdvance(text);
        painter->drawText(QPointF(labelsRight ? axisX + 5.0 : axisX - w - 5.0, toScreenY(y) + 4.0), text);
    }
}

void GraphView::drawCurve(QPainter *painter, int index) const
{
    const QColor color = m_curveColors.isEmpty() ? QColor(Qt::blue) : m_curveColors.at(index % m_curveColors.size());
    painter->setPen(QPen(color, 2.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));

    QPainterPath path;
    bool drawing = false;
    double previousY = 0.0;
    const double limit = height() * 4.0;
    const int samples = static_cast<int>(width() * 2.0);
    for (int i = 0; i <= samples; ++i) {
        const double px = width() * i / samples;
        const double y = m_controller->valueAt(index, toWorldX(px));
        const double py = toScreenY(y);
        if (!std::isfinite(py)) {
            drawing = false;
            continue;
        }
        // Dikey asimptotta (tan, 1/x) eğri kırılır, iki ucu birleştirilmez.
        const bool jump = drawing && std::fabs(py - previousY) > height()
            && ((py < 0 && previousY > height()) || (py > height() && previousY < 0));
        const QPointF point(px, std::clamp(py, -limit, limit));
        if (!drawing || jump)
            path.moveTo(point);
        else
            path.lineTo(point);
        drawing = true;
        previousY = py;
    }
    painter->drawPath(path);
}

void GraphView::drawTrace(QPainter *painter) const
{
    if (m_traceX < 0 || m_traceX > width() || !m_controller)
        return;
    painter->setPen(QPen(m_axisColor, 1.0, Qt::DashLine));
    painter->drawLine(QPointF(m_traceX, 0), QPointF(m_traceX, height()));

    const double x = toWorldX(m_traceX);
    const double step = niceStep(m_pixelsPerUnit, 56.0) / 100.0;
    QFont font = painter->font();
    font.setPixelSize(12);
    font.setBold(true);
    painter->setFont(font);
    const QFontMetricsF metrics(font);

    QList<QRectF> occupied;
    for (int i = 0; i < m_controller->count(); ++i) {
        const double y = m_controller->valueAt(i, x);
        if (!std::isfinite(y))
            continue;
        const QColor color = m_curveColors.isEmpty() ? QColor(Qt::blue) : m_curveColors.at(i % m_curveColors.size());
        const QPointF point(m_traceX, toScreenY(y));
        painter->setPen(Qt::NoPen);
        painter->setBrush(color);
        painter->drawEllipse(point, 5.0, 5.0);

        const QString text = QStringLiteral("(%1; %2)").arg(label(x, step), label(y, step));
        const QRectF box(point.x() + 10.0, point.y() - 24.0, metrics.horizontalAdvance(text) + 14.0, 22.0);
        QRectF placed = box.right() > width() ? box.translated(-box.width() - 20.0, 0) : box;
        // Yakın eğrilerin etiketleri üst üste binmesin.
        while (std::any_of(occupied.cbegin(), occupied.cend(), [&](const QRectF &r) { return r.intersects(placed); }))
            placed.translate(0, 4.0);
        occupied.append(placed);
        painter->setBrush(m_backgroundColor);
        painter->setPen(QPen(color, 1.2));
        painter->drawRoundedRect(placed, 6.0, 6.0);
        painter->setPen(color);
        painter->drawText(placed, Qt::AlignCenter, text);
    }
    painter->setBrush(Qt::NoBrush);
}

void GraphView::paint(QPainter *painter)
{
    painter->fillRect(boundingRect(), m_backgroundColor);
    painter->setRenderHint(QPainter::Antialiasing);
    drawGrid(painter);
    if (!m_controller)
        return;
    for (int i = 0; i < m_controller->count(); ++i) {
        if (m_controller->isPlottable(i))
            drawCurve(painter, i);
    }
    drawTrace(painter);
}

} // namespace calc::ui
