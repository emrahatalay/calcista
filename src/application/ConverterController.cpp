#include "ConverterController.h"

#include "AppSettings.h"

#include <calc/core/CalcError.h>
#include <calc/core/Evaluator.h>
#include <calc/core/NumberFormatter.h>
#include <calc/core/Parser.h>
#include <calc/core/UnitConverter.h>

#include <QCoreApplication>
#include <QHash>

#include <algorithm>

namespace calc::app {

namespace {

const QHash<QString, const char *> &displayNames()
{
    static const QHash<QString, const char *> names{
        {QStringLiteral("length"), QT_TRANSLATE_NOOP("Units", "Length")},
        {QStringLiteral("mass"), QT_TRANSLATE_NOOP("Units", "Mass")},
        {QStringLiteral("temperature"), QT_TRANSLATE_NOOP("Units", "Temperature")},
        {QStringLiteral("area"), QT_TRANSLATE_NOOP("Units", "Area")},
        {QStringLiteral("volume"), QT_TRANSLATE_NOOP("Units", "Volume")},
        {QStringLiteral("speed"), QT_TRANSLATE_NOOP("Units", "Speed")},
        {QStringLiteral("time"), QT_TRANSLATE_NOOP("Units", "Time")},
        {QStringLiteral("data"), QT_TRANSLATE_NOOP("Units", "Data")},
        {QStringLiteral("energy"), QT_TRANSLATE_NOOP("Units", "Energy")},
        {QStringLiteral("power"), QT_TRANSLATE_NOOP("Units", "Power")},
        {QStringLiteral("pressure"), QT_TRANSLATE_NOOP("Units", "Pressure")},
        {QStringLiteral("angle"), QT_TRANSLATE_NOOP("Units", "Angle")},
        {QStringLiteral("millimeter"), QT_TRANSLATE_NOOP("Units", "Millimeter")},
        {QStringLiteral("centimeter"), QT_TRANSLATE_NOOP("Units", "Centimeter")},
        {QStringLiteral("meter"), QT_TRANSLATE_NOOP("Units", "Meter")},
        {QStringLiteral("kilometer"), QT_TRANSLATE_NOOP("Units", "Kilometer")},
        {QStringLiteral("micrometer"), QT_TRANSLATE_NOOP("Units", "Micrometer")},
        {QStringLiteral("nanometer"), QT_TRANSLATE_NOOP("Units", "Nanometer")},
        {QStringLiteral("inch"), QT_TRANSLATE_NOOP("Units", "Inch")},
        {QStringLiteral("foot"), QT_TRANSLATE_NOOP("Units", "Foot")},
        {QStringLiteral("yard"), QT_TRANSLATE_NOOP("Units", "Yard")},
        {QStringLiteral("mile"), QT_TRANSLATE_NOOP("Units", "Mile")},
        {QStringLiteral("nautical-mile"), QT_TRANSLATE_NOOP("Units", "Nautical mile")},
        {QStringLiteral("light-year"), QT_TRANSLATE_NOOP("Units", "Light-year")},
        {QStringLiteral("milligram"), QT_TRANSLATE_NOOP("Units", "Milligram")},
        {QStringLiteral("gram"), QT_TRANSLATE_NOOP("Units", "Gram")},
        {QStringLiteral("kilogram"), QT_TRANSLATE_NOOP("Units", "Kilogram")},
        {QStringLiteral("tonne"), QT_TRANSLATE_NOOP("Units", "Tonne")},
        {QStringLiteral("ounce"), QT_TRANSLATE_NOOP("Units", "Ounce")},
        {QStringLiteral("pound"), QT_TRANSLATE_NOOP("Units", "Pound")},
        {QStringLiteral("stone"), QT_TRANSLATE_NOOP("Units", "Stone")},
        {QStringLiteral("carat"), QT_TRANSLATE_NOOP("Units", "Carat")},
        {QStringLiteral("celsius"), QT_TRANSLATE_NOOP("Units", "Celsius")},
        {QStringLiteral("fahrenheit"), QT_TRANSLATE_NOOP("Units", "Fahrenheit")},
        {QStringLiteral("kelvin"), QT_TRANSLATE_NOOP("Units", "Kelvin")},
        {QStringLiteral("square-centimeter"), QT_TRANSLATE_NOOP("Units", "Square centimeter")},
        {QStringLiteral("square-meter"), QT_TRANSLATE_NOOP("Units", "Square meter")},
        {QStringLiteral("decare"), QT_TRANSLATE_NOOP("Units", "Decare")},
        {QStringLiteral("hectare"), QT_TRANSLATE_NOOP("Units", "Hectare")},
        {QStringLiteral("square-kilometer"), QT_TRANSLATE_NOOP("Units", "Square kilometer")},
        {QStringLiteral("square-inch"), QT_TRANSLATE_NOOP("Units", "Square inch")},
        {QStringLiteral("square-foot"), QT_TRANSLATE_NOOP("Units", "Square foot")},
        {QStringLiteral("acre"), QT_TRANSLATE_NOOP("Units", "Acre")},
        {QStringLiteral("square-mile"), QT_TRANSLATE_NOOP("Units", "Square mile")},
        {QStringLiteral("milliliter"), QT_TRANSLATE_NOOP("Units", "Milliliter")},
        {QStringLiteral("centiliter"), QT_TRANSLATE_NOOP("Units", "Centiliter")},
        {QStringLiteral("liter"), QT_TRANSLATE_NOOP("Units", "Liter")},
        {QStringLiteral("cubic-meter"), QT_TRANSLATE_NOOP("Units", "Cubic meter")},
        {QStringLiteral("teaspoon-us"), QT_TRANSLATE_NOOP("Units", "Teaspoon (US)")},
        {QStringLiteral("tablespoon-us"), QT_TRANSLATE_NOOP("Units", "Tablespoon (US)")},
        {QStringLiteral("cup-us"), QT_TRANSLATE_NOOP("Units", "Cup (US)")},
        {QStringLiteral("pint-us"), QT_TRANSLATE_NOOP("Units", "Pint (US)")},
        {QStringLiteral("gallon-us"), QT_TRANSLATE_NOOP("Units", "Gallon (US)")},
        {QStringLiteral("gallon-uk"), QT_TRANSLATE_NOOP("Units", "Gallon (UK)")},
        {QStringLiteral("meter-per-second"), QT_TRANSLATE_NOOP("Units", "Meters per second")},
        {QStringLiteral("kilometer-per-hour"), QT_TRANSLATE_NOOP("Units", "Kilometers per hour")},
        {QStringLiteral("mile-per-hour"), QT_TRANSLATE_NOOP("Units", "Miles per hour")},
        {QStringLiteral("knot"), QT_TRANSLATE_NOOP("Units", "Knot")},
        {QStringLiteral("foot-per-second"), QT_TRANSLATE_NOOP("Units", "Feet per second")},
        {QStringLiteral("millisecond"), QT_TRANSLATE_NOOP("Units", "Millisecond")},
        {QStringLiteral("second"), QT_TRANSLATE_NOOP("Units", "Second")},
        {QStringLiteral("minute"), QT_TRANSLATE_NOOP("Units", "Minute")},
        {QStringLiteral("hour"), QT_TRANSLATE_NOOP("Units", "Hour")},
        {QStringLiteral("day"), QT_TRANSLATE_NOOP("Units", "Day")},
        {QStringLiteral("week"), QT_TRANSLATE_NOOP("Units", "Week")},
        {QStringLiteral("year"), QT_TRANSLATE_NOOP("Units", "Year (365.25 days)")},
        {QStringLiteral("bit"), QT_TRANSLATE_NOOP("Units", "Bit")},
        {QStringLiteral("byte"), QT_TRANSLATE_NOOP("Units", "Byte")},
        {QStringLiteral("kilobyte"), QT_TRANSLATE_NOOP("Units", "Kilobyte")},
        {QStringLiteral("megabyte"), QT_TRANSLATE_NOOP("Units", "Megabyte")},
        {QStringLiteral("gigabyte"), QT_TRANSLATE_NOOP("Units", "Gigabyte")},
        {QStringLiteral("terabyte"), QT_TRANSLATE_NOOP("Units", "Terabyte")},
        {QStringLiteral("kibibyte"), QT_TRANSLATE_NOOP("Units", "Kibibyte")},
        {QStringLiteral("mebibyte"), QT_TRANSLATE_NOOP("Units", "Mebibyte")},
        {QStringLiteral("gibibyte"), QT_TRANSLATE_NOOP("Units", "Gibibyte")},
        {QStringLiteral("tebibyte"), QT_TRANSLATE_NOOP("Units", "Tebibyte")},
        {QStringLiteral("joule"), QT_TRANSLATE_NOOP("Units", "Joule")},
        {QStringLiteral("kilojoule"), QT_TRANSLATE_NOOP("Units", "Kilojoule")},
        {QStringLiteral("calorie"), QT_TRANSLATE_NOOP("Units", "Calorie")},
        {QStringLiteral("kilocalorie"), QT_TRANSLATE_NOOP("Units", "Kilocalorie")},
        {QStringLiteral("watt-hour"), QT_TRANSLATE_NOOP("Units", "Watt-hour")},
        {QStringLiteral("kilowatt-hour"), QT_TRANSLATE_NOOP("Units", "Kilowatt-hour")},
        {QStringLiteral("electronvolt"), QT_TRANSLATE_NOOP("Units", "Electronvolt")},
        {QStringLiteral("btu"), QT_TRANSLATE_NOOP("Units", "British thermal unit")},
        {QStringLiteral("watt"), QT_TRANSLATE_NOOP("Units", "Watt")},
        {QStringLiteral("kilowatt"), QT_TRANSLATE_NOOP("Units", "Kilowatt")},
        {QStringLiteral("megawatt"), QT_TRANSLATE_NOOP("Units", "Megawatt")},
        {QStringLiteral("metric-horsepower"), QT_TRANSLATE_NOOP("Units", "Metric horsepower")},
        {QStringLiteral("mechanical-horsepower"), QT_TRANSLATE_NOOP("Units", "Mechanical horsepower")},
        {QStringLiteral("pascal"), QT_TRANSLATE_NOOP("Units", "Pascal")},
        {QStringLiteral("kilopascal"), QT_TRANSLATE_NOOP("Units", "Kilopascal")},
        {QStringLiteral("bar"), QT_TRANSLATE_NOOP("Units", "Bar")},
        {QStringLiteral("atmosphere"), QT_TRANSLATE_NOOP("Units", "Atmosphere")},
        {QStringLiteral("psi"), QT_TRANSLATE_NOOP("Units", "Pound per square inch")},
        {QStringLiteral("mmhg"), QT_TRANSLATE_NOOP("Units", "Millimeter of mercury")},
        {QStringLiteral("degree"), QT_TRANSLATE_NOOP("Units", "Degree")},
        {QStringLiteral("radian"), QT_TRANSLATE_NOOP("Units", "Radian")},
        {QStringLiteral("gradian"), QT_TRANSLATE_NOOP("Units", "Gradian")},
        {QStringLiteral("arcminute"), QT_TRANSLATE_NOOP("Units", "Arcminute")},
        {QStringLiteral("arcsecond"), QT_TRANSLATE_NOOP("Units", "Arcsecond")},
    };
    return names;
}

QString displayName(std::string_view id)
{
    const auto key = QString::fromUtf8(id.data(), static_cast<qsizetype>(id.size()));
    const char *name = displayNames().value(key, nullptr);
    return name ? QCoreApplication::translate("Units", name) : key;
}

const core::UnitCategory &categoryAt(int index)
{
    const auto &all = core::unitCategories();
    return all.at(static_cast<std::size_t>(std::clamp(index, 0, static_cast<int>(all.size()) - 1)));
}

QString symbolOf(const core::Unit &unit)
{
    return QString::fromUtf8(unit.symbol.data(), static_cast<qsizetype>(unit.symbol.size()));
}

} // namespace

ConverterController::ConverterController(AppSettings &settings, QObject *parent)
    : QObject(parent), m_settings(settings)
{
    connect(&settings, &AppSettings::changed, this, &ConverterController::recompute);
    m_from = categoryAt(m_category).defaultFrom;
    m_to = categoryAt(m_category).defaultTo;
    recompute();
}

QStringList ConverterController::categories() const
{
    QStringList result;
    for (const auto &category : core::unitCategories())
        result << displayName(category.id);
    return result;
}

void ConverterController::setCategory(int category)
{
    if (category == m_category || category < 0 || category >= static_cast<int>(core::unitCategories().size()))
        return;
    m_category = category;
    m_from = categoryAt(category).defaultFrom;
    m_to = categoryAt(category).defaultTo;
    emit categoryChanged();
    recompute();
}

QStringList ConverterController::units() const
{
    QStringList result;
    for (const auto &unit : categoryAt(m_category).units)
        result << displayName(unit.id);
    return result;
}

void ConverterController::setFromUnit(int unit)
{
    if (unit != m_from && unit >= 0 && unit < static_cast<int>(categoryAt(m_category).units.size())) {
        m_from = unit;
        recompute();
    }
}

void ConverterController::setToUnit(int unit)
{
    if (unit != m_to && unit >= 0 && unit < static_cast<int>(categoryAt(m_category).units.size())) {
        m_to = unit;
        recompute();
    }
}

void ConverterController::setInput(const QString &input)
{
    if (input != m_input) {
        m_input = input;
        recompute();
    }
}

QString ConverterController::fromSymbol() const
{
    return symbolOf(categoryAt(m_category).units.at(static_cast<std::size_t>(m_from)));
}

QString ConverterController::toSymbol() const
{
    return symbolOf(categoryAt(m_category).units.at(static_cast<std::size_t>(m_to)));
}

void ConverterController::swap()
{
    m_input = m_output.isEmpty() ? m_input : m_output.remove(m_settings.locale().groupSeparator());
    std::swap(m_from, m_to);
    recompute();
}

void ConverterController::recompute()
{
    const auto &units = categoryAt(m_category).units;
    const auto &from = units.at(static_cast<std::size_t>(m_from));
    const auto &to = units.at(static_cast<std::size_t>(m_to));
    const core::NumberFormat format = m_settings.numberFormat();

    const auto text = [&format](const core::Decimal &value) {
        return QString::fromStdString(core::format(value, format));
    };

    m_output.clear();
    try {
        const QString canonical = m_settings.locale().toCanonical(m_input.trimmed());
        if (!canonical.isEmpty()) {
            const core::Statement statement = core::parse(canonical.toStdString());
            const core::Decimal value = core::evaluate(*statement.root, {});
            m_output = text(core::convert(value, from, to));
        }
    } catch (const core::CalcError &) {
        // Yazım sürerken çıktı boş bırakılır.
    }
    m_formula = QStringLiteral("1 %1 = %2 %3").arg(symbolOf(from), text(core::convert(1, from, to)), symbolOf(to));
    emit resultChanged();
}

} // namespace calc::app
