#pragma once

#include "AppSettings.h"
#include "CalculatorController.h"
#include "ConverterController.h"
#include "DateController.h"
#include "GraphController.h"
#include "HistoryModel.h"
#include "ProgrammerController.h"
#include "VariablesModel.h"

#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace calc::app {

class HistoryRepository;
class SettingsStore;
class VariableRepository;

/// Uygulamanın tüm durumunu bir arada tutar ve QML'e tek giriş noktası olarak verilir.
/// Kalıcılık bağımlılıkları dışarıdan (ports) gelir.
class AppContext : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Created in main()")
    Q_PROPERTY(calc::app::AppSettings *settings READ settings CONSTANT)
    Q_PROPERTY(calc::app::HistoryModel *history READ history CONSTANT)
    Q_PROPERTY(calc::app::VariablesModel *variables READ variables CONSTANT)
    Q_PROPERTY(calc::app::CalculatorController *calculator READ calculator CONSTANT)
    Q_PROPERTY(calc::app::ProgrammerController *programmer READ programmer CONSTANT)
    Q_PROPERTY(calc::app::GraphController *graph READ graph CONSTANT)
    Q_PROPERTY(calc::app::ConverterController *converter READ converter CONSTANT)
    Q_PROPERTY(calc::app::DateController *dates READ dates CONSTANT)
    Q_PROPERTY(bool isMobile READ isMobile CONSTANT)
    Q_PROPERTY(QString version READ version CONSTANT)

public:
    AppContext(SettingsStore &settingsStore, HistoryRepository &historyRepository,
               VariableRepository &variableRepository, QObject *parent = nullptr);

    [[nodiscard]] AppSettings *settings() { return &m_settings; }
    [[nodiscard]] HistoryModel *history() { return &m_history; }
    [[nodiscard]] VariablesModel *variables() { return &m_variables; }
    [[nodiscard]] CalculatorController *calculator() { return &m_calculator; }
    [[nodiscard]] ProgrammerController *programmer() { return &m_programmer; }
    [[nodiscard]] GraphController *graph() { return &m_graph; }
    [[nodiscard]] ConverterController *converter() { return &m_converter; }
    [[nodiscard]] DateController *dates() { return &m_dates; }
    [[nodiscard]] static bool isMobile();
    [[nodiscard]] static QString version();

private:
    AppSettings m_settings;
    HistoryModel m_history;
    VariablesModel m_variables;
    CalculatorController m_calculator;
    ProgrammerController m_programmer;
    GraphController m_graph;
    ConverterController m_converter;
    DateController m_dates;
};

} // namespace calc::app
