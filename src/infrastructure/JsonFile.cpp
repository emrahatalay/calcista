#include "JsonFile.h"

#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QStandardPaths>
#include <QtLogging>

namespace calc::infra {

JsonFile::JsonFile(const QString &fileName)
{
    const QString directory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(directory);
    m_path = QDir(directory).filePath(fileName);
}

QJsonDocument JsonFile::read() const
{
    QFile file(m_path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    QJsonParseError error{};
    QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &error);
    if (error.error != QJsonParseError::NoError)
        qWarning() << "Ignoring unreadable file" << m_path << error.errorString();
    return document;
}

void JsonFile::write(const QJsonDocument &document) const
{
    QSaveFile file(m_path);
    if (!file.open(QIODevice::WriteOnly) || file.write(document.toJson(QJsonDocument::Compact)) < 0 || !file.commit())
        qWarning() << "Could not save" << m_path << file.errorString();
}

} // namespace calc::infra
