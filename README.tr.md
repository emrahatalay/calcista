# Hesap Makinesi

[English](README.md) | **Türkçe**

[![Build](https://github.com/emrahatalay/my-calculator/actions/workflows/build.yml/badge.svg)](https://github.com/emrahatalay/my-calculator/actions/workflows/build.yml)

Qt 6 ve C++20 ile yazılmış, Windows, macOS, Linux, Android ve iOS için tek kod tabanlı hesap makinesi.

## Özellikler

- **Standart ve bilimsel:** ifadeyi bütün olarak yazma, canlı önizleme, ondalıkta kesin sonuç (0,1 + 0,2 = 0,3), değişkenler (`r=5`), `Ans`, bellek tuşları
- **Programcı:** HEX/DEC/OCT/BIN, 8–64 bit, işaretli/işaretsiz, bit düzenleme
- **Grafik:** birden çok fonksiyon, kaydırma, yakınlaştırma, değer okuma
- **Birim çevirici:** 12 kategori
- **Tarih:** iki tarih arası fark, gün/ay/yıl ekleme ve çıkarma
- Aranabilir kalıcı geçmiş, açık/koyu tema, 6 vurgu rengi, Türkçe ve İngilizce, tam klavye desteği
- İnternet bağlantısı gerektirmez

## Mimari

```
app             başlangıç noktası, bağımlılıkların kurulması, platform dosyaları
 ├─ ui              QML arayüzü
 ├─ infrastructure  JSON dosyaları ve QSettings (arayüzleri uygular)
 └─ application     denetleyiciler, modeller, port arayüzleri
      └─ core           Qt'den bağımsız saf C++: Decimal, ayrıştırıcı, hesaplama
```

Bağımlılıklar yalnızca içeriye doğrudur; `core` hiçbir şeye, `application` yalnızca `core`'a bağlıdır.

## Derleme

Gerekenler: CMake 3.25+, Ninja, C++20 derleyicisi, Qt 6.9+ (6.12.1 ile denendi; Qt Declarative, Svg, Linguist Tools).

### Masaüstü

`QT_ROOT`, Qt kitinin klasörüdür (ör. `~/Qt/6.12.1/macos`, `C:\Qt\6.12.1\msvc2022_64`, `~/Qt/6.12.1/gcc_64`).

```bash
export QT_ROOT=~/Qt/6.12.1/macos
cmake --preset release -DCMAKE_INSTALL_PREFIX:PATH=dist
cmake --build --preset release
cmake --install build/release
```

### Android

Gerekenler: Android SDK 36, NDK 27, JDK 17+.

```bash
~/Qt/6.12.1/android_arm64_v8a/bin/qt-cmake -S . -B build/android -G Ninja \
  -DQT_HOST_PATH=$HOME/Qt/6.12.1/macos -DCMAKE_BUILD_TYPE=Release \
  -DANDROID_SDK_ROOT=$ANDROID_SDK_ROOT -DANDROID_NDK_ROOT=$ANDROID_NDK_ROOT
cmake --build build/android --target apk    # mağaza için: --target aab
```

Çıkan APK imzasızdır; dağıtmadan önce kendi anahtarınla imzala.

### iOS (macOS ve Xcode gerekir)

```bash
# Simülatör
~/Qt/6.12.1/ios_simulator_arm64/bin/qt-cmake -S . -B build/ios-simulator \
  -DQT_HOST_PATH=$HOME/Qt/6.12.1/macos -DCMAKE_OSX_SYSROOT=iphonesimulator
cmake --build build/ios-simulator --config Debug

# Cihaz
~/Qt/6.12.1/ios_device/bin/qt-cmake -S . -B build/ios \
  -DQT_HOST_PATH=$HOME/Qt/6.12.1/macos -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM=<TAKIM_KODU>
cmake --build build/ios --config Release
```

CMake dosyaları değiştiyse iOS derlemesini iki kez çalıştır: Xcode ilkinde projeyi yeniler.

## Çeviriler

```bash
cmake --build build/release --target update_translations
```

Ardından `i18n/MyCalculator_tr.ts` dosyasını düzenle.

## Yayınlamadan önce

- `io.github.mycalculator` yer tutucu bir kimliktir. Kendi kimliğinle değiştir: `app/CMakeLists.txt` ve `app/platform/android/AndroidManifest.xml`.
- Qt, LGPLv3 ile kullanılıyor. iOS'ta Qt statik bağlandığı için kapalı kaynak dağıtımda LGPL yükümlülüklerini ya da ticari lisansı değerlendir.

## Lisans

Kod [MIT lisansı](LICENSE) ile dağıtılır. Qt ayrı bir bileşendir ve kendi lisansına (LGPLv3) tabidir.
