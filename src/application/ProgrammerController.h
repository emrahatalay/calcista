#pragma once

#include "ExpressionEditor.h"

#include <QObject>
#include <QtQml/qqmlregistration.h>

#include <cstdint>

namespace calc::app {

class AppSettings;

/// Tamsayı ifadeleri seçili tabanda yazılır; değer dört tabanda canlı gösterilir.
class ProgrammerController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Provided by AppContext")
    Q_PROPERTY(calc::app::ExpressionEditor *editor READ editor CONSTANT)
    Q_PROPERTY(int base READ base WRITE setBase NOTIFY formatChanged)
    Q_PROPERTY(int bits READ bits WRITE setBits NOTIFY formatChanged)
    Q_PROPERTY(bool isSigned READ isSigned WRITE setSigned NOTIFY formatChanged)
    Q_PROPERTY(QString hex READ hex NOTIFY valueChanged)
    Q_PROPERTY(QString dec READ dec NOTIFY valueChanged)
    Q_PROPERTY(QString oct READ oct NOTIFY valueChanged)
    Q_PROPERTY(QString bin READ bin NOTIFY valueChanged)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)

public:
    explicit ProgrammerController(AppSettings &settings, QObject *parent = nullptr);

    [[nodiscard]] ExpressionEditor *editor() { return &m_editor; }
    [[nodiscard]] int base() const { return m_base; }
    void setBase(int base);
    [[nodiscard]] int bits() const { return m_bits; }
    void setBits(int bits);
    [[nodiscard]] bool isSigned() const { return m_signed; }
    void setSigned(bool isSigned);

    [[nodiscard]] QString hex() const { return grouped(16, 4); }
    [[nodiscard]] QString dec() const { return grouped(10, 3); }
    [[nodiscard]] QString oct() const { return grouped(8, 3); }
    [[nodiscard]] QString bin() const { return grouped(2, 4); }
    [[nodiscard]] QString error() const { return m_error; }

    Q_INVOKABLE void input(const QString &token);
    Q_INVOKABLE void evaluate();
    Q_INVOKABLE void clear();
    Q_INVOKABLE void backspace();
    Q_INVOKABLE bool isDigitEnabled(const QString &digit) const;
    Q_INVOKABLE bool bit(int index) const;
    Q_INVOKABLE void toggleBit(int index);
    Q_INVOKABLE void copy(int base) const;

signals:
    void formatChanged();
    void valueChanged();
    void errorChanged();

private:
    [[nodiscard]] QString formatted(int base) const;
    [[nodiscard]] QString grouped(int base, int group) const;
    void recompute();
    void showValue();
    void setError(const QString &error);

    AppSettings &m_settings;
    ExpressionEditor m_editor;
    std::uint64_t m_value = 0;
    int m_base = 10;
    int m_bits = 64;
    bool m_signed = true;
    bool m_showingResult = false;
    QString m_error;
};

} // namespace calc::app
