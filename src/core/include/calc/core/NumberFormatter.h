#pragma once

#include "calc/core/Decimal.h"

#include <string>

namespace calc::core {

enum class Notation { Auto, Fixed, Scientific, Engineering };

struct NumberFormat {
    Notation notation = Notation::Auto;
    /// Auto için en çok anlamlı basamak, diğerlerinde virgülden sonraki basamak.
    int precision = 16;
    char decimalSeparator = '.';
    /// '\0' ise basamak gruplama yapılmaz.
    char groupSeparator = '\0';
};

std::string format(const Decimal &value, const NumberFormat &format);

} // namespace calc::core
