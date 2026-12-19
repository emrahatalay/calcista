#pragma once

#include "calc/core/Decimal.h"

namespace calc::core {

enum class AngleUnit { Degree, Radian, Gradian };

/// Aşkın ve tamsayı fonksiyonlar. Tanım kümesi dışında CalcError fırlatır.
namespace math {

const Decimal &pi();
const Decimal &e();

/// Toplama/çıkarma; sadeleşme sonrası kalan yuvarlama artığını sıfırlar.
Decimal add(const Decimal &a, const Decimal &b);

Decimal exp(const Decimal &x);
Decimal ln(const Decimal &x);
Decimal log10(const Decimal &x);
Decimal log(const Decimal &x, const Decimal &base);
Decimal pow(const Decimal &base, const Decimal &exponent);
Decimal sqrt(const Decimal &x);
Decimal root(const Decimal &x, const Decimal &degree);

Decimal sin(const Decimal &x, AngleUnit unit);
Decimal cos(const Decimal &x, AngleUnit unit);
Decimal tan(const Decimal &x, AngleUnit unit);
Decimal asin(const Decimal &x, AngleUnit unit);
Decimal acos(const Decimal &x, AngleUnit unit);
Decimal atan(const Decimal &x, AngleUnit unit);

Decimal sinh(const Decimal &x);
Decimal cosh(const Decimal &x);
Decimal tanh(const Decimal &x);
Decimal asinh(const Decimal &x);
Decimal acosh(const Decimal &x);
Decimal atanh(const Decimal &x);

/// Tamsayı olmayan değerlerde Γ(x+1).
Decimal factorial(const Decimal &x);
Decimal permutations(const Decimal &n, const Decimal &r);
Decimal combinations(const Decimal &n, const Decimal &r);
Decimal gcd(const Decimal &a, const Decimal &b);
Decimal lcm(const Decimal &a, const Decimal &b);
/// Sonucun işareti bölenin işaretini izler.
Decimal mod(const Decimal &a, const Decimal &b);

} // namespace math
} // namespace calc::core
