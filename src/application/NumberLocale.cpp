#include "NumberLocale.h"

namespace calc::app {

namespace {

bool isDigitAt(const QString &text, qsizetype i)
{
    return i >= 0 && i < text.size() && text.at(i).isDigit();
}

/// "1.234" ya da "12.345.678" içindeki nokta binlik ayırıcı mı?
bool isGroupingDot(const QString &text, qsizetype dot)
{
    qsizetype start = dot;
    while (isDigitAt(text, start - 1))
        --start;
    const qsizetype before = dot - start;
    if (before == 0 || before > 3 || text.at(start) == QLatin1Char('0'))
        return false;
    qsizetype after = 0;
    while (isDigitAt(text, dot + 1 + after))
        ++after;
    return after == 3;
}

} // namespace

NumberLocale::NumberLocale(QChar decimalSeparator)
    : m_decimal(decimalSeparator == QLatin1Char(',') ? QLatin1Char(',') : QLatin1Char('.'))
{
}

QChar NumberLocale::argumentSeparator() const
{
    return m_decimal == QLatin1Char(',') ? QLatin1Char(';') : QLatin1Char(',');
}

QChar NumberLocale::groupSeparator() const
{
    return m_decimal == QLatin1Char(',') ? QLatin1Char('.') : QLatin1Char(',');
}

QString NumberLocale::toCanonical(const QString &text) const
{
    QString result;
    result.reserve(text.size());
    for (qsizetype i = 0; i < text.size(); ++i) {
        const QChar c = text.at(i);
        if (c == QChar(0x00A0) || c == QChar(0x202F)) // yapıştırılan bölünmez boşluklar
            continue;
        if (m_decimal == QLatin1Char(',')) {
            if (c == QLatin1Char(','))
                result += QLatin1Char('.');
            else if (c != QLatin1Char('.') || !isGroupingDot(text, i))
                result += c;
        } else {
            result += c == QLatin1Char(',') ? QLatin1Char(';') : c;
        }
    }
    return result;
}

QString NumberLocale::toDisplay(const QString &canonical) const
{
    QString result = canonical;
    if (m_decimal == QLatin1Char(','))
        result.replace(QLatin1Char('.'), QLatin1Char(','));
    else
        result.replace(QLatin1Char(';'), QLatin1Char(','));
    return result;
}

core::NumberFormat NumberLocale::format(core::Notation notation, int precision, bool grouping) const
{
    core::NumberFormat f;
    f.notation = notation;
    f.precision = precision;
    f.decimalSeparator = m_decimal.toLatin1();
    f.groupSeparator = grouping ? groupSeparator().toLatin1() : '\0';
    return f;
}

} // namespace calc::app
