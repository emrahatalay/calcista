#include "GraphController.h"

#include "AppSettings.h"
#include "ErrorText.h"
#include "VariablesModel.h"

#include <calc/core/CalcError.h>
#include <calc/core/Parser.h>

#include <QRegularExpression>

#include <cmath>
#include <utility>

namespace calc::app {

GraphController::GraphController(AppSettings &settings, VariablesModel &variables, QObject *parent)
    : QObject(parent), m_settings(settings), m_variables(variables)
{
    m_expressions = {QStringLiteral("sin(x)"), QStringLiteral("x^2/4−1")};
    m_errors = {QString(), QString()};
    m_compiled.resize(2);
    compile(0);
    compile(1);
    connect(&settings, &AppSettings::changed, this, [this] {
        for (int i = 0; i < count(); ++i)
            compile(i);
        emit expressionsChanged();
        emit plotChanged();
    });
    connect(&variables, &VariablesModel::countChanged, this, &GraphController::plotChanged);
}

void GraphController::compile(int index)
{
    static const QRegularExpression prefix(QStringLiteral("^\\s*(?:y|[a-zA-Z]\\(x\\))\\s*="));
    QString text = m_expressions.at(index);
    text.remove(prefix);
    auto &target = m_compiled[static_cast<std::size_t>(index)];
    target.reset();
    m_errors[index].clear();
    if (text.trimmed().isEmpty())
        return;
    try {
        core::Statement statement = core::parse(m_settings.locale().toCanonical(text).toStdString());
        if (!statement.assignTo.empty())
            throw core::CalcError(core::ErrorCode::Syntax);
        target = std::shared_ptr<const core::Node>(std::move(statement.root));
    } catch (const core::CalcError &e) {
        m_errors[index] = errorText(e.code());
    }
}

void GraphController::setExpression(int index, const QString &text)
{
    if (index < 0 || index >= count() || m_expressions.at(index) == text)
        return;
    m_expressions[index] = text;
    compile(index);
    emit expressionsChanged();
    emit plotChanged();
}

void GraphController::setRadians(bool radians)
{
    if (std::exchange(m_radians, radians) != radians)
        emit plotChanged();
}

void GraphController::add()
{
    if (count() >= maxCount())
        return;
    m_expressions.append(QString());
    m_errors.append(QString());
    m_compiled.emplace_back();
    emit expressionsChanged();
}

void GraphController::remove(int index)
{
    if (index < 0 || index >= count())
        return;
    m_expressions.removeAt(index);
    m_errors.removeAt(index);
    m_compiled.erase(m_compiled.begin() + index);
    emit expressionsChanged();
    emit plotChanged();
}

bool GraphController::isPlottable(int index) const
{
    return index >= 0 && index < count() && m_compiled[static_cast<std::size_t>(index)] != nullptr;
}

double GraphController::valueAt(int index, double x) const
{
    if (!isPlottable(index))
        return std::nan("");
    return core::evaluateFast(*m_compiled[static_cast<std::size_t>(index)], x, m_radians ? core::AngleUnit::Radian : core::AngleUnit::Degree,
                              m_variables.values());
}

} // namespace calc::app
