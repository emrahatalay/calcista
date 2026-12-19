#pragma once

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

namespace calc::app {

/// İfade metni ve imleç. Tuşlar ve klavye aynı yoldan geçer.
class ExpressionEditor : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("Provided by the controllers")
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(int cursorPosition READ cursorPosition WRITE setCursorPosition NOTIFY cursorPositionChanged)

public:
    using QObject::QObject;

    [[nodiscard]] QString text() const { return m_text; }
    void setText(const QString &text);
    [[nodiscard]] int cursorPosition() const { return m_cursor; }
    void setCursorPosition(int position);

    Q_INVOKABLE void insert(const QString &text);
    /// İmleçten önceki "sin(" ya da " AND " gibi birimleri tek seferde siler.
    Q_INVOKABLE void backspace();
    Q_INVOKABLE void removeRange(int start, int end);
    Q_INVOKABLE void clear();

signals:
    void textChanged();
    void cursorPositionChanged();

private:
    QString m_text;
    int m_cursor = 0;
};

} // namespace calc::app
