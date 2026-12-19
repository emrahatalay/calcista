#include "AppSettings.h"

#include "ports/SettingsStore.h"

#include <QLocale>

#include <algorithm>
#include <utility>

namespace calc::app {

namespace {

constexpr int kMinPrecision = 4;
constexpr int kMaxPrecision = 32;

} // namespace

AppSettings::AppSettings(SettingsStore &store, QObject *parent)
    : QObject(parent)
    , m_store(store)
    , m_theme(store.value(QStringLiteral("theme"), SystemTheme).toInt())
    , m_accent(store.value(QStringLiteral("accent"), 0).toInt())
    , m_language(store.value(QStringLiteral("language"), QString()).toString())
    , m_decimalMode(store.value(QStringLiteral("decimalMode"), DecimalAuto).toInt())
    , m_angleUnit(store.value(QStringLiteral("angleUnit"), 0).toInt())
    , m_notation(store.value(QStringLiteral("notation"), 0).toInt())
    , m_precision(std::clamp(store.value(QStringLiteral("precision"), 16).toInt(), kMinPrecision, kMaxPrecision))
    , m_decimals(std::clamp(store.value(QStringLiteral("decimals"), 4).toInt(), 0, kMaxPrecision))
    , m_grouping(store.value(QStringLiteral("grouping"), true).toBool())
    , m_keepHistory(store.value(QStringLiteral("keepHistory"), true).toBool())
    , m_page(store.value(QStringLiteral("page"), 0).toInt())
{
}

void AppSettings::store(const char *key, const QVariant &value)
{
    m_store.setValue(QString::fromLatin1(key), value);
    emit changed();
}

void AppSettings::setTheme(int value)
{
    if (std::exchange(m_theme, value) != value)
        store("theme", value);
}

void AppSettings::setAccent(int value)
{
    if (std::exchange(m_accent, value) != value)
        store("accent", value);
}

void AppSettings::setLanguage(const QString &value)
{
    if (std::exchange(m_language, value) != value)
        store("language", value);
}

void AppSettings::setDecimalMode(int value)
{
    if (std::exchange(m_decimalMode, value) != value)
        store("decimalMode", value);
}

void AppSettings::setAngleUnit(int value)
{
    if (std::exchange(m_angleUnit, value) != value)
        store("angleUnit", value);
}

void AppSettings::setNotation(int value)
{
    if (std::exchange(m_notation, value) != value)
        store("notation", value);
}

void AppSettings::setPrecision(int value)
{
    value = std::clamp(value, kMinPrecision, kMaxPrecision);
    if (std::exchange(m_precision, value) != value)
        store("precision", value);
}

void AppSettings::setDecimals(int value)
{
    value = std::clamp(value, 0, kMaxPrecision);
    if (std::exchange(m_decimals, value) != value)
        store("decimals", value);
}

void AppSettings::setGrouping(bool value)
{
    if (std::exchange(m_grouping, value) != value)
        store("grouping", value);
}

void AppSettings::setKeepHistory(bool value)
{
    if (std::exchange(m_keepHistory, value) != value)
        store("keepHistory", value);
}

void AppSettings::setPage(int value)
{
    if (std::exchange(m_page, value) != value)
        store("page", value);
}

QString AppSettings::effectiveLanguage() const
{
    if (!m_language.isEmpty())
        return m_language;
    return QLocale::system().language() == QLocale::Turkish ? QStringLiteral("tr") : QStringLiteral("en");
}

NumberLocale AppSettings::locale() const
{
    switch (m_decimalMode) {
    case DecimalPoint:
        return NumberLocale(QLatin1Char('.'));
    case DecimalComma:
        return NumberLocale(QLatin1Char(','));
    default:
        return NumberLocale(QLocale(effectiveLanguage()).decimalPoint().front());
    }
}

core::AngleUnit AppSettings::coreAngleUnit() const
{
    switch (m_angleUnit) {
    case 1:
        return core::AngleUnit::Radian;
    case 2:
        return core::AngleUnit::Gradian;
    default:
        return core::AngleUnit::Degree;
    }
}

core::NumberFormat AppSettings::numberFormat(bool forEditing) const
{
    const auto notation = static_cast<core::Notation>(std::clamp(m_notation, 0, 3));
    return locale().format(notation, notation == core::Notation::Auto ? m_precision : m_decimals, m_grouping && !forEditing);
}

} // namespace calc::app
