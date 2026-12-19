#pragma once

#include <QObject>
#include <QTranslator>

class QQmlEngine;

namespace calc::app {
class AppSettings;
}

/// Seçili dile göre çeviriyi yükler ve QML bağlarını yeniden değerlendirir.
class LanguageManager : public QObject {
    Q_OBJECT

public:
    LanguageManager(calc::app::AppSettings &settings, QQmlEngine &engine, QObject *parent = nullptr);

    void apply();

signals:
    void languageChanged();

private:
    calc::app::AppSettings &m_settings;
    QQmlEngine &m_engine;
    QTranslator m_translator;
    QString m_current;
};
