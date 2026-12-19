#pragma once

#include <QObject>
#include <QStringList>
#include <QtQml/qqmlregistration.h>

namespace calc::app {

class AppSettings;

class ConverterController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Provided by AppContext")
    Q_PROPERTY(QStringList categories READ categories NOTIFY languageChanged)
    Q_PROPERTY(int category READ category WRITE setCategory NOTIFY categoryChanged)
    Q_PROPERTY(QStringList units READ units NOTIFY categoryChanged)
    Q_PROPERTY(int fromUnit READ fromUnit WRITE setFromUnit NOTIFY resultChanged)
    Q_PROPERTY(int toUnit READ toUnit WRITE setToUnit NOTIFY resultChanged)
    Q_PROPERTY(QString input READ input WRITE setInput NOTIFY resultChanged)
    Q_PROPERTY(QString output READ output NOTIFY resultChanged)
    Q_PROPERTY(QString fromSymbol READ fromSymbol NOTIFY resultChanged)
    Q_PROPERTY(QString toSymbol READ toSymbol NOTIFY resultChanged)
    Q_PROPERTY(QString formula READ formula NOTIFY resultChanged)

public:
    explicit ConverterController(AppSettings &settings, QObject *parent = nullptr);

    [[nodiscard]] QStringList categories() const;
    [[nodiscard]] int category() const { return m_category; }
    void setCategory(int category);
    [[nodiscard]] QStringList units() const;
    [[nodiscard]] int fromUnit() const { return m_from; }
    void setFromUnit(int unit);
    [[nodiscard]] int toUnit() const { return m_to; }
    void setToUnit(int unit);
    [[nodiscard]] QString input() const { return m_input; }
    void setInput(const QString &input);
    [[nodiscard]] QString output() const { return m_output; }
    [[nodiscard]] QString fromSymbol() const;
    [[nodiscard]] QString toSymbol() const;
    /// "1 km = 1.000 m" gibi birim oranı.
    [[nodiscard]] QString formula() const { return m_formula; }

    Q_INVOKABLE void swap();
    /// Dil değişince QML'e yeni çevirileri duyurur.
    void retranslate() { emit languageChanged(); emit categoryChanged(); }

signals:
    void languageChanged();
    void categoryChanged();
    void resultChanged();

private:
    void recompute();

    AppSettings &m_settings;
    int m_category = 0;
    int m_from = 0;
    int m_to = 1;
    QString m_input = QStringLiteral("1");
    QString m_output;
    QString m_formula;
};

} // namespace calc::app
