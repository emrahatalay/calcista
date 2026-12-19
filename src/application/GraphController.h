#pragma once

#include <calc/core/Ast.h>
#include <calc/core/Evaluator.h>

#include <QObject>
#include <QStringList>
#include <QtQml/qqmlregistration.h>

#include <memory>
#include <vector>

namespace calc::app {

class AppSettings;
class VariablesModel;

/// Çizilecek fonksiyonlar. Her ifade x değişkenine bağlı yazılır: "x^2", "y = sin(x)".
class GraphController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Provided by AppContext")
    Q_PROPERTY(QStringList expressions READ expressions NOTIFY expressionsChanged)
    Q_PROPERTY(QStringList errors READ errors NOTIFY expressionsChanged)
    Q_PROPERTY(int count READ count NOTIFY expressionsChanged)
    /// Grafikte alışılmış olan radyandır; hesap makinesi ayarından bağımsızdır.
    Q_PROPERTY(bool radians READ radians WRITE setRadians NOTIFY plotChanged)
    Q_PROPERTY(int maxCount READ maxCount CONSTANT)

public:
    GraphController(AppSettings &settings, VariablesModel &variables, QObject *parent = nullptr);

    [[nodiscard]] QStringList expressions() const { return m_expressions; }
    [[nodiscard]] QStringList errors() const { return m_errors; }
    [[nodiscard]] int count() const { return static_cast<int>(m_expressions.size()); }
    [[nodiscard]] static int maxCount() { return 5; }

    [[nodiscard]] bool radians() const { return m_radians; }
    void setRadians(bool radians);

    Q_INVOKABLE void setExpression(int index, const QString &text);
    Q_INVOKABLE void add();
    Q_INVOKABLE void remove(int index);

    /// Tanımsız noktada NaN.
    [[nodiscard]] double valueAt(int index, double x) const;
    [[nodiscard]] bool isPlottable(int index) const;

signals:
    void expressionsChanged();
    /// Açı birimi ya da değişkenler değişince eğriler yeniden çizilmeli.
    void plotChanged();

private:
    void compile(int index);

    AppSettings &m_settings;
    VariablesModel &m_variables;
    bool m_radians = true;
    QStringList m_expressions;
    QStringList m_errors;
    std::vector<std::shared_ptr<const core::Node>> m_compiled;
};

} // namespace calc::app
