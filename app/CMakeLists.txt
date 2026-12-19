qt_add_executable(MyCalculator
    main.cpp
    LanguageManager.cpp LanguageManager.h
)

# QML dosyaları kitaplıkta durduğundan, statik derlemede (iOS) gereken Qt
# eklentilerinin bulunması için tarayıcıya klasör ayrıca bildirilir.
set_target_properties(MyCalculator PROPERTIES
    QT_QML_IMPORT_SCANNER_EXTRA_ROOT_PATHS "${PROJECT_SOURCE_DIR}/src/ui/qml"
    OUTPUT_NAME "Calculator"
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_GUI_IDENTIFIER "io.github.mycalculator"
    MACOSX_BUNDLE_BUNDLE_NAME "Calculator"
    MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "io.github.mycalculator"
)
target_compile_definitions(MyCalculator PRIVATE CALC_VERSION="${PROJECT_VERSION}")
target_link_libraries(MyCalculator PRIVATE
    calc_application calc_infrastructure calc_uiplugin
    Qt6::Quick Qt6::QuickControls2 Qt6::Svg)
calc_set_warnings(MyCalculator)

qt_add_translations(MyCalculator
    TS_FILE_DIR ${PROJECT_SOURCE_DIR}/i18n
    SOURCE_TARGETS MyCalculator calc_application calc_ui
    RESOURCE_PREFIX /i18n
    MERGE_QT_TRANSLATIONS
    QT_TRANSLATION_CATALOGS qtbase
    LUPDATE_OPTIONS -no-obsolete -locations none)

qt_add_resources(MyCalculator "app_icons"
    PREFIX "/"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}"
    FILES icons/app-icon.png)

if(APPLE AND NOT IOS)
    set(MACOSX_BUNDLE_ICON_FILE AppIcon.icns)
    set(icns "${CMAKE_CURRENT_SOURCE_DIR}/icons/AppIcon.icns")
    target_sources(MyCalculator PRIVATE "${icns}")
    set_source_files_properties("${icns}" PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    set_target_properties(MyCalculator PROPERTIES MACOSX_BUNDLE_ICON_FILE AppIcon.icns)
endif()

if(WIN32)
    target_sources(MyCalculator PRIVATE platform/windows/app.rc)
endif()

if(IOS)
    set(assets "${CMAKE_CURRENT_SOURCE_DIR}/platform/ios/Assets.xcassets")
    target_sources(MyCalculator PRIVATE "${assets}")
    set_source_files_properties("${assets}" PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
    set_target_properties(MyCalculator PROPERTIES
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/platform/ios/Info.plist.in"
        XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME AppIcon
        XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
        QT_IOS_LAUNCH_SCREEN "${CMAKE_CURRENT_SOURCE_DIR}/platform/ios/LaunchScreen.storyboard")
endif()

if(ANDROID)
    set_target_properties(MyCalculator PROPERTIES
        QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/platform/android"
        QT_ANDROID_VERSION_NAME "${PROJECT_VERSION}"
        QT_ANDROID_VERSION_CODE 1
        QT_ANDROID_TARGET_SDK_VERSION 36
        QT_ANDROID_MIN_SDK_VERSION 28)
endif()

# Mobil paketleri Xcode ve androiddeployqt üretir; kurulum adımı masaüstü içindir.
if(NOT IOS AND NOT ANDROID)
    install(TARGETS MyCalculator BUNDLE DESTINATION . RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
    qt_generate_deploy_qml_app_script(TARGET MyCalculator OUTPUT_SCRIPT deploy_script)
    install(SCRIPT ${deploy_script})
    # Visual C++ çalışma zamanı pakete eklenir; kullanıcının ayrıca kurması gerekmez.
    if(MSVC)
        set(CMAKE_INSTALL_SYSTEM_RUNTIME_DESTINATION ${CMAKE_INSTALL_BINDIR})
        include(InstallRequiredSystemLibraries)
    endif()
endif()
