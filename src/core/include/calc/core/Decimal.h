#pragma once

#include <array>
#include <compare>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace calc::core {

/// Sabit duyarlıklı ondalık kayan noktalı sayı (en az 73 anlamlı basamak).
/// 0,1 gibi ondalık kesirler tam olarak temsil edilir.
class Decimal {
public:
    /// Değer = d0,d1d2d3... × 10^exponent
    struct Digits {
        std::string digits;
        int exponent = 0;
    };

    constexpr Decimal() = default;
    Decimal(long long value); // NOLINT: bilinçli örtük dönüşüm

    /// Yalnızca "123.45" veya "1.5E-7" biçimini kabul eder.
    static std::optional<Decimal> parse(std::string_view text);
    static Decimal fromDouble(double value);
    static Decimal fromDigits(bool negative, std::string_view digits, int exponent);

    [[nodiscard]] double toDouble() const;
    [[nodiscard]] std::optional<std::int64_t> toInt64() const;
    /// Kayıpsız, yerel ayardan bağımsız metin; parse() ile geri okunur.
    [[nodiscard]] std::string toString() const;

    [[nodiscard]] bool isZero() const { return m_limbs[0] == 0; }
    [[nodiscard]] bool isNegative() const { return m_negative; }
    [[nodiscard]] bool isInteger() const;
    [[nodiscard]] bool isOdd() const;
    /// En yüksek basamağın 10'luk üssü (sıfır için 0).
    [[nodiscard]] int exponent10() const;

    /// Yarımı sıfırdan uzağa yuvarlayarak en çok `significant` basamak.
    [[nodiscard]] Digits toDigits(int significant) const;
    [[nodiscard]] Decimal roundedTo(int significant) const;
    /// this × 10^power
    [[nodiscard]] Decimal scaled10(int power) const;

    [[nodiscard]] Decimal abs() const;
    [[nodiscard]] Decimal trunc() const;
    [[nodiscard]] Decimal floor() const;
    [[nodiscard]] Decimal ceil() const;
    [[nodiscard]] Decimal round() const;

    [[nodiscard]] Decimal dividedBySmall(std::uint32_t divisor) const;

    Decimal operator-() const;
    friend Decimal operator+(const Decimal &a, const Decimal &b);
    friend Decimal operator-(const Decimal &a, const Decimal &b);
    friend Decimal operator*(const Decimal &a, const Decimal &b);
    /// Sıfıra bölmede CalcError(DivisionByZero) fırlatır.
    friend Decimal operator/(const Decimal &a, const Decimal &b);
    Decimal &operator+=(const Decimal &o) { return *this = *this + o; }
    Decimal &operator-=(const Decimal &o) { return *this = *this - o; }
    Decimal &operator*=(const Decimal &o) { return *this = *this * o; }
    Decimal &operator/=(const Decimal &o) { return *this = *this / o; }

    friend bool operator==(const Decimal &a, const Decimal &b) = default;
    friend std::strong_ordering operator<=>(const Decimal &a, const Decimal &b);

private:
    static constexpr int kLimbs = 9;
    static constexpr int kLimbDigits = 9;
    static constexpr std::uint32_t kBase = 1'000'000'000;

    static Decimal fromRaw(bool negative, const std::uint32_t *raw, int count, int exponent);
    static int compareMagnitude(const Decimal &a, const Decimal &b);
    static Decimal addMagnitude(const Decimal &a, const Decimal &b, bool negative);
    static Decimal subMagnitude(const Decimal &a, const Decimal &b, bool negative);

    // Değer = Σ m_limbs[i] × kBase^(m_exponent - i); sıfır değilse m_limbs[0] != 0.
    std::array<std::uint32_t, kLimbs> m_limbs{};
    int m_exponent = 0;
    bool m_negative = false;
};

} // namespace calc::core
