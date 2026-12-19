#pragma once

#include <calc/core/Evaluator.h>

#include <QAbstractListModel>
#include <QtQml/qqmlregistration.h>

namespace calc::app {

class AppSettings;
class VariableRepository;

class VariablesModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Provided by AppContext")
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Role { NameRole = Qt::UserRole + 1, ValueRole };

    VariablesModel(VariableRepository &repository, AppSettings &settings, QObject *parent = nullptr);

    [[nodiscard]] int rowCount(const QModelIndex &parent = {}) const override;
    [[nodiscard]] QVariant data(const QModelIndex &index, int role) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    [[nodiscard]] const core::VariableMap &values() const { return m_values; }
    void set(const std::string &name, const core::Decimal &value);
    Q_INVOKABLE QString name(int row) const;
    Q_INVOKABLE void remove(int row);

signals:
    void countChanged();

private:
    void persist();

    VariableRepository &m_repository;
    AppSettings &m_settings;
    core::VariableMap m_values;
};

} // namespace calc::app
