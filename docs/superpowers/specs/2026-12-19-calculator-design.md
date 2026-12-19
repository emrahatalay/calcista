# Hesap makinesi: tasarım

**Amaç:** Windows, macOS ve Linux'ta çalışan, istenirse Android ve iOS'a da derlenen, modern arayüzlü, çok seçenekli ve temiz mimarili bir hesap makinesi.

**Durum:** Onaylandı (2026-12-19).

## Kapsam
- Modlar: Standart, Bilimsel, Programcı (HEX/DEC/OCT/BIN, bit işlemleri), Grafik, Birim çevirici, Tarih.
- İfade bütün olarak yazılır, sonuç yazarken görünür. Ondalık hesap: `0,1+0,2 = 0,3`.
- Aranabilir kalıcı geçmiş, bellek tuşları, değişkenler, kopyala/yapıştır, tam klavye desteği.
- Açık/koyu/sistem teması, vurgu rengi, Türkçe ve İngilizce.
- Geniş ekranda geçmiş yanda, dar ekranda alttan açılır.

**Kapsam dışı:** döviz kuru, hesap açma, bulut eşitleme, ağ erişimi, otomatik test (kullanıcı tercihi).

## Yaklaşımlar
| Yaklaşım | Artı / eksi |
|---|---|
| **Qt Quick (QML) + C++ çekirdek (seçildi)** | Tek arayüz kodu masaüstü ve mobilde çalışır |
| Qt Widgets | Masaüstünde olgun, dokunmatik ve mobilde zayıf |
| Platform başına ayrı arayüz | En yerel görünüm, beş kat bakım |

## Mimari
Bağımlılık yönü tek: `ui -> application -> core`, `infrastructure -> application`.
- `core`: saf C++20, Qt yok. Ondalık sayı, ayrıştırıcı, değerlendirici, programcı motoru, birimler, tarih.
- `application`: QObject denetleyicileri, modeller ve kayıt arayüzleri (port).
- `infrastructure`: portların JSON/QSettings uygulamaları.
- `ui`: QML. `app/main.cpp` bağımlılıkları birleştirir.

## Geliştirici kararları
- Ondalık sayı dış bağımlılık olmadan yazıldı: en az 73 basamak iç duyarlık, en fazla 32 basamak gösterim.
- `100+10%` = 110. `-2^2` = -4. Örtük çarpma normal çarpma önceliğindedir (`1/2π` = `(1/2)·π`).
- Bilimsel gösterim büyük `E` iledir; `e` Euler sabitidir.
- Argüman ayırıcı `;`.
