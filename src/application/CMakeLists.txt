# Uygulama katmanı: QML'e açılan denetleyiciler ve modeller.
# Kalıcılığa yalnızca ports/ altındaki soyut arayüzler üzerinden erişir.
qt_add_library(calc_application STATIC)
qt_add_qml_module(calc_application
    URI Calculator.Application
    VERSION 1.0
    SOURCES
        ports/HistoryRepository.h
        ports/SettingsStore.h
        ports/VariableRepository.h
        AppContext.cpp AppContext.h
        AppSettings.cpp AppSettings.h
        CalculatorController.cpp CalculatorController.h
        ConverterController.cpp ConverterController.h
        DateController.cpp DateController.h
        ErrorText.cpp ErrorText.h
        ExpressionEditor.cpp ExpressionEditor.h
        GraphController.cpp GraphController.h
        HistoryModel.cpp HistoryModel.h
        NumberLocale.cpp NumberLocale.h
        ProgrammerController.cpp ProgrammerController.h
        VariablesModel.cpp VariablesModel.h
)
target_include_directories(calc_application PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(calc_application PUBLIC calc::core Qt6::Core Qt6::Gui Qt6::Qml)
calc_set_warnings(calc_application)
