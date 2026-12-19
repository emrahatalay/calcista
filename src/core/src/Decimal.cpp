#include "calc/core/Decimal.h"

#include "calc/core/CalcError.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <limits>

namespace calc::core {

namespace {

constexpr int kMaxParsedExponent = 100'000'000;

int floorDiv(int a, int b)
{
    const int q = a / b;
    return (a % b != 0 && (a < 0) != (b < 0)) ? q - 1 : q;
}

bool isDigit(char c)
{
    return c >= '0' && c <= '9';
}

} // namespace

Decimal::Decimal(long long value)
{
    if (value == 0)
        return;
    auto magnitude = value < 0 ? 0ULL - static_cast<unsigned long long>(value)
                               : static_cast<unsigned long long>(value);
    std::array<std::uint32_t, 3> raw{};
    for (int i = 2; i >= 0; --i) {
        raw[static_cast<std::size_t>(i)] = static_cast<std::uint32_t>(magnitude % kBase);
        magnitude /= kBase;
    }
    *this = fromRaw(value < 0, raw.data(), 3, 2);
}

Decimal Decimal::fromRaw(bool negative, const std::uint32_t *raw, int count, int exponent)
{
    int first = 0;
    while (first < count && raw[first] == 0)
        ++first;
    Decimal result;
    if (first == count)
        return result;

    result.m_negative = negative;
    result.m_exponent = exponent - first;
    for (int i = 0; i < kLimbs && first + i < count; ++i)
        result.m_limbs[static_cast<std::size_t>(i)] = raw[first + i];

    if (first + kLimbs < count && raw[first + kLimbs] >= kBase / 2) {
        int i = kLimbs - 1;
        while (i >= 0 && ++result.m_limbs[static_cast<std::size_t>(i)] == kBase)
            result.m_limbs[static_cast<std::size_t>(i--)] = 0;
        if (i < 0) {
            result.m_limbs[0] = 1;
            ++result.m_exponent;
        }
    }
    return result;
}

Decimal Decimal::fromDigits(bool negative, std::string_view digits, int exponent)
{
    const int limbExponent = floorDiv(exponent, kLimbDigits);
    const int padding = kLimbDigits - 1 - (exponent - limbExponent * kLimbDigits);

    // Bir fazladan grup, son basamağın doğru yuvarlanması içindir.
    std::array<std::uint32_t, kLimbs + 1> raw{};
    for (int i = 0; i < static_cast<int>(raw.size()) * kLimbDigits; ++i) {
        const int source = i - padding;
        const bool inside = source >= 0 && source < static_cast<int>(digits.size());
        const auto digit = inside ? static_cast<std::uint32_t>(digits[static_cast<std::size_t>(source)] - '0') : 0U;
        auto &limb = raw[static_cast<std::size_t>(i / kLimbDigits)];
        limb = limb * 10 + digit;
    }
    return fromRaw(negative, raw.data(), static_cast<int>(raw.size()), limbExponent);
}

std::optional<Decimal> Decimal::parse(std::string_view text)
{
    bool negative = false;
    std::size_t i = 0;
    if (i < text.size() && (text[i] == '-' || text[i] == '+'))
        negative = text[i++] == '-';

    std::string digits;
    int exponent = -1; // ilk anlamlı basamağın üssü
    bool anyDigit = false;
    bool afterPoint = false;
    for (; i < text.size(); ++i) {
        const char c = text[i];
        if (c == '.') {
            if (afterPoint)
                return std::nullopt;
            afterPoint = true;
        } else if (isDigit(c)) {
            anyDigit = true;
            if (digits.empty() && c == '0') {
                if (afterPoint)
                    --exponent;
                continue;
            }
            digits += c;
            if (!afterPoint)
                ++exponent;
        } else {
            break;
        }
    }
    if (!anyDigit)
        return std::nullopt;

    if (i < text.size()) {
        if (text[i++] != 'E')
            return std::nullopt;
        bool negativeExponent = false;
        if (i < text.size() && (text[i] == '-' || text[i] == '+'))
            negativeExponent = text[i++] == '-';
        if (i == text.size())
            return std::nullopt;
        int parsed = 0;
        for (; i < text.size(); ++i) {
            if (!isDigit(text[i]))
                return std::nullopt;
            parsed = std::min(parsed * 10 + (text[i] - '0'), kMaxParsedExponent);
        }
        exponent += negativeExponent ? -parsed : parsed;
    }
    return digits.empty() ? Decimal{} : fromDigits(negative, digits, exponent);
}

Decimal Decimal::fromDouble(double value)
{
    if (value == 0.0 || !std::isfinite(value))
        return {};
    double magnitude = std::fabs(value);
    const int exponent = static_cast<int>(std::floor(std::log10(magnitude) / kLimbDigits));
    magnitude /= std::pow(static_cast<double>(kBase), exponent);

    std::array<std::uint32_t, 5> raw{}; // raw[0] taşma için
    for (std::size_t i = 1; i < raw.size(); ++i) {
        const double whole = std::floor(magnitude);
        const auto limb = static_cast<std::uint64_t>(whole);
        raw[i - 1] += static_cast<std::uint32_t>(limb / kBase);
        raw[i] = static_cast<std::uint32_t>(limb % kBase);
        magnitude = (magnitude - whole) * kBase;
    }
    return fromRaw(value < 0, raw.data(), static_cast<int>(raw.size()), exponent + 1).roundedTo(15);
}

double Decimal::toDouble() const
{
    if (isZero())
        return 0.0;
    double mantissa = 0.0;
    for (int i = 3; i >= 0; --i)
        mantissa = mantissa / kBase + m_limbs[static_cast<std::size_t>(i)];
    const double result = mantissa * std::pow(10.0, static_cast<double>(m_exponent) * kLimbDigits);
    return m_negative ? -result : result;
}

std::optional<std::int64_t> Decimal::toInt64() const
{
    static const Decimal kMax(std::numeric_limits<std::int64_t>::max());
    if (!isInteger() || abs() > kMax)
        return std::nullopt;
    std::int64_t result = 0;
    for (int i = 0; i <= m_exponent; ++i)
        result = result * kBase + m_limbs[static_cast<std::size_t>(i)];
    return m_negative ? -result : result;
}

std::string Decimal::toString() const
{
    const Digits d = toDigits(kLimbs * kLimbDigits);
    std::string text = m_negative ? "-" : "";
    text += d.digits.front();
    if (d.digits.size() > 1)
        text.append(".").append(d.digits, 1);
    if (d.exponent != 0)
        text += "E" + std::to_string(d.exponent);
    return text;
}

bool Decimal::isInteger() const
{
    for (int i = std::max(0, m_exponent + 1); i < kLimbs; ++i) {
        if (m_limbs[static_cast<std::size_t>(i)] != 0)
            return false;
    }
    return true;
}

bool Decimal::isOdd() const
{
    return isInteger() && m_exponent >= 0 && m_exponent < kLimbs
        && m_limbs[static_cast<std::size_t>(m_exponent)] % 2 == 1;
}

int Decimal::exponent10() const
{
    if (isZero())
        return 0;
    int digits = 0;
    for (std::uint32_t limb = m_limbs[0]; limb >= 10; limb /= 10)
        ++digits;
    return m_exponent * kLimbDigits + digits;
}

Decimal::Digits Decimal::toDigits(int significant) const
{
    if (isZero())
        return {"0", 0};
    std::string all;
    all.reserve(kLimbs * kLimbDigits);
    for (const std::uint32_t limb : m_limbs) {
        const std::string part = std::to_string(limb);
        all.append(static_cast<std::size_t>(kLimbDigits) - part.size(), '0').append(part);
    }
    all.erase(0, all.find_first_not_of('0'));

    Digits result{std::move(all), exponent10()};
    const auto wanted = static_cast<std::size_t>(std::max(significant, 1));
    if (result.digits.size() > wanted) {
        const bool roundUp = result.digits[wanted] >= '5';
        result.digits.resize(wanted);
        if (roundUp) {
            auto i = wanted;
            while (i > 0 && result.digits[i - 1] == '9')
                result.digits[--i] = '0';
            if (i > 0) {
                ++result.digits[i - 1];
            } else {
                result.digits.insert(0, "1");
                ++result.exponent;
            }
        }
    }
    result.digits.erase(result.digits.find_last_not_of('0') + 1);
    return result;
}

Decimal Decimal::roundedTo(int significant) const
{
    if (isZero())
        return *this;
    const Digits d = toDigits(significant);
    return fromDigits(m_negative, d.digits, d.exponent);
}

Decimal Decimal::scaled10(int power) const
{
    if (isZero())
        return *this;
    if (power % kLimbDigits == 0) {
        Decimal result = *this;
        result.m_exponent += power / kLimbDigits;
        return result;
    }
    const Digits d = toDigits(kLimbs * kLimbDigits);
    return fromDigits(m_negative, d.digits, d.exponent + power);
}

Decimal Decimal::abs() const
{
    Decimal result = *this;
    result.m_negative = false;
    return result;
}

Decimal Decimal::trunc() const
{
    if (m_exponent < 0)
        return {};
    Decimal result = *this;
    for (int i = m_exponent + 1; i < kLimbs; ++i)
        result.m_limbs[static_cast<std::size_t>(i)] = 0;
    return result;
}

Decimal Decimal::floor() const
{
    const Decimal t = trunc();
    return (m_negative && t != *this) ? t - 1 : t;
}

Decimal Decimal::ceil() const
{
    const Decimal t = trunc();
    return (!m_negative && t != *this) ? t + 1 : t;
}

Decimal Decimal::round() const
{
    static const Decimal kHalf = fromDigits(false, "5", -1);
    return m_negative ? (*this - kHalf).trunc() : (*this + kHalf).trunc();
}

Decimal Decimal::operator-() const
{
    Decimal result = *this;
    result.m_negative = !m_negative && !isZero();
    return result;
}

int Decimal::compareMagnitude(const Decimal &a, const Decimal &b)
{
    if (a.isZero() || b.isZero())
        return static_cast<int>(!a.isZero()) - static_cast<int>(!b.isZero());
    if (a.m_exponent != b.m_exponent)
        return a.m_exponent < b.m_exponent ? -1 : 1;
    for (std::size_t i = 0; i < a.m_limbs.size(); ++i) {
        if (a.m_limbs[i] != b.m_limbs[i])
            return a.m_limbs[i] < b.m_limbs[i] ? -1 : 1;
    }
    return 0;
}

std::strong_ordering operator<=>(const Decimal &a, const Decimal &b)
{
    if (a.m_negative != b.m_negative)
        return a.m_negative ? std::strong_ordering::less : std::strong_ordering::greater;
    const int magnitude = Decimal::compareMagnitude(a, b);
    return (a.m_negative ? -magnitude : magnitude) <=> 0;
}

// |a| >= |b| varsayılır.
Decimal Decimal::addMagnitude(const Decimal &a, const Decimal &b, bool negative)
{
    const int shift = a.m_exponent - b.m_exponent;
    std::array<std::uint32_t, 2 * kLimbs + 2> raw{};
    std::copy(a.m_limbs.begin(), a.m_limbs.end(), raw.begin() + 1);
    if (!b.isZero() && shift <= kLimbs + 1) {
        std::uint32_t carry = 0;
        for (int i = kLimbs - 1; i >= 0 || carry != 0; --i) {
            auto &slot = raw[static_cast<std::size_t>(1 + shift + i)];
            const std::uint32_t sum = slot + (i >= 0 ? b.m_limbs[static_cast<std::size_t>(i)] : 0U) + carry;
            carry = sum >= kBase ? 1U : 0U;
            slot = sum - carry * kBase;
        }
    }
    return fromRaw(negative, raw.data(), static_cast<int>(raw.size()), a.m_exponent + 1);
}

// |a| > |b| varsayılır.
Decimal Decimal::subMagnitude(const Decimal &a, const Decimal &b, bool negative)
{
    const int shift = a.m_exponent - b.m_exponent;
    std::array<std::uint32_t, 2 * kLimbs + 2> raw{};
    std::copy(a.m_limbs.begin(), a.m_limbs.end(), raw.begin() + 1);
    if (!b.isZero() && shift <= kLimbs + 1) {
        std::uint32_t borrow = 0;
        for (int i = kLimbs - 1; i >= 0 || borrow != 0; --i) {
            auto &slot = raw[static_cast<std::size_t>(1 + shift + i)];
            const std::uint32_t take = (i >= 0 ? b.m_limbs[static_cast<std::size_t>(i)] : 0U) + borrow;
            borrow = slot < take ? 1U : 0U;
            slot = slot + borrow * kBase - take;
        }
    }
    return fromRaw(negative, raw.data(), static_cast<int>(raw.size()), a.m_exponent + 1);
}

Decimal operator+(const Decimal &a, const Decimal &b)
{
    const int order = Decimal::compareMagnitude(a, b);
    if (a.m_negative == b.m_negative) {
        return order >= 0 ? Decimal::addMagnitude(a, b, a.m_negative)
                          : Decimal::addMagnitude(b, a, a.m_negative);
    }
    if (order == 0)
        return {};
    return order > 0 ? Decimal::subMagnitude(a, b, a.m_negative)
                     : Decimal::subMagnitude(b, a, b.m_negative);
}

Decimal operator-(const Decimal &a, const Decimal &b)
{
    return a + (-b);
}

Decimal operator*(const Decimal &a, const Decimal &b)
{
    if (a.isZero() || b.isZero())
        return {};
    constexpr int n = Decimal::kLimbs;
    std::array<std::uint32_t, 2 * n> raw{};
    std::uint64_t carry = 0;
    for (int column = 2 * n - 2; column >= 0; --column) {
        // En çok 9 çarpım (< 10^18) ve elde: 64 bite sığar.
        std::uint64_t sum = carry;
        for (int i = std::max(0, column - n + 1); i <= std::min(column, n - 1); ++i) {
            sum += static_cast<std::uint64_t>(a.m_limbs[static_cast<std::size_t>(i)])
                * b.m_limbs[static_cast<std::size_t>(column - i)];
        }
        raw[static_cast<std::size_t>(column + 1)] = static_cast<std::uint32_t>(sum % Decimal::kBase);
        carry = sum / Decimal::kBase;
    }
    raw[0] = static_cast<std::uint32_t>(carry);
    return Decimal::fromRaw(a.m_negative != b.m_negative, raw.data(), 2 * n, a.m_exponent + b.m_exponent + 1);
}

Decimal Decimal::dividedBySmall(std::uint32_t divisor) const
{
    if (divisor == 0)
        throw CalcError(ErrorCode::DivisionByZero);
    std::array<std::uint32_t, kLimbs + 2> raw{};
    std::uint64_t remainder = 0;
    for (std::size_t i = 0; i < raw.size(); ++i) {
        const std::uint64_t current = remainder * kBase + (i < m_limbs.size() ? m_limbs[i] : 0U);
        raw[i] = static_cast<std::uint32_t>(current / divisor);
        remainder = current % divisor;
    }
    return fromRaw(m_negative, raw.data(), static_cast<int>(raw.size()), m_exponent);
}

// Knuth, TAOCP cilt 2, Algoritma D (taban 10^9).
Decimal operator/(const Decimal &a, const Decimal &b)
{
    if (b.isZero())
        throw CalcError(ErrorCode::DivisionByZero);
    if (a.isZero())
        return {};

    constexpr std::uint64_t base = Decimal::kBase;
    constexpr int limbs = Decimal::kLimbs;
    const bool negative = a.m_negative != b.m_negative;

    int n = limbs;
    while (b.m_limbs[static_cast<std::size_t>(n - 1)] == 0)
        --n;
    if (n == 1) {
        Decimal result = a.dividedBySmall(b.m_limbs[0]);
        result.m_negative = negative;
        result.m_exponent -= b.m_exponent;
        return result;
    }

    constexpr int quotientLimbs = limbs + 2;
    std::array<std::uint64_t, 2 * limbs + 3> u{};
    std::array<std::uint64_t, limbs> v{};
    const std::uint64_t scale = base / (b.m_limbs[0] + 1ULL);

    std::uint64_t carry = 0;
    for (int i = limbs - 1; i >= 0; --i) {
        const auto index = static_cast<std::size_t>(i);
        const std::uint64_t t = a.m_limbs[index] * scale + carry;
        u[index + 1] = t % base;
        carry = t / base;
    }
    u[0] = carry;
    carry = 0;
    for (int i = n - 1; i >= 0; --i) {
        const auto index = static_cast<std::size_t>(i);
        const std::uint64_t t = b.m_limbs[index] * scale + carry;
        v[index] = t % base;
        carry = t / base;
    }

    std::array<std::uint32_t, quotientLimbs> quotient{};
    for (std::size_t j = 0; j < quotient.size(); ++j) {
        const std::uint64_t numerator = u[j] * base + u[j + 1];
        std::uint64_t digit = numerator / v[0];
        std::uint64_t rest = numerator % v[0];
        while (digit >= base || digit * v[1] > rest * base + u[j + 2]) {
            --digit;
            rest += v[0];
            if (rest >= base)
                break;
        }

        std::uint64_t borrow = 0;
        for (int i = n - 1; i >= 0; --i) {
            const auto index = static_cast<std::size_t>(i);
            const std::uint64_t product = digit * v[index] + borrow;
            auto &slot = u[j + index + 1];
            const std::uint64_t low = product % base;
            borrow = product / base;
            if (slot < low) {
                slot += base;
                ++borrow;
            }
            slot -= low;
        }
        if (u[j] < borrow) {
            --digit;
            std::uint64_t addCarry = 0;
            for (int i = n - 1; i >= 0; --i) {
                const auto index = static_cast<std::size_t>(i);
                const std::uint64_t sum = u[j + index + 1] + v[index] + addCarry;
                addCarry = sum / base;
                u[j + index + 1] = sum % base;
            }
        }
        u[j] = 0;
        quotient[j] = static_cast<std::uint32_t>(digit);
    }
    return Decimal::fromRaw(negative, quotient.data(), quotientLimbs, a.m_exponent - b.m_exponent);
}

} // namespace calc::core
