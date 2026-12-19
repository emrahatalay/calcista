#include "calc/core/MathFunctions.h"

#include "calc/core/CalcError.h"

#include <array>
#include <cmath>
#include <utility>

namespace calc::core::math {

namespace {

/// Aşkın fonksiyon sonuçları bu duyarlığa yuvarlanır; böylece küp kök 27 tam 3 olur.
constexpr int kResultDigits = 60;
/// Bu kadar basamak sadeleşen toplamlar yuvarlama artığı sayılır.
constexpr int kCancellationDigits = 55;
constexpr int kSeriesCutoff = 78;
constexpr int kMaxExponent = 1'000'000;
constexpr std::int64_t kMaxFactorial = 100'000;

Decimal constant(std::string_view digits)
{
    return Decimal::fromDigits(false, digits, 0);
}

const Decimal &ln10()
{
    static const Decimal value =
        constant("2302585092994045684017991454684364207601101488628772976033327900967572609677352480235997205");
    return value;
}

const Decimal &half()
{
    static const Decimal value = Decimal::fromDigits(false, "5", -1);
    return value;
}

Decimal finish(const Decimal &x)
{
    return x.roundedTo(kResultDigits);
}

bool negligible(const Decimal &term, const Decimal &sum)
{
    return term.isZero() || term.exponent10() < sum.exponent10() - kSeriesCutoff;
}

/// Σ x^(start+2k)/(start+2k)!; işaret dönüşümlü ise sin/cos, değilse sinh/cosh.
Decimal oddEvenSeries(const Decimal &x, bool odd, bool alternating)
{
    const Decimal square = x * x;
    Decimal term = odd ? x : Decimal(1);
    Decimal sum = term;
    for (std::uint32_t n = odd ? 2 : 1;; n += 2) {
        term = (term * square).dividedBySmall(n * (n + 1));
        if (negligible(term, sum))
            return sum;
        if (alternating)
            term = -term;
        sum += term;
    }
}

Decimal expRaw(const Decimal &x)
{
    if (x.abs() > Decimal(3 * kMaxExponent)) {
        if (x.isNegative())
            return {};
        throw CalcError(ErrorCode::Overflow);
    }
    const Decimal tens = (x / ln10()).round();
    const Decimal reduced = (x - tens * ln10()).dividedBySmall(256);

    Decimal term(1);
    Decimal sum(1);
    for (std::uint32_t n = 1;; ++n) {
        term = (term * reduced).dividedBySmall(n);
        if (negligible(term, sum))
            break;
        sum += term;
    }
    for (int i = 0; i < 8; ++i)
        sum *= sum;
    return sum.scaled10(static_cast<int>(tens.toInt64().value_or(0)));
}

Decimal lnRaw(const Decimal &x)
{
    if (x.isZero() || x.isNegative())
        throw CalcError(ErrorCode::Domain);
    const bool nearOne = x > half() && x < Decimal(2);
    const int exponent = nearOne ? 0 : x.exponent10();
    const Decimal m = x.scaled10(-exponent);

    // Halley yinelemesi: her adım doğru basamak sayısını üçe katlar.
    Decimal y = Decimal::fromDouble(std::log(m.toDouble()));
    for (int i = 0; i < 3; ++i) {
        const Decimal ey = expRaw(y);
        y += Decimal(2) * (m - ey) / (m + ey);
    }
    return y + Decimal(exponent) * ln10();
}

Decimal sqrtRaw(const Decimal &x)
{
    if (x.isNegative())
        throw CalcError(ErrorCode::Domain);
    if (x.isZero())
        return {};
    int exponent = x.exponent10();
    if (exponent % 2 != 0)
        --exponent;
    const Decimal m = x.scaled10(-exponent);
    Decimal y = Decimal::fromDouble(std::sqrt(m.toDouble()));
    for (int i = 0; i < 4; ++i)
        y = (y + m / y) * half();
    return y.scaled10(exponent / 2);
}

Decimal quarterTurn(AngleUnit unit)
{
    switch (unit) {
    case AngleUnit::Degree:
        return 90;
    case AngleUnit::Gradian:
        return 100;
    case AngleUnit::Radian:
        break;
    }
    return pi() * half();
}

struct SinCos {
    Decimal sin;
    Decimal cos;
};

SinCos sinCosRadians(const Decimal &x)
{
    return {oddEvenSeries(x, true, true), oddEvenSeries(x, false, true)};
}

SinCos sinCos(const Decimal &x, AngleUnit unit)
{
    if (!x.isZero() && x.exponent10() > 40)
        throw CalcError(ErrorCode::Domain);

    const Decimal quarter = quarterTurn(unit);
    const Decimal turns = (x / quarter).round();
    const Decimal rest = add(x, -(turns * quarter));
    auto [s, c] = sinCosRadians(unit == AngleUnit::Radian ? rest : rest / quarter * pi() * half());

    switch (mod(turns, 4).toInt64().value_or(0)) {
    case 1:
        return {c, -s};
    case 2:
        return {-s, -c};
    case 3:
        return {-c, s};
    default:
        return {s, c};
    }
}

Decimal atanRaw(const Decimal &x)
{
    if (x.abs() > Decimal(1)) {
        const Decimal right = pi() * half();
        const Decimal rest = atanRaw(Decimal(1) / x);
        return x.isNegative() ? -right - rest : right - rest;
    }
    Decimal y = Decimal::fromDouble(std::atan(x.toDouble()));
    for (int i = 0; i < 4; ++i) {
        const auto [s, c] = sinCosRadians(y);
        y += c * (x * c - s);
    }
    return y;
}

Decimal asinRaw(const Decimal &x)
{
    const Decimal one(1);
    if (x.abs() > one)
        throw CalcError(ErrorCode::Domain);
    if (x.abs() == one)
        return x * pi() * half();
    return atanRaw(x / sqrtRaw((one - x) * (one + x)));
}

Decimal fromRadians(const Decimal &x, AngleUnit unit)
{
    return finish(unit == AngleUnit::Radian ? x : x * quarterTurn(unit) * Decimal(2) / pi());
}

void requireInteger(const Decimal &x)
{
    if (!x.isInteger())
        throw CalcError(ErrorCode::IntegerRequired);
}

void requireCounting(const Decimal &n, const Decimal &r)
{
    requireInteger(n);
    requireInteger(r);
    if (n.isNegative() || r.isNegative())
        throw CalcError(ErrorCode::Domain);
}

/// Tamsayı olmayan z için Γ(z): z yeterince büyütülür, sonra Stirling serisi.
Decimal gamma(Decimal z)
{
    if (z.abs() > Decimal(kMaxFactorial))
        throw CalcError(z.isNegative() ? ErrorCode::Domain : ErrorCode::Overflow);

    Decimal divisor(1);
    while (z < Decimal(150)) {
        divisor *= z;
        z += 1;
    }

    // Bernoulli sayıları B2, B4, ... B30
    static constexpr std::array<std::pair<long long, long long>, 15> kBernoulli{{
        {1, 6}, {-1, 30}, {1, 42}, {-1, 30}, {5, 66}, {-691, 2730}, {7, 6}, {-3617, 510},
        {43867, 798}, {-174611, 330}, {854513, 138}, {-236364091, 2730}, {8553103, 6},
        {-23749461029, 870}, {8615841276005, 14322},
    }};
    const Decimal square = z * z;
    Decimal power = z;
    Decimal series;
    long long k = 2;
    for (const auto &[numerator, denominator] : kBernoulli) {
        series += Decimal(numerator) / (Decimal(denominator * k * (k - 1)) * power);
        power *= square;
        k += 2;
    }
    const Decimal logGamma = (z - half()) * lnRaw(z) - z + lnRaw(Decimal(2) * pi()) * half() + series;
    return finish(expRaw(logGamma) / divisor);
}

} // namespace

const Decimal &pi()
{
    static const Decimal value =
        constant("314159265358979323846264338327950288419716939937510582097494459230781640628620899862803482534");
    return value;
}

const Decimal &e()
{
    static const Decimal value =
        constant("271828182845904523536028747135266249775724709369995957496696762772407663035354759457138217852");
    return value;
}

Decimal add(const Decimal &a, const Decimal &b)
{
    const Decimal sum = a + b;
    if (sum.isZero() || a.isZero() || b.isZero())
        return sum;
    const int largest = std::max(a.exponent10(), b.exponent10());
    return sum.exponent10() < largest - kCancellationDigits ? Decimal{} : sum;
}

Decimal exp(const Decimal &x)
{
    return finish(expRaw(x));
}

Decimal ln(const Decimal &x)
{
    return finish(lnRaw(x));
}

Decimal log10(const Decimal &x)
{
    return finish(lnRaw(x) / ln10());
}

Decimal log(const Decimal &x, const Decimal &base)
{
    if (base == Decimal(1))
        throw CalcError(ErrorCode::Domain);
    return finish(lnRaw(x) / lnRaw(base));
}

Decimal pow(const Decimal &base, const Decimal &exponent)
{
    if (exponent.isZero())
        return 1;
    if (base.isZero()) {
        if (exponent.isNegative())
            throw CalcError(ErrorCode::DivisionByZero);
        return {};
    }

    const auto integer = exponent.toInt64();
    if (integer && std::abs(*integer) <= kMaxExponent) {
        const double magnitude = std::fabs(static_cast<double>(base.exponent10()) * static_cast<double>(*integer));
        if (magnitude > 2.0 * kMaxExponent) {
            if ((base.exponent10() > 0) == (*integer > 0))
                throw CalcError(ErrorCode::Overflow);
            return {};
        }
        Decimal result(1);
        Decimal factor = base;
        for (auto n = std::abs(*integer); n > 0; n /= 2) {
            if (n % 2 == 1)
                result *= factor;
            if (n > 1)
                factor *= factor;
        }
        return *integer < 0 ? Decimal(1) / result : result;
    }

    if (base.isNegative()) {
        if (!exponent.isInteger())
            throw CalcError(ErrorCode::Domain);
        const Decimal magnitude = finish(expRaw(exponent * lnRaw(base.abs())));
        return exponent.isOdd() ? -magnitude : magnitude;
    }
    return finish(expRaw(exponent * lnRaw(base)));
}

Decimal sqrt(const Decimal &x)
{
    return finish(sqrtRaw(x));
}

Decimal root(const Decimal &x, const Decimal &degree)
{
    if (degree.isZero())
        throw CalcError(ErrorCode::DivisionByZero);
    if (x.isNegative() && degree.isOdd())
        return -root(-x, degree);
    if (x.isZero())
        return pow(x, degree);
    return finish(expRaw(lnRaw(x) / degree));
}

Decimal sin(const Decimal &x, AngleUnit unit)
{
    return finish(sinCos(x, unit).sin);
}

Decimal cos(const Decimal &x, AngleUnit unit)
{
    return finish(sinCos(x, unit).cos);
}

Decimal tan(const Decimal &x, AngleUnit unit)
{
    const auto [s, c] = sinCos(x, unit);
    if (c.isZero())
        throw CalcError(ErrorCode::Domain);
    return finish(s / c);
}

Decimal asin(const Decimal &x, AngleUnit unit)
{
    return fromRadians(asinRaw(x), unit);
}

Decimal acos(const Decimal &x, AngleUnit unit)
{
    return fromRadians(add(pi() * half(), -asinRaw(x)), unit);
}

Decimal atan(const Decimal &x, AngleUnit unit)
{
    return fromRadians(atanRaw(x), unit);
}

Decimal sinh(const Decimal &x)
{
    if (x.abs() < Decimal(1))
        return finish(oddEvenSeries(x, true, false));
    const Decimal ex = expRaw(x.abs());
    const Decimal result = (ex - Decimal(1) / ex) * half();
    return finish(x.isNegative() ? -result : result);
}

Decimal cosh(const Decimal &x)
{
    const Decimal ex = expRaw(x.abs());
    return finish((ex + Decimal(1) / ex) * half());
}

Decimal tanh(const Decimal &x)
{
    if (x.abs() > Decimal(200))
        return x.isNegative() ? -1 : 1;
    return finish(sinh(x) / cosh(x));
}

Decimal asinh(const Decimal &x)
{
    const Decimal magnitude = x.abs();
    if (magnitude.isZero() || magnitude.exponent10() < -20)
        return x; // x³/6 terimi duyarlığın altında kalır
    const Decimal result = lnRaw(magnitude + sqrtRaw(magnitude * magnitude + 1));
    return finish(x.isNegative() ? -result : result);
}

Decimal acosh(const Decimal &x)
{
    if (x < Decimal(1))
        throw CalcError(ErrorCode::Domain);
    return finish(lnRaw(x + sqrtRaw(x * x - 1)));
}

Decimal atanh(const Decimal &x)
{
    if (x.abs() >= Decimal(1))
        throw CalcError(ErrorCode::Domain);
    return finish(lnRaw((Decimal(1) + x) / (Decimal(1) - x)) * half());
}

Decimal factorial(const Decimal &x)
{
    if (!x.isInteger())
        return gamma(x + 1);
    if (x.isNegative())
        throw CalcError(ErrorCode::Domain);
    const auto n = x.toInt64();
    if (!n || *n > kMaxFactorial)
        throw CalcError(ErrorCode::Overflow);
    Decimal result(1);
    for (std::int64_t i = 2; i <= *n; ++i)
        result *= Decimal(i);
    return result;
}

Decimal permutations(const Decimal &n, const Decimal &r)
{
    requireCounting(n, r);
    if (r > n)
        return {};
    const auto count = r.toInt64();
    if (!count || *count > kMaxFactorial)
        throw CalcError(ErrorCode::Overflow);
    Decimal result(1);
    for (std::int64_t i = 0; i < *count; ++i)
        result *= n - Decimal(i);
    return result;
}

Decimal combinations(const Decimal &n, const Decimal &r)
{
    requireCounting(n, r);
    if (r > n)
        return {};
    const Decimal other = n - r;
    const Decimal smaller = other < r ? other : r;
    const auto count = smaller.toInt64();
    if (!count || *count > kMaxFactorial)
        throw CalcError(ErrorCode::Overflow);
    Decimal result(1);
    for (std::int64_t i = 1; i <= *count; ++i)
        result = result * (n - smaller + Decimal(i)) / Decimal(i);
    return result;
}

Decimal gcd(const Decimal &a, const Decimal &b)
{
    requireInteger(a);
    requireInteger(b);
    Decimal x = a.abs();
    Decimal y = b.abs();
    while (!y.isZero())
        x = std::exchange(y, mod(x, y));
    return x;
}

Decimal lcm(const Decimal &a, const Decimal &b)
{
    if (a.isZero() || b.isZero())
        return {};
    return (a / gcd(a, b) * b).abs();
}

Decimal mod(const Decimal &a, const Decimal &b)
{
    const Decimal quotient = (a / b).roundedTo(kResultDigits).floor();
    return add(a, -(quotient * b));
}

} // namespace calc::core::math
