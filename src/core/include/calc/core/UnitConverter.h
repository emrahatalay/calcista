#pragma once

#include "calc/core/Decimal.h"

#include <string_view>
#include <vector>

namespace calc::core {

/// temel = değer × factor + offset
struct Unit {
    std::string_view id;
    std::string_view symbol;
    Decimal factor;
    Decimal offset;
};

struct UnitCategory {
    std::string_view id;
    std::vector<Unit> units;
    /// İlk açılışta seçili gelen birimlerin sırası.
    int defaultFrom = 0;
    int defaultTo = 1;
};

const std::vector<UnitCategory> &unitCategories();
Decimal convert(const Decimal &value, const Unit &from, const Unit &to);

} // namespace calc::core
