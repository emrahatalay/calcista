#pragma once

#include "ports/HistoryRepository.h"

#include <QAbstractListModel>
#include <QtQml/qqmlregistration.h>

namespace calc::app {

class AppSettings;

/// En yeni kayıt en üstte. Arama filtresi model içinde uygulanır.
class HistoryModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Provided by AppContext")
    Q_PROPERTY(QString filter READ filter WRITE setFilter NOTIFY filterChanged)
    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(bool isEmpty READ isEmpty NOTIFY countChanged)

public:
    enum Role { ExpressionRole = Qt::UserRole + 1, ResultRole, TimeRole, SectionRole };

    HistoryModel(HistoryRepository &repository, AppSettings &settings, QObject *parent = nullptr);

    [[nodiscard]] int rowCount(const QModelIndex &parent = {}) const override;
    [[nodiscard]] QVariant data(const QModelIndex &index, int role) const override;
    [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

    [[nodiscard]] QString filter() const { return m_filter; }
    void setFilter(const QString &filter);
    [[nodiscard]] int count() const { return static_cast<int>(m_visible.size()); }
    [[nodiscard]] bool isEmpty() const { return m_entries.isEmpty(); }

    void add(const HistoryEntry &entry);
    [[nodiscard]] HistoryEntry entry(int row) const;
    Q_INVOKABLE void remove(int row);
    Q_INVOKABLE void clear();

signals:
    void filterChanged();
    void countChanged();

private:
    void rebuild();
    void persist();
    [[nodiscard]] QString displayExpression(const HistoryEntry &entry) const;
    [[nodiscard]] QString displayResult(const HistoryEntry &entry) const;

    HistoryRepository &m_repository;
    AppSettings &m_settings;
    QList<HistoryEntry> m_entries; // en yeni başta
    QList<int> m_visible;
    QString m_filter;
};

} // namespace calc::app
