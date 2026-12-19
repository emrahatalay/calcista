<div align="center">

<img src="app/icons/app-icon.png" width="96" alt="">

# Calculator

A modern calculator for Windows, macOS, Linux, Android and iOS.<br>Built with Qt 6 and C++20 from a single code base.

[![Build](https://github.com/emrahatalay/my-calculator/actions/workflows/build.yml/badge.svg)](https://github.com/emrahatalay/my-calculator/actions/workflows/build.yml)
[![Release](https://img.shields.io/github/v/release/emrahatalay/my-calculator)](https://github.com/emrahatalay/my-calculator/releases/latest)
[![License](https://img.shields.io/github/license/emrahatalay/my-calculator)](LICENSE)

**English** | [Türkçe](README.tr.md)

<img src="docs/images/hero-en.png" width="820" alt="Scientific mode with history">

</div>

## Download

| System | Intel / AMD (x64) | ARM64 |
|---|---|---|
| **Windows** 10 (1809+), 11 | [x64 .zip](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-Windows-x64.zip) | [ARM64 .zip (Windows 11)](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-Windows-arm64.zip) |
| **macOS** 14.4+ | [Intel .dmg](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-macOS-x64.dmg) | [Apple silicon (M series) .dmg](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-macOS-arm64.dmg) |
| **Linux** (Ubuntu 24.04+) | [x64 .tar.gz](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-Linux-x64.tar.gz) | [ARM64 .tar.gz](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-Linux-arm64.tar.gz) |
| **Android** 9+ | – | [ARM64 .apk](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-Android-arm64.apk) |

- **Windows:** extract the zip and run `bin\Calculator.exe`. If SmartScreen appears, choose *More info → Run anyway*.
- **macOS:** drag the app to Applications. The app is not notarized by Apple, so the first launch is blocked; allow it under *System Settings → Privacy & Security → Open Anyway*.
- **Linux:** extract the archive and run `bin/Calculator`. If it does not start, install the missing system libraries:
  `sudo apt install libopengl0 libegl1 libxcb-cursor0 libxcb-icccm4 libxcb-keysyms1 libxcb-shape0 libxkbcommon-x11-0`
- **iOS:** there is no ready-made package; build it with Xcode as described below.

## Features

| Mode | What it does |
|---|---|
| **Standard** | Whole-expression entry with a live preview, percent, memory keys |
| **Scientific** | Trigonometry, logarithms, powers, factorial, combinations; DEG / RAD / GRAD |
| **Programmer** | HEX, DEC, OCT and BIN side by side, 8–64 bit, bitwise operations, bit editing |
| **Graphing** | Several functions at once, panning, zooming, value tracing |
| **Converter** | 12 categories, from length and temperature to data and pressure |
| **Date** | Difference between two dates, adding and subtracting time |

<div align="center">
<img src="docs/images/modes-en.png" width="820" alt="Standard, programmer, converter and date modes">
<br><br>
<img src="docs/images/graph-en.png" width="820" alt="Graphing mode">
</div>

Also included: searchable history, light and dark themes, six accent colors, English and Turkish. Everything works offline.

## Usage

Type an expression as you would write it:

| Type | Result | |
|---|---|---|
| `0.1+0.2` | 0.3 | Decimals are exact |
| `200+10%` | 220 | Percent of the previous number |
| `2sqrt(9)` | 6 | Multiplication sign is optional |
| `r=5`, then `pi*r^2` | 78.5398… | Variables |
| `Ans/2` | 39.2699… | Continues from the last result |

| Shortcut | Action |
|---|---|
| `Enter` / `Esc` | Calculate / clear |
| `Ctrl+1` … `Ctrl+6` | Switch mode |
| `Ctrl+H` | History |
| `Ctrl+C` / `Ctrl+V` | Copy result / paste |

On macOS, use `⌘` instead of `Ctrl`.

## Building

Requires CMake 3.25+, Ninja, a C++20 compiler and Qt 6.9+. `QT_ROOT` is the folder of your Qt kit.

```bash
export QT_ROOT=~/Qt/6.12.1/macos
cmake --preset release
cmake --build --preset release
cmake --install build/release
```

The app is placed in the `dist` folder.

<details>
<summary><b>Android</b></summary>

Requires Android SDK 36, NDK 27 and JDK 17+. The resulting APK is unsigned.

```bash
~/Qt/6.12.1/android_arm64_v8a/bin/qt-cmake -S . -B build/android -G Ninja \
  -DQT_HOST_PATH=$HOME/Qt/6.12.1/macos -DCMAKE_BUILD_TYPE=Release \
  -DANDROID_SDK_ROOT=$ANDROID_SDK_ROOT -DANDROID_NDK_ROOT=$ANDROID_NDK_ROOT
cmake --build build/android --target apk
```

</details>

<details>
<summary><b>iOS</b></summary>

Requires macOS and Xcode. If the CMake files have changed, run the build twice.

```bash
~/Qt/6.12.1/ios_device/bin/qt-cmake -S . -B build/ios \
  -DQT_HOST_PATH=$HOME/Qt/6.12.1/macos -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM=<TEAM_ID>
cmake --build build/ios --config Release
```

For the simulator, use the `ios_simulator_arm64` kit and add `-DCMAKE_OSX_SYSROOT=iphonesimulator`.

</details>

## Architecture

```
app                 entry point and platform files
 ├─ ui              QML interface
 ├─ infrastructure  storage: JSON files, settings
 └─ application     controllers and models
      └─ core       calculation engine, pure C++ without Qt
```

Dependencies only point inwards, so the calculation engine knows nothing about the interface.

## License

[MIT](LICENSE). The packages include Qt, which is licensed under the [LGPLv3](https://doc.qt.io/qt-6/lgpl.html).
