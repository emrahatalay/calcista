#pragma once

#include "ExpressionEditor.h"

#include <calc/core/Decimal.h>

#include <QObject>
#include <QtQml/qqmlregistration.h>

namespace calc::app {

class AppSettings;
class HistoryModel;
class VariablesModel;

/// Standart ve bilimsel modların ortak denetleyicisi.
class CalculatorController : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Provided by AppContext")
    Q_PROPERTY(calc::app::ExpressionEditor *editor READ editor CONSTANT)
    Q_PROPERTY(QString preview READ preview NOTIFY previewChanged)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)
    Q_PROPERTY(QString lastExpression READ lastExpression NOTIFY lastExpressionChanged)
    Q_PROPERTY(bool showingResult READ showingResult NOTIFY lastExpressionChanged)
    Q_PROPERTY(bool hasMemory READ hasMemory NOTIFY memoryChanged)
    Q_PROPERTY(QString memory READ memory NOTIFY memoryChanged)

public:
    CalculatorController(AppSettings &settings, HistoryModel &history, VariablesModel &variables,
                         QObject *parent = nullptr);

    [[nodiscard]] ExpressionEditor *editor() { return &m_editor; }
    [[nodiscard]] QString preview() const { return m_preview; }
    [[nodiscard]] QString error() const { return m_error; }
    [[nodiscard]] QString lastExpression() const { return m_lastExpression; }
    [[nodiscard]] bool showingResult() const { return m_showingResult; }
    [[nodiscard]] bool hasMemory() const { return m_hasMemory; }
    [[nodiscard]] QString memory() const;

    /// Rakam, işleç ya da "sin(" gibi bir parça ekler. Sonuç gösterilirken
    /// işleçle başlayan girdi önceki sonucu (Ans) kullanır.
    Q_INVOKABLE void input(const QString &token);
    Q_INVOKABLE void evaluate();
    Q_INVOKABLE void clear();
    Q_INVOKABLE void backspace();
    /// İmleçteki sayının işaretini değiştirir.
    Q_INVOKABLE void negate();
    Q_INVOKABLE void memoryClear();
    Q_INVOKABLE void memoryRecall();
    Q_INVOKABLE void memoryAdd();
    Q_INVOKABLE void memorySubtract();
    Q_INVOKABLE void recallExpression(int historyRow);
    Q_INVOKABLE void recallResult(int historyRow);
    Q_INVOKABLE void insertVariable(const QString &name);
    /// İfade yalnızca atanabilir bir addan oluşuyorsa '=' atama anlamına gelir.
    Q_INVOKABLE bool canAssign() const;
    /// Ekrandaki değeri verilen adla saklar; ad geçersizse ya da değer yoksa false.
    Q_INVOKABLE bool storeVariable(const QString &name);
    Q_INVOKABLE void copyResult() const;
    Q_INVOKABLE void paste();

signals:
    void previewChanged();
    void errorChanged();
    void lastExpressionChanged();
    void memoryChanged();

private:
    struct Outcome {
        core::Decimal value;
        std::string assignTo;
    };

    [[nodiscard]] Outcome compute(const QString &displayText) const;
    [[nodiscard]] QString formatted(const core::Decimal &value, bool forEditing) const;
    [[nodiscard]] std::optional<core::Decimal> currentValue() const;
    void updatePreview();
    void setError(const QString &error);
    void leaveResultState();
    void startOver(const QString &text);

    AppSettings &m_settings;
    HistoryModel &m_history;
    VariablesModel &m_variables;
    ExpressionEditor m_editor;
    QString m_preview;
    QString m_error;
    QString m_lastExpression;
    core::Decimal m_answer;
    core::Decimal m_memory;
    bool m_hasMemory = false;
    bool m_showingResult = false;
};

} // namespace calc::app
