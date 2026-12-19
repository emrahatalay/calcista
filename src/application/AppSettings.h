#pragma once

#include "NumberLocale.h"

#include <calc/core/MathFunctions.h>
#include <calc/core/NumberFormatter.h>

#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace calc::app {

class SettingsStore;

/// Kullanıcı tercihleri. Her değişiklik anında kalıcı depoya yazılır.
class AppSettings : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Provided by AppContext")
    Q_PROPERTY(int theme READ theme WRITE setTheme NOTIFY changed)
    Q_PROPERTY(int accent READ accent WRITE setAccent NOTIFY changed)
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY changed)
    Q_PROPERTY(int decimalMode READ decimalMode WRITE setDecimalMode NOTIFY changed)
    Q_PROPERTY(int angleUnit READ angleUnit WRITE setAngleUnit NOTIFY changed)
    Q_PROPERTY(int notation READ notation WRITE setNotation NOTIFY changed)
    Q_PROPERTY(int precision READ precision WRITE setPrecision NOTIFY changed)
    Q_PROPERTY(int decimals READ decimals WRITE setDecimals NOTIFY changed)
    Q_PROPERTY(bool grouping READ grouping WRITE setGrouping NOTIFY changed)
    Q_PROPERTY(bool keepHistory READ keepHistory WRITE setKeepHistory NOTIFY changed)
    Q_PROPERTY(int page READ page WRITE setPage NOTIFY changed)
    Q_PROPERTY(QString effectiveLanguage READ effectiveLanguage NOTIFY changed)
    Q_PROPERTY(QString decimalSeparator READ decimalSeparator NOTIFY changed)
    Q_PROPERTY(QString argumentSeparator READ argumentSeparator NOTIFY changed)

public:
    enum Theme { SystemTheme, LightTheme, DarkTheme };
    Q_ENUM(Theme)
    enum DecimalMode { DecimalAuto, DecimalPoint, DecimalComma };
    Q_ENUM(DecimalMode)

    explicit AppSettings(SettingsStore &store, QObject *parent = nullptr);

    [[nodiscard]] int theme() const { return m_theme; }
    void setTheme(int value);
    [[nodiscard]] int accent() const { return m_accent; }
    void setAccent(int value);
    /// Boş: sistem dili.
    [[nodiscard]] QString language() const { return m_language; }
    void setLanguage(const QString &value);
    [[nodiscard]] int decimalMode() const { return m_decimalMode; }
    void setDecimalMode(int value);
    [[nodiscard]] int angleUnit() const { return m_angleUnit; }
    void setAngleUnit(int value);
    [[nodiscard]] int notation() const { return m_notation; }
    void setNotation(int value);
    /// Otomatik gösterimde en çok anlamlı basamak.
    [[nodiscard]] int precision() const { return m_precision; }
    void setPrecision(int value);
    /// Sabit, bilimsel ve mühendislik gösterimlerinde virgülden sonraki basamak.
    [[nodiscard]] int decimals() const { return m_decimals; }
    void setDecimals(int value);
    [[nodiscard]] bool grouping() const { return m_grouping; }
    void setGrouping(bool value);
    [[nodiscard]] bool keepHistory() const { return m_keepHistory; }
    void setKeepHistory(bool value);
    [[nodiscard]] int page() const { return m_page; }
    void setPage(int value);

    /// "tr" ya da "en"
    [[nodiscard]] QString effectiveLanguage() const;
    [[nodiscard]] QString decimalSeparator() const { return locale().decimalSeparator(); }
    [[nodiscard]] QString argumentSeparator() const { return locale().argumentSeparator(); }

    [[nodiscard]] NumberLocale locale() const;
    [[nodiscard]] core::AngleUnit coreAngleUnit() const;
    /// Sonuç ekranı için biçim. Düzenlenebilir metinde gruplama kapatılır.
    [[nodiscard]] core::NumberFormat numberFormat(bool forEditing = false) const;

signals:
    void changed();

private:
    void store(const char *key, const QVariant &value);

    SettingsStore &m_store;
    int m_theme;
    int m_accent;
    QString m_language;
    int m_decimalMode;
    int m_angleUnit;
    int m_notation;
    int m_precision;
    int m_decimals;
    bool m_grouping;
    bool m_keepHistory;
    int m_page;
};

} // namespace calc::app
