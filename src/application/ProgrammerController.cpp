#include "ProgrammerController.h"

#include "AppSettings.h"
#include "ErrorText.h"

#include <calc/core/CalcError.h>
#include <calc/core/ProgrammerEngine.h>

#include <QClipboard>
#include <QGuiApplication>

namespace calc::app {

namespace {

bool isOperatorToken(const QString &token)
{
    return token.startsWith(QLatin1Char(' ')) || QStringLiteral("+−×÷").contains(token);
}

} // namespace

ProgrammerController::ProgrammerController(AppSettings &settings, QObject *parent)
    : QObject(parent), m_settings(settings)
{
    connect(&m_editor, &ExpressionEditor::textChanged, this, [this] {
        setError({});
        recompute();
    });
}

void ProgrammerController::setBase(int base)
{
    if (base == m_base || (base != 2 && base != 8 && base != 10 && base != 16))
        return;
    m_base = base;
    emit formatChanged();
    showValue();
}

void ProgrammerController::setBits(int bits)
{
    if (bits == m_bits || (bits != 8 && bits != 16 && bits != 32 && bits != 64))
        return;
    m_bits = bits;
    m_value &= bits == 64 ? ~0ULL : (1ULL << bits) - 1;
    emit formatChanged();
    showValue();
}

void ProgrammerController::setSigned(bool isSigned)
{
    if (isSigned == m_signed)
        return;
    m_signed = isSigned;
    emit formatChanged();
    showValue();
}

QString ProgrammerController::formatted(int base) const
{
    return QString::fromStdString(core::formatInteger(m_value, base, {m_bits, m_signed}));
}

QString ProgrammerController::grouped(int base, int group) const
{
    const QString plain = formatted(base);
    const bool negative = plain.startsWith(QChar(0x2212));
    const QString digits = negative ? plain.mid(1) : plain;
    QString result;
    for (qsizetype i = 0; i < digits.size(); ++i) {
        if (i > 0 && (digits.size() - i) % group == 0)
            result += base == 10 ? m_settings.locale().groupSeparator() : QLatin1Char(' ');
        result += digits.at(i);
    }
    return negative ? QString(QChar(0x2212)) + result : result;
}

void ProgrammerController::recompute()
{
    if (m_editor.text().trimmed().isEmpty()) {
        m_value = 0;
        emit valueChanged();
        return;
    }
    try {
        m_value = core::evaluateInteger(m_editor.text().toStdString(), m_base, {m_bits, m_signed});
        emit valueChanged();
    } catch (const core::CalcError &) {
        // Yazım sürerken yarım ifade olağandır; hata yalnızca '=' ile gösterilir.
    }
}

void ProgrammerController::showValue()
{
    m_editor.setText(formatted(m_base));
    m_showingResult = true;
    emit valueChanged();
}

void ProgrammerController::setError(const QString &error)
{
    if (error != m_error) {
        m_error = error;
        emit errorChanged();
    }
}

void ProgrammerController::input(const QString &token)
{
    if (m_showingResult && !isOperatorToken(token))
        m_editor.clear();
    m_showingResult = false;
    m_editor.insert(token);
}

void ProgrammerController::evaluate()
{
    try {
        m_value = core::evaluateInteger(m_editor.text().toStdString(), m_base, {m_bits, m_signed});
        showValue();
    } catch (const core::CalcError &e) {
        setError(errorText(e.code()));
    }
}

void ProgrammerController::clear()
{
    m_editor.clear();
    m_showingResult = false;
}

void ProgrammerController::backspace()
{
    m_showingResult = false;
    m_editor.backspace();
}

bool ProgrammerController::isDigitEnabled(const QString &digit) const
{
    bool ok = false;
    const int value = digit.toInt(&ok, 16);
    return ok && value < m_base;
}

bool ProgrammerController::bit(int index) const
{
    return index >= 0 && index < 64 && ((m_value >> index) & 1ULL) != 0;
}

void ProgrammerController::toggleBit(int index)
{
    if (index < 0 || index >= m_bits)
        return;
    m_value ^= 1ULL << index;
    showValue();
}

void ProgrammerController::copy(int base) const
{
    QGuiApplication::clipboard()->setText(formatted(base));
}

} // namespace calc::app
