#include "JsonVariableRepository.h"

#include <QJsonObject>

namespace calc::infra {

JsonVariableRepository::JsonVariableRepository() : m_file(QStringLiteral("variables.json")) {}

QMap<QString, QString> JsonVariableRepository::load()
{
    QMap<QString, QString> result;
    const QJsonObject object = m_file.read().object();
    for (auto it = object.begin(); it != object.end(); ++it)
        result.insert(it.key(), it.value().toString());
    return result;
}

void JsonVariableRepository::save(const QMap<QString, QString> &variables)
{
    QJsonObject object;
    for (auto it = variables.begin(); it != variables.end(); ++it)
        object.insert(it.key(), it.value());
    m_file.write(QJsonDocument(object));
}

} // namespace calc::infra
