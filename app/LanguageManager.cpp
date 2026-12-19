#include "LanguageManager.h"

#include <AppSettings.h>

#include <QCoreApplication>
#include <QLocale>
#include <QQmlEngine>

LanguageManager::LanguageManager(calc::app::AppSettings &settings, QQmlEngine &engine, QObject *parent)
    : QObject(parent), m_settings(settings), m_engine(engine)
{
    connect(&settings, &calc::app::AppSettings::changed, this, &LanguageManager::apply);
}

void LanguageManager::apply()
{
    const QString language = m_settings.effectiveLanguage();
    if (language == m_current)
        return;
    m_current = language;

    // İngilizce dosyası da yüklenir: tekil/çoğul biçimleri oradan gelir.
    QCoreApplication::removeTranslator(&m_translator);
    QLocale::setDefault(QLocale(language));
    if (m_translator.load(QStringLiteral(":/i18n/MyCalculator_%1.qm").arg(language)))
        QCoreApplication::installTranslator(&m_translator);
    m_engine.setUiLanguage(language); // Tarih biçimleri Qt.uiLanguage'a bağlıdır.
    m_engine.retranslate();
    emit languageChanged();
}
