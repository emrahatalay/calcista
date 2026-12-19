#include "ExpressionEditor.h"

#include <QRegularExpression>

#include <algorithm>

namespace calc::app {

void ExpressionEditor::setText(const QString &text)
{
    if (m_text != text) {
        m_text = text;
        emit textChanged();
    }
    setCursorPosition(static_cast<int>(m_text.size()));
}

void ExpressionEditor::setCursorPosition(int position)
{
    position = std::clamp(position, 0, static_cast<int>(m_text.size()));
    if (m_cursor != position) {
        m_cursor = position;
        emit cursorPositionChanged();
    }
}

void ExpressionEditor::insert(const QString &text)
{
    m_text.insert(m_cursor, text);
    m_cursor += static_cast<int>(text.size());
    emit textChanged();
    emit cursorPositionChanged();
}

void ExpressionEditor::backspace()
{
    if (m_cursor == 0)
        return;
    static const QRegularExpression unit(QStringLiteral("(?:[A-Za-z]{2,}\\d?\\($| [A-Z]+ $)"));
    const QString before = m_text.left(m_cursor);
    const QRegularExpressionMatch match = unit.match(before);
    const int length = match.hasMatch() ? static_cast<int>(match.capturedLength()) : 1;
    removeRange(m_cursor - length, m_cursor);
}

void ExpressionEditor::removeRange(int start, int end)
{
    start = std::clamp(start, 0, static_cast<int>(m_text.size()));
    end = std::clamp(end, start, static_cast<int>(m_text.size()));
    if (start == end)
        return;
    m_text.remove(start, end - start);
    m_cursor = start;
    emit textChanged();
    emit cursorPositionChanged();
}

void ExpressionEditor::clear()
{
    setText({});
}

} // namespace calc::app
