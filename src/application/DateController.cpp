#include "DateController.h"

#include <calc/core/DateCalculator.h>

#include <algorithm>

namespace calc::app {

namespace {

using namespace std::chrono;

year_month_day toChrono(const QDate &date)
{
    return year(date.year()) / month(static_cast<unsigned>(date.month())) / day(static_cast<unsigned>(date.day()));
}

QDate fromChrono(const year_month_day &date)
{
    return {static_cast<int>(date.year()), static_cast<int>(static_cast<unsigned>(date.month())),
            static_cast<int>(static_cast<unsigned>(date.day()))};
}

constexpr int kMaxOffset = 100'000;

} // namespace

DateController::DateController(QObject *parent)
    : QObject(parent), m_from(QDate::currentDate()), m_to(QDate::currentDate().addMonths(1)),
      m_base(QDate::currentDate())
{
    recompute();
}

void DateController::setFromDate(const QDate &date)
{
    if (date.isValid() && date != m_from) {
        m_from = date;
        recompute();
    }
}

void DateController::setToDate(const QDate &date)
{
    if (date.isValid() && date != m_to) {
        m_to = date;
        recompute();
    }
}

void DateController::setBaseDate(const QDate &date)
{
    if (date.isValid() && date != m_base) {
        m_base = date;
        recompute();
    }
}

void DateController::setAddYears(int value)
{
    m_addYears = std::clamp(value, 0, kMaxOffset / 100);
    recompute();
}

void DateController::setAddMonths(int value)
{
    m_addMonths = std::clamp(value, 0, kMaxOffset / 10);
    recompute();
}

void DateController::setAddDays(int value)
{
    m_addDays = std::clamp(value, 0, kMaxOffset);
    recompute();
}

void DateController::setSubtract(bool value)
{
    m_subtract = value;
    recompute();
}

void DateController::recompute()
{
    const core::DateDifference d = core::difference(toChrono(m_from), toChrono(m_to));
    m_years = d.years;
    m_months = d.months;
    m_days = d.days;
    m_totalDays = d.totalDays;
    m_weekdays = d.weekdays;

    const int sign = m_subtract ? -1 : 1;
    m_result = fromChrono(core::addToDate(toChrono(m_base), sign * m_addYears, sign * m_addMonths, sign * m_addDays));
    emit changed();
}

} // namespace calc::app
