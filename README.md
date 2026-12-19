# Calculator

**English** | [Türkçe](README.tr.md)

[![Build](https://github.com/emrahatalay/my-calculator/actions/workflows/build.yml/badge.svg)](https://github.com/emrahatalay/my-calculator/actions/workflows/build.yml)

A calculator written in Qt 6 and C++20, with a single code base for Windows, macOS, Linux, Android and iOS.

## Features

- **Standard and scientific:** whole-expression entry, live preview, exact decimals (0.1 + 0.2 = 0.3), variables (`r=5`), `Ans`, memory keys
- **Programmer:** HEX/DEC/OCT/BIN, 8–64 bit, signed/unsigned, bit editing
- **Graphing:** multiple functions, panning, zooming, value tracing
- **Unit converter:** 12 categories
- **Date:** difference between two dates, adding and subtracting days/months/years
- Searchable persistent history, light/dark theme, 6 accent colors, English and Turkish, full keyboard support
- Works without an internet connection

## Architecture

```
app             entry point, dependency wiring, platform files
 ├─ ui              QML user interface
 ├─ infrastructure  JSON files and QSettings (implements the ports)
 └─ application     controllers, models, port interfaces
      └─ core           pure C++ without Qt: Decimal, parser, evaluation
```

Dependencies only point inwards: `core` depends on nothing, and `application` depends only on `core`.

## Building

Requirements: CMake 3.25+, Ninja, a C++20 compiler, Qt 6.9+ (tried with 6.12.1; Qt Declarative, Svg, Linguist Tools).

### Desktop

`QT_ROOT` is the folder of the Qt kit (e.g. `~/Qt/6.12.1/macos`, `C:\Qt\6.12.1\msvc2022_64`, `~/Qt/6.12.1/gcc_64`).

```bash
export QT_ROOT=~/Qt/6.12.1/macos
cmake --preset release -DCMAKE_INSTALL_PREFIX:PATH=dist
cmake --build --preset release
cmake --install build/release
```

### Android

Requirements: Android SDK 36, NDK 27, JDK 17+.

```bash
~/Qt/6.12.1/android_arm64_v8a/bin/qt-cmake -S . -B build/android -G Ninja \
  -DQT_HOST_PATH=$HOME/Qt/6.12.1/macos -DCMAKE_BUILD_TYPE=Release \
  -DANDROID_SDK_ROOT=$ANDROID_SDK_ROOT -DANDROID_NDK_ROOT=$ANDROID_NDK_ROOT
cmake --build build/android --target apk    # for the store: --target aab
```

The resulting APK is unsigned; sign it with your own key before distributing it.

### iOS (requires macOS and Xcode)

```bash
# Simulator
~/Qt/6.12.1/ios_simulator_arm64/bin/qt-cmake -S . -B build/ios-simulator \
  -DQT_HOST_PATH=$HOME/Qt/6.12.1/macos -DCMAKE_OSX_SYSROOT=iphonesimulator
cmake --build build/ios-simulator --config Debug

# Device
~/Qt/6.12.1/ios_device/bin/qt-cmake -S . -B build/ios \
  -DQT_HOST_PATH=$HOME/Qt/6.12.1/macos -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM=<TEAM_ID>
cmake --build build/ios --config Release
```

If the CMake files have changed, run the iOS build twice: the first run only regenerates the Xcode project.

## Translations

```bash
cmake --build build/release --target update_translations
```

Then edit `i18n/MyCalculator_tr.ts`.

## Before publishing your own build

- `io.github.mycalculator` is a placeholder identifier. Replace it with your own in `app/CMakeLists.txt` and `app/platform/android/AndroidManifest.xml`.
- Qt is used under the LGPLv3. Qt is linked statically on iOS, so for closed-source distribution consider your LGPL obligations or a commercial license.

## License

The code is distributed under the [MIT License](LICENSE). Qt is a separate component under its own license (LGPLv3).
