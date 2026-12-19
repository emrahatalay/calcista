#pragma once

#include <QJsonDocument>
#include <QString>

namespace calc::infra {

/// Uygulama veri klasöründeki bir JSON dosyası. Yazma atomiktir.
class JsonFile {
public:
    explicit JsonFile(const QString &fileName);

    [[nodiscard]] QJsonDocument read() const;
    void write(const QJsonDocument &document) const;

private:
    QString m_path;
};

} // namespace calc::infra
