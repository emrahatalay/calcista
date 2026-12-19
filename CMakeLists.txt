cmake_minimum_required(VERSION 3.24)

project(MyCalculator
    VERSION 1.0.0
    DESCRIPTION "Advanced cross-platform calculator"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/CompilerWarnings.cmake)

# QML modülleri URI yapısına uygun klasörlere üretilir (qmllint ve araçlar için).
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/qml)

find_package(Qt6 6.9 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2 Svg LinguistTools)
qt_standard_project_setup(REQUIRES 6.9 I18N_SOURCE_LANGUAGE en I18N_TRANSLATED_LANGUAGES tr)
qt_policy(SET QTP0004 NEW)

add_subdirectory(src/core)
add_subdirectory(src/application)
add_subdirectory(src/infrastructure)
add_subdirectory(src/ui)
add_subdirectory(app)
