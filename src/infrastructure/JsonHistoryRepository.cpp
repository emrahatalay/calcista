#include "JsonHistoryRepository.h"

#include <QJsonArray>
#include <QJsonObject>

namespace calc::infra {

JsonHistoryRepository::JsonHistoryRepository() : m_file(QStringLiteral("history.json")) {}

QList<app::HistoryEntry> JsonHistoryRepository::load()
{
    QList<app::HistoryEntry> entries;
    const QJsonArray array = m_file.read().array();
    for (const QJsonValue &item : array) {
        const QJsonObject object = item.toObject();
        app::HistoryEntry entry{object.value(QStringLiteral("expression")).toString(),
                                object.value(QStringLiteral("value")).toString(),
                                QDateTime::fromString(object.value(QStringLiteral("time")).toString(), Qt::ISODate)};
        if (!entry.expression.isEmpty() && !entry.value.isEmpty())
            entries.append(entry);
    }
    return entries;
}

void JsonHistoryRepository::save(const QList<app::HistoryEntry> &entries)
{
    QJsonArray array;
    for (const app::HistoryEntry &entry : entries) {
        array.append(QJsonObject{{QStringLiteral("expression"), entry.expression},
                                 {QStringLiteral("value"), entry.value},
                                 {QStringLiteral("time"), entry.time.toString(Qt::ISODate)}});
    }
    m_file.write(QJsonDocument(array));
}

} // namespace calc::infra
