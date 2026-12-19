# Uygulama katmanındaki port arayüzlerinin dosya tabanlı uygulamaları.
qt_add_library(calc_infrastructure STATIC
    JsonFile.cpp JsonFile.h
    JsonHistoryRepository.cpp JsonHistoryRepository.h
    JsonVariableRepository.cpp JsonVariableRepository.h
    LegacyData.cpp LegacyData.h
    QSettingsStore.cpp QSettingsStore.h
)
target_include_directories(calc_infrastructure PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(calc_infrastructure PUBLIC calc_application Qt6::Core)
calc_set_warnings(calc_infrastructure)
