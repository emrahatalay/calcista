#include "calc/core/DateCalculator.h"

#include <utility>

namespace calc::core {

using namespace std::chrono;

namespace {

year_month_day addMonthsClamped(year_month_day date, months count)
{
    const year_month_day moved = date + count;
    return moved.ok() ? moved : year_month_day(moved.year() / moved.month() / last);
}

int countWeekdays(sys_days from, sys_days to)
{
    const int total = static_cast<int>((to - from).count());
    int result = total / 7 * 5;
    for (sys_days day = from + days(total / 7 * 7); day < to; day += days(1)) {
        if (weekday(day).iso_encoding() <= 5)
            ++result;
    }
    return result;
}

} // namespace

DateDifference difference(year_month_day a, year_month_day b)
{
    if (b < a)
        std::swap(a, b);

    auto monthCount = (b.year() / b.month()) - (a.year() / a.month());
    if (addMonthsClamped(a, monthCount) > b)
        monthCount -= months(1);
    const sys_days anchor(addMonthsClamped(a, monthCount));

    DateDifference result;
    result.years = static_cast<int>(monthCount.count() / 12);
    result.months = static_cast<int>(monthCount.count() % 12);
    result.days = static_cast<int>((sys_days(b) - anchor).count());
    result.totalDays = static_cast<int>((sys_days(b) - sys_days(a)).count());
    result.weekdays = countWeekdays(sys_days(a), sys_days(b));
    return result;
}

year_month_day addToDate(year_month_day date, int yearCount, int monthCount, int dayCount)
{
    return sys_days(addMonthsClamped(date, months(yearCount * 12 + monthCount))) + days(dayCount);
}

} // namespace calc::core
