#pragma once

#include "calc/core/Decimal.h"

#include <string>
#include <string_view>
#include <vector>

namespace calc::core {

enum class TokenType {
    Number,
    Identifier,
    Plus,
    Minus,
    Multiply,
    Divide,
    Modulo,
    Power,
    Root,
    Factorial,
    Percent,
    LeftParen,
    RightParen,
    Separator,
    Assign,
    End,
};

struct Token {
    TokenType type = TokenType::End;
    std::string text;
    Decimal value;
};

/// Kanonik ifadeyi (ondalık '.', argüman ayırıcı ';') sembollere ayırır.
std::vector<Token> tokenize(std::string_view input);

} // namespace calc::core
