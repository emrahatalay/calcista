#pragma once

#include <exception>

namespace calc::core {

enum class ErrorCode {
    Syntax,
    Incomplete,
    TooLong,
    UnknownName,
    WrongArgumentCount,
    ReservedName,
    DivisionByZero,
    Domain,
    Overflow,
    IntegerRequired,
    InvalidDigit,
};

/// Çekirdeğin dışarıya verdiği tek hata türü. Kullanıcı metni içermez;
/// çeviri üst katmanın işidir.
class CalcError final : public std::exception {
public:
    explicit CalcError(ErrorCode code) noexcept : m_code(code) {}

    [[nodiscard]] ErrorCode code() const noexcept { return m_code; }
    [[nodiscard]] const char *what() const noexcept override { return "calculation error"; }

private:
    ErrorCode m_code;
};

} // namespace calc::core
