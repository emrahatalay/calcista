#include "HistoryModel.h"

#include "AppSettings.h"

#include <calc/core/Decimal.h>

#include <QCoreApplication>
#include <QLocale>

namespace calc::app {

namespace {

constexpr qsizetype kMaxEntries = 500;

} // namespace

HistoryModel::HistoryModel(HistoryRepository &repository, AppSettings &settings, QObject *parent)
    : QAbstractListModel(parent)
    , m_repository(repository)
    , m_settings(settings)
    , m_entries(settings.keepHistory() ? repository.load() : QList<HistoryEntry>{})
{
    rebuild();
    connect(&settings, &AppSettings::changed, this, [this] {
        if (!m_entries.isEmpty())
            emit dataChanged(index(0), index(rowCount() - 1));
        persist();
    });
}

int HistoryModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : count();
}

QString HistoryModel::displayExpression(const HistoryEntry &entry) const
{
    return m_settings.locale().toDisplay(entry.expression);
}

QString HistoryModel::displayResult(const HistoryEntry &entry) const
{
    const auto value = core::Decimal::parse(entry.value.toStdString());
    return value ? QString::fromStdString(core::format(*value, m_settings.numberFormat())) : entry.value;
}

QVariant HistoryModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= count())
        return {};
    const HistoryEntry &e = m_entries.at(m_visible.at(index.row()));
    switch (role) {
    case ExpressionRole:
        return displayExpression(e);
    case ResultRole:
        return displayResult(e);
    case TimeRole:
        return QLocale(m_settings.effectiveLanguage()).toString(e.time.time(), QLocale::ShortFormat);
    case SectionRole: {
        const QDate date = e.time.date();
        const QDate today = QDate::currentDate();
        if (date == today)
            return QCoreApplication::translate("History", "Today");
        if (date == today.addDays(-1))
            return QCoreApplication::translate("History", "Yesterday");
        return QLocale(m_settings.effectiveLanguage()).toString(date, QLocale::LongFormat);
    }
    default:
        return {};
    }
}

QHash<int, QByteArray> HistoryModel::roleNames() const
{
    return {{ExpressionRole, "expression"}, {ResultRole, "result"}, {TimeRole, "time"}, {SectionRole, "section"}};
}

void HistoryModel::setFilter(const QString &filter)
{
    if (m_filter == filter)
        return;
    m_filter = filter;
    rebuild();
    emit filterChanged();
}

void HistoryModel::add(const HistoryEntry &entry)
{
    m_entries.prepend(entry);
    if (m_entries.size() > kMaxEntries)
        m_entries.resize(kMaxEntries);
    rebuild();
    persist();
}

HistoryEntry HistoryModel::entry(int row) const
{
    if (row < 0 || row >= count())
        return {};
    return m_entries.at(m_visible.at(row));
}

void HistoryModel::remove(int row)
{
    if (row < 0 || row >= count())
        return;
    m_entries.removeAt(m_visible.at(row));
    rebuild();
    persist();
}

void HistoryModel::clear()
{
    m_entries.clear();
    rebuild();
    persist();
}

void HistoryModel::rebuild()
{
    beginResetModel();
    m_visible.clear();
    const QString needle = m_filter.trimmed();
    for (int i = 0; i < m_entries.size(); ++i) {
        const HistoryEntry &e = m_entries.at(i);
        if (needle.isEmpty() || displayExpression(e).contains(needle, Qt::CaseInsensitive)
            || displayResult(e).contains(needle, Qt::CaseInsensitive)) {
            m_visible.append(i);
        }
    }
    endResetModel();
    emit countChanged();
}

void HistoryModel::persist()
{
    m_repository.save(m_settings.keepHistory() ? m_entries : QList<HistoryEntry>{});
}

} // namespace calc::app
