#pragma once

#include <QDate>
#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace calc::app {

class DateController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Provided by AppContext")
    Q_PROPERTY(QDate fromDate READ fromDate WRITE setFromDate NOTIFY changed)
    Q_PROPERTY(QDate toDate READ toDate WRITE setToDate NOTIFY changed)
    Q_PROPERTY(int years READ years NOTIFY changed)
    Q_PROPERTY(int months READ months NOTIFY changed)
    Q_PROPERTY(int days READ days NOTIFY changed)
    Q_PROPERTY(int totalDays READ totalDays NOTIFY changed)
    Q_PROPERTY(int weeks READ weeks NOTIFY changed)
    Q_PROPERTY(int weekdays READ weekdays NOTIFY changed)

    Q_PROPERTY(QDate baseDate READ baseDate WRITE setBaseDate NOTIFY changed)
    Q_PROPERTY(int addYears READ addYears WRITE setAddYears NOTIFY changed)
    Q_PROPERTY(int addMonths READ addMonths WRITE setAddMonths NOTIFY changed)
    Q_PROPERTY(int addDays READ addDays WRITE setAddDays NOTIFY changed)
    Q_PROPERTY(bool subtract READ subtract WRITE setSubtract NOTIFY changed)
    Q_PROPERTY(QDate resultDate READ resultDate NOTIFY changed)

public:
    explicit DateController(QObject *parent = nullptr);

    [[nodiscard]] QDate fromDate() const { return m_from; }
    void setFromDate(const QDate &date);
    [[nodiscard]] QDate toDate() const { return m_to; }
    void setToDate(const QDate &date);
    [[nodiscard]] int years() const { return m_years; }
    [[nodiscard]] int months() const { return m_months; }
    [[nodiscard]] int days() const { return m_days; }
    [[nodiscard]] int totalDays() const { return m_totalDays; }
    [[nodiscard]] int weeks() const { return m_totalDays / 7; }
    [[nodiscard]] int weekdays() const { return m_weekdays; }

    [[nodiscard]] QDate baseDate() const { return m_base; }
    void setBaseDate(const QDate &date);
    [[nodiscard]] int addYears() const { return m_addYears; }
    void setAddYears(int value);
    [[nodiscard]] int addMonths() const { return m_addMonths; }
    void setAddMonths(int value);
    [[nodiscard]] int addDays() const { return m_addDays; }
    void setAddDays(int value);
    [[nodiscard]] bool subtract() const { return m_subtract; }
    void setSubtract(bool value);
    [[nodiscard]] QDate resultDate() const { return m_result; }

signals:
    void changed();

private:
    void recompute();

    QDate m_from;
    QDate m_to;
    int m_years = 0;
    int m_months = 0;
    int m_days = 0;
    int m_totalDays = 0;
    int m_weekdays = 0;

    QDate m_base;
    int m_addYears = 0;
    int m_addMonths = 0;
    int m_addDays = 0;
    bool m_subtract = false;
    QDate m_result;
};

} // namespace calc::app
