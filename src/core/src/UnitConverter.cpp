#include "calc/core/UnitConverter.h"

#include "calc/core/MathFunctions.h"

namespace calc::core {

namespace {

Decimal number(std::string_view text)
{
    return Decimal::parse(text).value_or(Decimal{});
}

Unit unit(std::string_view id, std::string_view symbol, std::string_view factor)
{
    return {id, symbol, number(factor), {}};
}

std::vector<UnitCategory> build()
{
    const Decimal degree = math::pi() / 180;
    const Decimal fahrenheit = Decimal(5) / 9;
    return {
        {"length",
         {unit("millimeter", "mm", "0.001"), unit("centimeter", "cm", "0.01"), unit("meter", "m", "1"),
          unit("kilometer", "km", "1000"), unit("micrometer", "µm", "0.000001"),
          unit("nanometer", "nm", "0.000000001"), unit("inch", "in", "0.0254"), unit("foot", "ft", "0.3048"),
          unit("yard", "yd", "0.9144"), unit("mile", "mi", "1609.344"),
          unit("nautical-mile", "nmi", "1852"), unit("light-year", "ly", "9460730472580800")}, 2, 7},
        {"mass",
         {unit("milligram", "mg", "0.000001"), unit("gram", "g", "0.001"), unit("kilogram", "kg", "1"),
          unit("tonne", "t", "1000"), unit("ounce", "oz", "0.028349523125"),
          unit("pound", "lb", "0.45359237"), unit("stone", "st", "6.35029318"),
          unit("carat", "ct", "0.0002")}, 2, 5},
        {"temperature",
         {{"celsius", "°C", 1, number("273.15")},
          {"fahrenheit", "°F", fahrenheit, number("459.67") * fahrenheit},
          {"kelvin", "K", 1, {}}}, 0, 1},
        {"area",
         {unit("square-centimeter", "cm²", "0.0001"), unit("square-meter", "m²", "1"),
          unit("decare", "da", "1000"), unit("hectare", "ha", "10000"),
          unit("square-kilometer", "km²", "1000000"), unit("square-inch", "in²", "0.00064516"),
          unit("square-foot", "ft²", "0.09290304"), unit("acre", "ac", "4046.8564224"),
          unit("square-mile", "mi²", "2589988.110336")}, 1, 6},
        {"volume",
         {unit("milliliter", "mL", "0.001"), unit("centiliter", "cL", "0.01"), unit("liter", "L", "1"),
          unit("cubic-meter", "m³", "1000"), unit("teaspoon-us", "tsp", "0.00492892159375"),
          unit("tablespoon-us", "tbsp", "0.01478676478125"), unit("cup-us", "cup", "0.2365882365"),
          unit("pint-us", "pt", "0.473176473"), unit("gallon-us", "gal", "3.785411784"),
          unit("gallon-uk", "gal UK", "4.54609")}, 2, 8},
        {"speed",
         {unit("meter-per-second", "m/s", "1"),
          {"kilometer-per-hour", "km/h", Decimal(10) / 36, {}},
          unit("mile-per-hour", "mph", "0.44704"), {"knot", "kn", Decimal(1852) / 3600, {}},
          unit("foot-per-second", "ft/s", "0.3048")}, 1, 2},
        {"time",
         {unit("millisecond", "ms", "0.001"), unit("second", "s", "1"), unit("minute", "min", "60"),
          unit("hour", "h", "3600"), unit("day", "d", "86400"), unit("week", "wk", "604800"),
          unit("year", "yr", "31557600")}, 3, 2},
        {"data",
         {unit("bit", "bit", "0.125"), unit("byte", "B", "1"), unit("kilobyte", "kB", "1000"),
          unit("megabyte", "MB", "1000000"), unit("gigabyte", "GB", "1000000000"),
          unit("terabyte", "TB", "1000000000000"), unit("kibibyte", "KiB", "1024"),
          unit("mebibyte", "MiB", "1048576"), unit("gibibyte", "GiB", "1073741824"),
          unit("tebibyte", "TiB", "1099511627776")}, 4, 3},
        {"energy",
         {unit("joule", "J", "1"), unit("kilojoule", "kJ", "1000"), unit("calorie", "cal", "4.184"),
          unit("kilocalorie", "kcal", "4184"), unit("watt-hour", "Wh", "3600"),
          unit("kilowatt-hour", "kWh", "3600000"), unit("electronvolt", "eV", "1.602176634E-19"),
          unit("btu", "BTU", "1055.05585262")}, 1, 3},
        {"power",
         {unit("watt", "W", "1"), unit("kilowatt", "kW", "1000"), unit("megawatt", "MW", "1000000"),
          unit("metric-horsepower", "PS", "735.49875"),
          unit("mechanical-horsepower", "hp", "745.69987158227022")}, 1, 3},
        {"pressure",
         {unit("pascal", "Pa", "1"), unit("kilopascal", "kPa", "1000"), unit("bar", "bar", "100000"),
          unit("atmosphere", "atm", "101325"), unit("psi", "psi", "6894.757293168361"),
          unit("mmhg", "mmHg", "133.322387415")}, 2, 4},
        {"angle",
         {{"degree", "°", degree, {}}, unit("radian", "rad", "1"), {"gradian", "grad", math::pi() / 200, {}},
          {"arcminute", "′", degree / 60, {}}, {"arcsecond", "″", degree / 3600, {}}}, 0, 1},
    };
}

} // namespace

const std::vector<UnitCategory> &unitCategories()
{
    static const std::vector<UnitCategory> categories = build();
    return categories;
}

Decimal convert(const Decimal &value, const Unit &from, const Unit &to)
{
    return math::add(value * from.factor + from.offset, -to.offset) / to.factor;
}

} // namespace calc::core
