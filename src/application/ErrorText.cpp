#include "ErrorText.h"

#include <QCoreApplication>

namespace calc::app {

namespace {

const char *sourceText(core::ErrorCode code)
{
    switch (code) {
    case core::ErrorCode::Syntax:
        return QT_TRANSLATE_NOOP("Errors", "Invalid expression");
    case core::ErrorCode::Incomplete:
        return QT_TRANSLATE_NOOP("Errors", "Incomplete expression");
    case core::ErrorCode::TooLong:
        return QT_TRANSLATE_NOOP("Errors", "Expression is too long");
    case core::ErrorCode::UnknownName:
        return QT_TRANSLATE_NOOP("Errors", "Unknown name");
    case core::ErrorCode::WrongArgumentCount:
        return QT_TRANSLATE_NOOP("Errors", "Wrong number of arguments");
    case core::ErrorCode::ReservedName:
        return QT_TRANSLATE_NOOP("Errors", "This name is reserved");
    case core::ErrorCode::DivisionByZero:
        return QT_TRANSLATE_NOOP("Errors", "Cannot divide by zero");
    case core::ErrorCode::Domain:
        return QT_TRANSLATE_NOOP("Errors", "Undefined result");
    case core::ErrorCode::Overflow:
        return QT_TRANSLATE_NOOP("Errors", "Result is too large");
    case core::ErrorCode::IntegerRequired:
        return QT_TRANSLATE_NOOP("Errors", "Whole number required");
    case core::ErrorCode::InvalidDigit:
        return QT_TRANSLATE_NOOP("Errors", "Digit not valid in this base");
    }
    return QT_TRANSLATE_NOOP("Errors", "Invalid expression");
}

} // namespace

QString errorText(core::ErrorCode code)
{
    return QCoreApplication::translate("Errors", sourceText(code));
}

} // namespace calc::app
