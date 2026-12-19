#include "calc/core/Lexer.h"

#include "calc/core/CalcError.h"

#include <algorithm>
#include <array>
#include <utility>

namespace calc::core {

namespace {

constexpr std::size_t kMaxLength = 4096;

using Symbol = std::pair<std::string_view, TokenType>;

constexpr std::array<Symbol, 18> kSymbols{{
    {"+", TokenType::Plus},       {"-", TokenType::Minus},     {"−", TokenType::Minus},
    {"*", TokenType::Multiply},   {"×", TokenType::Multiply},  {"·", TokenType::Multiply},
    {"/", TokenType::Divide},     {"÷", TokenType::Divide},    {"^", TokenType::Power},
    {"√", TokenType::Root},       {"!", TokenType::Factorial}, {"%", TokenType::Percent},
    {"(", TokenType::LeftParen},  {")", TokenType::RightParen}, {";", TokenType::Separator},
    {"=", TokenType::Assign},     {"π", TokenType::Identifier}, {"φ", TokenType::Identifier},
}};

bool isDigit(char c)
{
    return c >= '0' && c <= '9';
}

const Symbol *matchSymbol(std::string_view rest)
{
    const auto it = std::find_if(kSymbols.begin(), kSymbols.end(),
                                 [rest](const Symbol &s) { return rest.starts_with(s.first); });
    return it == kSymbols.end() ? nullptr : &*it;
}

/// ASCII harf, '_' ve bilinen semboller dışındaki UTF-8 baytları (ör. ş, ğ).
bool isNameStart(std::string_view rest)
{
    const char c = rest.front();
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_')
        return true;
    return static_cast<unsigned char>(c) >= 0x80 && matchSymbol(rest) == nullptr;
}

std::size_t numberLength(std::string_view s)
{
    std::size_t i = 0;
    while (i < s.size() && (isDigit(s[i]) || s[i] == '.'))
        ++i;
    if (i < s.size() && s[i] == 'E') {
        std::size_t j = i + 1;
        if (s.substr(j).starts_with("−"))
            j += std::string_view("−").size();
        else if (j < s.size() && (s[j] == '+' || s[j] == '-'))
            ++j;
        if (j == s.size())
            throw CalcError(ErrorCode::Incomplete);
        if (isDigit(s[j])) {
            while (j < s.size() && isDigit(s[j]))
                ++j;
            i = j;
        }
    }
    return i;
}

Token numberToken(std::string_view text)
{
    std::string ascii(text);
    if (const auto minus = ascii.find("−"); minus != std::string::npos)
        ascii.replace(minus, std::string_view("−").size(), "-");
    const auto value = Decimal::parse(ascii);
    if (!value)
        throw CalcError(ErrorCode::Syntax);
    return {TokenType::Number, std::move(ascii), *value};
}

} // namespace

std::vector<Token> tokenize(std::string_view input)
{
    if (input.size() > kMaxLength)
        throw CalcError(ErrorCode::TooLong);

    std::vector<Token> tokens;
    std::size_t i = 0;
    while (i < input.size()) {
        const std::string_view rest = input.substr(i);
        const char c = rest.front();
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            ++i;
        } else if (isDigit(c) || c == '.') {
            const std::size_t length = numberLength(rest);
            tokens.push_back(numberToken(rest.substr(0, length)));
            i += length;
        } else if (const Symbol *symbol = matchSymbol(rest)) {
            tokens.push_back({symbol->second, std::string(symbol->first), {}});
            i += symbol->first.size();
        } else if (isNameStart(rest)) {
            std::size_t length = 1;
            while (length < rest.size() && (isDigit(rest[length]) || isNameStart(rest.substr(length))))
                ++length;
            std::string name(rest.substr(0, length));
            const TokenType type = name == "mod" ? TokenType::Modulo : TokenType::Identifier;
            tokens.push_back({type, std::move(name), {}});
            i += length;
        } else {
            throw CalcError(ErrorCode::Syntax);
        }
    }
    tokens.push_back({});
    return tokens;
}

} // namespace calc::core
