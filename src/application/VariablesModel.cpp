#include "VariablesModel.h"

#include "AppSettings.h"
#include "ports/VariableRepository.h"

#include <calc/core/NumberFormatter.h>

#include <iterator>

namespace calc::app {

VariablesModel::VariablesModel(VariableRepository &repository, AppSettings &settings, QObject *parent)
    : QAbstractListModel(parent), m_repository(repository), m_settings(settings)
{
    const QMap<QString, QString> stored = repository.load();
    for (auto it = stored.begin(); it != stored.end(); ++it) {
        if (const auto value = core::Decimal::parse(it.value().toStdString()))
            m_values[it.key().toStdString()] = *value;
    }
    connect(&settings, &AppSettings::changed, this, [this] {
        if (rowCount() > 0)
            emit dataChanged(index(0), index(rowCount() - 1));
    });
}

int VariablesModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : static_cast<int>(m_values.size());
}

QVariant VariablesModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= rowCount())
        return {};
    const auto it = std::next(m_values.begin(), index.row());
    if (role == NameRole)
        return QString::fromStdString(it->first);
    if (role == ValueRole)
        return QString::fromStdString(core::format(it->second, m_settings.numberFormat()));
    return {};
}

QHash<int, QByteArray> VariablesModel::roleNames() const
{
    return {{NameRole, "name"}, {ValueRole, "value"}};
}

void VariablesModel::set(const std::string &name, const core::Decimal &value)
{
    beginResetModel();
    m_values[name] = value;
    endResetModel();
    emit countChanged();
    persist();
}

QString VariablesModel::name(int row) const
{
    return data(index(row), NameRole).toString();
}

void VariablesModel::remove(int row)
{
    if (row < 0 || row >= rowCount())
        return;
    beginRemoveRows({}, row, row);
    m_values.erase(std::next(m_values.begin(), row));
    endRemoveRows();
    emit countChanged();
    persist();
}

void VariablesModel::persist()
{
    QMap<QString, QString> stored;
    for (const auto &[name, value] : m_values)
        stored.insert(QString::fromStdString(name), QString::fromStdString(value.toString()));
    m_repository.save(stored);
}

} // namespace calc::app
