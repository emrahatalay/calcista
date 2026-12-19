<div align="center">

<img src="app/icons/app-icon.png" width="96" alt="">

# Hesap Makinesi

Windows, macOS, Linux, Android ve iOS için modern bir hesap makinesi.<br>Tek kod tabanıyla, Qt 6 ve C++20 ile yazıldı.

[![Build](https://github.com/emrahatalay/my-calculator/actions/workflows/build.yml/badge.svg)](https://github.com/emrahatalay/my-calculator/actions/workflows/build.yml)
[![Release](https://img.shields.io/github/v/release/emrahatalay/my-calculator)](https://github.com/emrahatalay/my-calculator/releases/latest)
[![License](https://img.shields.io/github/license/emrahatalay/my-calculator)](LICENSE)

[English](README.md) | **Türkçe**

<img src="docs/images/hero-tr.png" width="820" alt="Bilimsel mod ve geçmiş">

</div>

## İndir

| Sistem | Intel / AMD (x64) | ARM64 |
|---|---|---|
| **Windows** 10 (1809+), 11 | [x64 .zip](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-Windows-x64.zip) | [ARM64 .zip (Windows 11)](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-Windows-arm64.zip) |
| **macOS** 14.4+ | [Intel .dmg](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-macOS-x64.dmg) | [Apple M serisi .dmg](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-macOS-arm64.dmg) |
| **Linux** (Ubuntu 24.04+) | [x64 .tar.gz](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-Linux-x64.tar.gz) | [ARM64 .tar.gz](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-Linux-arm64.tar.gz) |
| **Android** 9+ | – | [ARM64 .apk](https://github.com/emrahatalay/my-calculator/releases/latest/download/Calculator-Android-arm64.apk) |

- **Windows:** zip'i aç, `bin\Calculator.exe` dosyasını çalıştır. SmartScreen çıkarsa *Ek bilgi → Yine de çalıştır* de.
- **macOS:** uygulamayı Applications klasörüne sürükle. Apple onayından geçmediği için ilk açılış engellenir; *Sistem Ayarları → Gizlilik ve Güvenlik → Yine de Aç* ile izin ver.
- **Linux:** arşivi aç, `bin/Calculator` dosyasını çalıştır. Açılmazsa eksik sistem kitaplıklarını kur:
  `sudo apt install libopengl0 libegl1 libxcb-cursor0 libxcb-icccm4 libxcb-keysyms1 libxcb-shape0 libxkbcommon-x11-0`
- **iOS:** hazır paket yok; aşağıdaki adımlarla Xcode ile derlenir.

## Özellikler

| Mod | Ne yapar |
|---|---|
| **Standart** | İfadeyi bütün olarak yazma, canlı önizleme, yüzde, bellek tuşları |
| **Bilimsel** | Trigonometri, logaritma, üs, faktöriyel, kombinasyon; DEG / RAD / GRAD |
| **Programcı** | HEX, DEC, OCT ve BIN yan yana, 8–64 bit, bit işlemleri, bit düzenleme |
| **Grafik** | Aynı anda birden çok fonksiyon, kaydırma, yakınlaştırma, değer okuma |
| **Birim çevirici** | Uzunluk ve sıcaklıktan veri ve basınca 12 kategori |
| **Tarih** | İki tarih arası fark, tarihe süre ekleme ve çıkarma |

<div align="center">
<img src="docs/images/modes-tr.png" width="820" alt="Standart, programcı, birim çevirici ve tarih modları">
<br><br>
<img src="docs/images/graph-tr.png" width="820" alt="Grafik modu">
</div>

Ayrıca: aranabilir geçmiş, açık ve koyu tema, altı vurgu rengi, Türkçe ve İngilizce. Her şey internetsiz çalışır.

## Kullanım

İfadeyi kâğıda yazar gibi yaz:

| Yaz | Sonuç | |
|---|---|---|
| `0,1+0,2` | 0,3 | Ondalıklar kesindir |
| `200+10%` | 220 | Önceki sayının yüzdesi |
| `2sqrt(9)` | 6 | Çarpı işareti isteğe bağlı |
| `r=5`, sonra `pi*r^2` | 78,5398… | Değişkenler |
| `Ans/2` | 39,2699… | Son sonuçtan devam eder |

| Kısayol | İşlem |
|---|---|
| `Enter` / `Esc` | Hesapla / temizle |
| `Ctrl+1` … `Ctrl+6` | Mod değiştir |
| `Ctrl+H` | Geçmiş |
| `Ctrl+C` / `Ctrl+V` | Sonucu kopyala / yapıştır |

macOS'ta `Ctrl` yerine `⌘` kullanılır.

## Derleme

CMake 3.25+, Ninja, C++20 derleyicisi ve Qt 6.9+ gerekir. `QT_ROOT`, Qt kitinin klasörüdür.

```bash
export QT_ROOT=~/Qt/6.12.1/macos
cmake --preset release
cmake --build --preset release
cmake --install build/release
```

Uygulama `dist` klasörüne çıkar.

<details>
<summary><b>Android</b></summary>

Android SDK 36, NDK 27 ve JDK 17+ gerekir. Çıkan APK imzasızdır.

```bash
~/Qt/6.12.1/android_arm64_v8a/bin/qt-cmake -S . -B build/android -G Ninja \
  -DQT_HOST_PATH=$HOME/Qt/6.12.1/macos -DCMAKE_BUILD_TYPE=Release \
  -DANDROID_SDK_ROOT=$ANDROID_SDK_ROOT -DANDROID_NDK_ROOT=$ANDROID_NDK_ROOT
cmake --build build/android --target apk
```

</details>

<details>
<summary><b>iOS</b></summary>

macOS ve Xcode gerekir. CMake dosyaları değiştiyse derlemeyi iki kez çalıştır.

```bash
~/Qt/6.12.1/ios_device/bin/qt-cmake -S . -B build/ios \
  -DQT_HOST_PATH=$HOME/Qt/6.12.1/macos -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM=<TEAM_ID>
cmake --build build/ios --config Release
```

Simülatör için `ios_simulator_arm64` kitini kullan ve `-DCMAKE_OSX_SYSROOT=iphonesimulator` ekle.

</details>

## Mimari

```
app                 başlangıç noktası ve platform dosyaları
 ├─ ui              QML arayüzü
 ├─ infrastructure  saklama: JSON dosyaları, ayarlar
 └─ application     denetleyiciler ve modeller
      └─ core       hesaplama motoru, Qt'den bağımsız saf C++
```

Bağımlılıklar yalnızca içeriye doğrudur; hesaplama motoru arayüzden habersizdir.

## Lisans

[MIT](LICENSE). Paketler, [LGPLv3](https://doc.qt.io/qt-6/lgpl.html) lisanslı Qt'yi içerir.
