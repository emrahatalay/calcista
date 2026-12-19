#include "LanguageManager.h"

#include <AppContext.h>
#include <AppSettings.h>
#include <JsonHistoryRepository.h>
#include <JsonVariableRepository.h>
#include <LegacyData.h>
#include <QSettingsStore.h>

#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QStyleHints>

#include <algorithm>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setOrganizationName(QStringLiteral("Calcista"));
    QGuiApplication::setOrganizationDomain(QStringLiteral("emrahatalay.github.io"));
    QGuiApplication::setApplicationName(QStringLiteral("Calcista"));
    QGuiApplication::setApplicationVersion(QStringLiteral(CALC_VERSION));
    QGuiApplication::setWindowIcon(QIcon(QStringLiteral(":/icons/app-icon.png")));
    QQuickStyle::setStyle(QStringLiteral("Basic"));

    calc::infra::importLegacyData();

    // Bileşim kökü: altyapı burada seçilir, üst katmanlara yalnızca arayüzleri gider.
    calc::infra::QSettingsStore settingsStore;
    calc::infra::JsonHistoryRepository historyRepository;
    calc::infra::JsonVariableRepository variableRepository;
    calc::app::AppContext context(settingsStore, historyRepository, variableRepository);

    QQmlApplicationEngine engine;
    LanguageManager language(*context.settings(), engine);
    QObject::connect(&language, &LanguageManager::languageChanged, context.converter(),
                     &calc::app::ConverterController::retranslate);
    language.apply();

    // Başlık çubuğu, durum çubuğu ve klavye de seçilen temaya uyar.
    const auto applyColorScheme = [&settings = *context.settings()] {
        constexpr Qt::ColorScheme schemes[] = {Qt::ColorScheme::Unknown, Qt::ColorScheme::Light, Qt::ColorScheme::Dark};
        QGuiApplication::styleHints()->setColorScheme(schemes[std::clamp(settings.theme(), 0, 2)]);
    };
    QObject::connect(context.settings(), &calc::app::AppSettings::changed, &engine, applyColorScheme);
    applyColorScheme();

    engine.setInitialProperties({{QStringLiteral("app"), QVariant::fromValue(&context)}});
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app,
                     [] { QCoreApplication::exit(EXIT_FAILURE); }, Qt::QueuedConnection);
    engine.loadFromModule("Calculator.Ui", "Main");
    return QGuiApplication::exec();
}
