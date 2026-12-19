#include "LegacyData.h"

#include <QDir>
#include <QFile>
#include <QSettings>
#include <QStandardPaths>

namespace calc::infra {

void importLegacyData()
{
#ifdef Q_OS_DARWIN
    QSettings legacy(QStringLiteral("mycalculator.github.io"), QStringLiteral("Calculator"));
#else
    QSettings legacy(QStringLiteral("MyCalculator"), QStringLiteral("Calculator"));
#endif
    QSettings current;
    // Sistem genelindeki değerler bu uygulamanın ayarı sayılmaz.
    legacy.setFallbacksEnabled(false);
    current.setFallbacksEnabled(false);
    if (current.allKeys().isEmpty()) {
        const QStringList keys = legacy.allKeys();
        for (const QString &key : keys)
            current.setValue(key, legacy.value(key));
    }

    // Veri klasörü <kuruluş>/<uygulama> biçimindedir; eskisi iki düzey yukarıdan bulunur.
    const QDir directory(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    const QDir legacyDirectory(QDir::cleanPath(directory.filePath(QStringLiteral("../../MyCalculator/Calculator"))));
    const QStringList files = legacyDirectory.entryList({QStringLiteral("*.json")}, QDir::Files);
    for (const QString &file : files) {
        if (QDir().mkpath(directory.path()))
            QFile::copy(legacyDirectory.filePath(file), directory.filePath(file)); // Var olanın üstüne yazmaz.
    }
}

} // namespace calc::infra
