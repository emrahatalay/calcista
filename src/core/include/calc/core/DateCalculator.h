#pragma once

#include <chrono>

namespace calc::core {

struct DateDifference {
    int years = 0;
    int months = 0;
    int days = 0;
    int totalDays = 0;
    /// Pazartesi-Cuma; başlangıç dahil, bitiş hariç.
    int weekdays = 0;
};

/// Sıra önemsizdir; sonuç her zaman pozitiftir.
DateDifference difference(std::chrono::year_month_day a, std::chrono::year_month_day b);

/// Önce yıl/ay, sonra gün eklenir. Taşan gün ayın son gününe çekilir.
std::chrono::year_month_day addToDate(std::chrono::year_month_day date, int years, int months, int days);

} // namespace calc::core
