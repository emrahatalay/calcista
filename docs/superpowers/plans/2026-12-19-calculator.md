# Hesap makinesi uygulama planı

**Goal:** Qt 6 / QML ile beş platforma derlenebilen gelişmiş hesap makinesi.
**Spec:** `docs/superpowers/specs/2026-12-19-calculator-design.md`
**Tech Stack:** C++20, Qt 6.12, QML, CMake, Ninja.

**Kısıtlar:** `core` Qt içermez. Test yazılmaz; doğrulama uygulamayı çalıştırarak ve sonuçları bilinen değerlerle karşılaştırarak yapılır. Commit yalnız kullanıcı isterse atılır.

- [x] 1. `src/core`: `Decimal`, `MathFunctions`, `Lexer`, `Parser`, `Evaluator`, `NumberFormatter`, `ProgrammerEngine`, `UnitConverter`, `DateCalculator`
- [x] 2. `src/application`: portlar, `ExpressionEditor`, denetleyiciler, geçmiş ve değişken modelleri
- [x] 3. `src/infrastructure`: JSON geçmiş, değişken ve QSettings ayar deposu
- [x] 4. `src/ui`: tema, bileşenler, altı sayfa, geçmiş ve ayarlar
- [x] 5. macOS'ta çalıştır; açık/koyu, dar/geniş, TR/EN kontrol et
- [x] 6. iOS simülatörü ve Android emülatöründe dene
- [x] 7. GitHub Actions ve README

**Dikkat edilecekler:** eksik parantez, sıfıra bölme, `tan(90°)`, devasa üsler (`9^9^9`), yarım ifade yazarken hata gösterilmemesi, virgül/nokta yapıştırma.
