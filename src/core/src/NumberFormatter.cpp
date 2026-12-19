#include "calc/core/NumberFormatter.h"

#include <algorithm>

namespace calc::core {

namespace {

constexpr int kSmallestPlainExponent = -7;

std::string groupDigits(const std::string &integer, char separator)
{
    if (separator == '\0')
        return integer;
    std::string result;
    for (std::size_t i = 0; i < integer.size(); ++i) {
        if (i > 0 && (integer.size() - i) % 3 == 0)
            result += separator;
        result += integer[i];
    }
    return result;
}

/// minimumFraction: sondaki sıfırlarla doldurulacak basamak sayısı.
std::string plain(const Decimal::Digits &d, int minimumFraction, const NumberFormat &format)
{
    std::string integer = "0";
    std::string fraction;
    if (d.exponent >= 0) {
        const auto integerLength = static_cast<std::size_t>(d.exponent) + 1;
        integer = d.digits.substr(0, integerLength);
        integer.append(integerLength - integer.size(), '0');
        if (d.digits.size() > integerLength)
            fraction = d.digits.substr(integerLength);
    } else {
        fraction.assign(static_cast<std::size_t>(-d.exponent - 1), '0');
        fraction += d.digits;
    }
    if (fraction.size() < static_cast<std::size_t>(minimumFraction))
        fraction.append(static_cast<std::size_t>(minimumFraction) - fraction.size(), '0');

    std::string text = groupDigits(integer, format.groupSeparator);
    if (!fraction.empty())
        text.append(1, format.decimalSeparator).append(fraction);
    return text;
}

std::string exponential(const Decimal &value, int step, int significant, int fractionDigits,
                        const NumberFormat &format)
{
    Decimal::Digits d = value.toDigits(significant);
    int shift = 0;
    if (step > 1)
        shift = ((d.exponent % step) + step) % step;
    const int exponent = d.exponent - shift;
    d.exponent = shift;
    return plain(d, fractionDigits, format) + "E" + std::to_string(exponent);
}

std::string fixed(const Decimal &value, const NumberFormat &format)
{
    const Decimal rounded = value.scaled10(format.precision).round().scaled10(-format.precision);
    if (rounded.isZero())
        return plain({"0", 0}, format.precision, format);
    return plain(rounded.toDigits(rounded.exponent10() + 1 + format.precision), format.precision, format);
}

} // namespace

std::string format(const Decimal &value, const NumberFormat &format)
{
    const Decimal magnitude = value.abs();
    const int exponent = magnitude.exponent10();
    // Çok büyük sayılar sabit gösterimde okunamaz hale gelir.
    const bool tooLargeForFixed = exponent > 40;

    std::string text;
    switch (format.notation) {
    case Notation::Fixed:
        text = tooLargeForFixed ? exponential(magnitude, 1, format.precision + 1, format.precision, format)
                                : fixed(magnitude, format);
        break;
    case Notation::Scientific:
        text = exponential(magnitude, 1, format.precision + 1, format.precision, format);
        break;
    case Notation::Engineering: {
        const int shift = ((exponent % 3) + 3) % 3;
        text = exponential(magnitude, 3, format.precision + 1 + shift, format.precision, format);
        break;
    }
    case Notation::Auto: {
        const Decimal::Digits d = magnitude.toDigits(format.precision);
        text = (d.exponent >= format.precision || d.exponent < kSmallestPlainExponent)
            ? exponential(magnitude, 1, format.precision, 0, format)
            : plain(d, 0, format);
        break;
    }
    }
    const bool isNegativeText = value.isNegative() && text.find_first_of("123456789") != std::string::npos;
    return isNegativeText ? "−" + text : text;
}

} // namespace calc::core
