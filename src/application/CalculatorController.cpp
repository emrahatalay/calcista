#include "CalculatorController.h"

#include "AppSettings.h"
#include "ErrorText.h"
#include "HistoryModel.h"
#include "VariablesModel.h"

#include <calc/core/CalcError.h>
#include <calc/core/Evaluator.h>
#include <calc/core/NumberFormatter.h>
#include <calc/core/Parser.h>

#include <QClipboard>
#include <QGuiApplication>
#include <QRegularExpression>

namespace calc::app {

namespace {

bool continuesPrevious(const QString &token)
{
    static const QString operators = QStringLiteral("+−-×*÷/^!%²");
    return !token.isEmpty() && (operators.contains(token.front()) || token.startsWith(QStringLiteral(" mod")));
}

bool isAssignableName(const QString &name)
{
    static const QRegularExpression pattern(QStringLiteral("^[\\p{L}_][\\p{L}\\d_]*$"),
                                            QRegularExpression::UseUnicodePropertiesOption);
    return pattern.match(name).hasMatch() && name != QStringLiteral("mod") && !core::isReservedName(name.toStdString());
}

bool isNumberChar(QChar c, QChar decimal)
{
    return c.isDigit() || c == decimal || c == QLatin1Char('E');
}

} // namespace

CalculatorController::CalculatorController(AppSettings &settings, HistoryModel &history, VariablesModel &variables,
                                           QObject *parent)
    : QObject(parent), m_settings(settings), m_history(history), m_variables(variables)
{
    connect(&m_editor, &ExpressionEditor::textChanged, this, [this] {
        setError({});
        updatePreview();
    });
    connect(&settings, &AppSettings::changed, this, [this] {
        updatePreview();
        emit memoryChanged();
    });
}

QString CalculatorController::memory() const
{
    return m_hasMemory ? formatted(m_memory, false) : QString();
}

QString CalculatorController::formatted(const core::Decimal &value, bool forEditing) const
{
    return QString::fromStdString(core::format(value, m_settings.numberFormat(forEditing)));
}

CalculatorController::Outcome CalculatorController::compute(const QString &displayText) const
{
    const QString canonical = m_settings.locale().toCanonical(displayText);
    const core::Statement statement = core::parse(canonical.toStdString());

    core::EvaluationContext context;
    context.angleUnit = m_settings.coreAngleUnit();
    context.variables = m_variables.values();
    context.variables["Ans"] = m_answer;
    return {core::evaluate(*statement.root, context), statement.assignTo};
}

std::optional<core::Decimal> CalculatorController::currentValue() const
{
    try {
        return compute(m_editor.text()).value;
    } catch (const core::CalcError &) {
        return std::nullopt;
    }
}

void CalculatorController::updatePreview()
{
    QString preview;
    const QString text = m_editor.text().trimmed();
    if (!m_showingResult && !text.isEmpty()) {
        const auto value = currentValue();
        // Tek başına yazılmış bir sayıyı tekrar göstermenin anlamı yok.
        if (value && formatted(*value, true) != text && !core::Decimal::parse(m_settings.locale().toCanonical(text).toStdString()))
            preview = formatted(*value, false);
    }
    if (preview != m_preview) {
        m_preview = preview;
        emit previewChanged();
    }
}

void CalculatorController::setError(const QString &error)
{
    if (error != m_error) {
        m_error = error;
        emit errorChanged();
    }
}

void CalculatorController::leaveResultState()
{
    if (m_showingResult) {
        m_showingResult = false;
        emit lastExpressionChanged();
    }
}

void CalculatorController::startOver(const QString &text)
{
    leaveResultState();
    m_editor.setText(text);
}

void CalculatorController::input(const QString &token)
{
    if (m_showingResult) {
        startOver(continuesPrevious(token) ? QStringLiteral("Ans") : QString());
    }
    m_editor.insert(token);
}

void CalculatorController::evaluate()
{
    const QString text = m_editor.text().trimmed();
    if (text.isEmpty() || m_showingResult)
        return;
    try {
        const Outcome outcome = compute(text);
        m_answer = outcome.value;
        if (!outcome.assignTo.empty())
            m_variables.set(outcome.assignTo, outcome.value);
        const QString canonical = m_settings.locale().toCanonical(text);
        const bool isPlainNumber = core::Decimal::parse(canonical.toStdString()).has_value();
        if (!isPlainNumber)
            m_history.add({canonical, QString::fromStdString(outcome.value.toString()), QDateTime::currentDateTime()});

        m_lastExpression = text + QStringLiteral(" =");
        m_showingResult = true;
        m_editor.setText(formatted(outcome.value, true));
        emit lastExpressionChanged();
        updatePreview();
    } catch (const core::CalcError &e) {
        setError(errorText(e.code()));
    }
}

void CalculatorController::clear()
{
    m_lastExpression.clear();
    startOver({});
    emit lastExpressionChanged();
}

void CalculatorController::backspace()
{
    if (m_showingResult) {
        clear();
        return;
    }
    m_editor.backspace();
}

void CalculatorController::negate()
{
    if (m_showingResult) {
        const core::Decimal negated = -m_answer;
        startOver(formatted(negated, true));
        return;
    }
    const QString text = m_editor.text();
    const QChar decimal = m_settings.locale().decimalSeparator();
    int start = m_editor.cursorPosition();
    while (start > 0 && isNumberChar(text.at(start - 1), decimal))
        --start;

    const QChar minus(0x2212);
    if (start > 0 && (text.at(start - 1) == minus || text.at(start - 1) == QLatin1Char('-'))) {
        const bool unary = start == 1 || QStringLiteral("(+−-×*÷/^;,").contains(text.at(start - 2));
        if (unary) {
            const int cursor = m_editor.cursorPosition();
            m_editor.removeRange(start - 1, start);
            m_editor.setCursorPosition(cursor - 1);
            return;
        }
    }
    const int cursor = m_editor.cursorPosition();
    m_editor.setCursorPosition(start);
    m_editor.insert(QString(minus));
    m_editor.setCursorPosition(cursor + 1);
}

void CalculatorController::memoryClear()
{
    m_hasMemory = false;
    m_memory = {};
    emit memoryChanged();
}

void CalculatorController::memoryRecall()
{
    if (m_hasMemory)
        input(formatted(m_memory, true));
}

void CalculatorController::memoryAdd()
{
    if (const auto value = m_showingResult ? std::optional(m_answer) : currentValue()) {
        m_memory += *value;
        m_hasMemory = true;
        emit memoryChanged();
    }
}

void CalculatorController::memorySubtract()
{
    if (const auto value = m_showingResult ? std::optional(m_answer) : currentValue()) {
        m_memory -= *value;
        m_hasMemory = true;
        emit memoryChanged();
    }
}

void CalculatorController::recallExpression(int historyRow)
{
    const HistoryEntry entry = m_history.entry(historyRow);
    if (!entry.expression.isEmpty())
        startOver(m_settings.locale().toDisplay(entry.expression));
}

void CalculatorController::recallResult(int historyRow)
{
    const auto value = core::Decimal::parse(m_history.entry(historyRow).value.toStdString());
    if (value)
        input(formatted(*value, true));
}

void CalculatorController::insertVariable(const QString &name)
{
    input(name);
}

bool CalculatorController::canAssign() const
{
    return !m_showingResult && isAssignableName(m_editor.text().trimmed());
}

bool CalculatorController::storeVariable(const QString &name)
{
    const auto value = m_showingResult ? std::optional(m_answer) : currentValue();
    if (!value || !isAssignableName(name.trimmed()))
        return false;
    m_variables.set(name.trimmed().toStdString(), *value);
    return true;
}

void CalculatorController::copyResult() const
{
    const auto value = m_showingResult ? std::optional(m_answer) : currentValue();
    const QString text = value ? formatted(*value, true) : m_editor.text();
    QGuiApplication::clipboard()->setText(text);
}

void CalculatorController::paste()
{
    QString text = QGuiApplication::clipboard()->text().trimmed();
    text.remove(QLatin1Char('\n')).remove(QLatin1Char('\r'));
    if (!text.isEmpty())
        input(text);
}

} // namespace calc::app
