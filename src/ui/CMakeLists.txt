# QML arayüzü ve ona özel C++ öğeleri (grafik çizimi).
qt_add_library(calc_ui STATIC)

set_source_files_properties(qml/Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_qml_module(calc_ui
    URI Calculator.Ui
    VERSION 1.0
    DEPENDENCIES Calculator.Application
    SOURCES
        GraphView.cpp GraphView.h
    QML_FILES
        qml/Main.qml
        qml/Theme.qml
        qml/Icon.qml
        qml/CalcButton.qml
        qml/IconButton.qml
        qml/SegmentedControl.qml
        qml/ExpressionDisplay.qml
        qml/NavList.qml
        qml/HistoryPanel.qml
        qml/CalculatorPage.qml
        qml/ProgrammerPage.qml
        qml/GraphPage.qml
        qml/ConverterPage.qml
        qml/DatePage.qml
        qml/DateField.qml
        qml/NumberStepper.qml
        qml/SettingsDialog.qml
        qml/AppComboBox.qml
        qml/AppSwitch.qml
        qml/AppTextField.qml
        qml/AuthorLink.qml
        qml/Card.qml
    RESOURCES
        images/author.png
)
target_link_libraries(calc_ui PRIVATE calc_application Qt6::Quick Qt6::QuickControls2)
calc_set_warnings(calc_ui)
if(NOT MSVC)
    # qmlcachegen'in ürettiği C++ dosyaları bu uyarıyı verir; bizim kodumuz değil.
    target_compile_options(calc_ui PRIVATE -Wno-shorten-64-to-32)
endif()
