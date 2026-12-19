#pragma once

#include <calc/core/NumberFormatter.h>

#include <QChar>
#include <QString>

namespace calc::app {

/// Kullanıcının gördüğü sayı yazımı ile çekirdeğin kanonik yazımı arasında çeviri yapar.
/// Ondalık virgül kullanılan dillerde argüman ayırıcı ';', aksi halde ','.
class NumberLocale {
public:
    explicit NumberLocale(QChar decimalSeparator = QLatin1Char('.'));

    [[nodiscard]] QChar decimalSeparator() const { return m_decimal; }
    [[nodiscard]] QChar argumentSeparator() const;
    [[nodiscard]] QChar groupSeparator() const;

    [[nodiscard]] QString toCanonical(const QString &text) const;
    [[nodiscard]] QString toDisplay(const QString &canonical) const;
    [[nodiscard]] core::NumberFormat format(core::Notation notation, int precision, bool grouping) const;

private:
    QChar m_decimal;
};

} // namespace calc::app
