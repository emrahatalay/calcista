#include "calc/core/ProgrammerEngine.h"

#include "calc/core/CalcError.h"

#include <algorithm>
#include <array>
#include <utility>
#include <vector>

namespace calc::core {

namespace {

constexpr int kMaxDepth = 200;
constexpr std::size_t kMaxLength = 4096;

enum class Op { None, Add, Subtract, Multiply, Divide, Modulo, And, Or, Xor, Nand, Nor, Not,
                ShiftLeft, ShiftRight, RotateLeft, RotateRight, Open, Close, Number, End };

struct Token {
    Op op = Op::End;
    std::uint64_t value = 0;
};

constexpr std::array<std::pair<std::string_view, Op>, 9> kSymbols{{
    {"+", Op::Add}, {"-", Op::Subtract}, {"−", Op::Subtract}, {"*", Op::Multiply}, {"×", Op::Multiply},
    {"/", Op::Divide}, {"÷", Op::Divide}, {"(", Op::Open}, {")", Op::Close},
}};

constexpr std::array<std::pair<std::string_view, Op>, 11> kWords{{
    {"AND", Op::And}, {"OR", Op::Or}, {"XOR", Op::Xor}, {"NAND", Op::Nand}, {"NOR", Op::Nor},
    {"NOT", Op::Not}, {"MOD", Op::Modulo}, {"SHL", Op::ShiftLeft}, {"SHR", Op::ShiftRight},
    {"ROL", Op::RotateLeft}, {"ROR", Op::RotateRight},
}};

std::uint64_t maskFor(int bits)
{
    return bits >= 64 ? ~0ULL : (1ULL << bits) - 1;
}

std::int64_t signExtend(std::uint64_t value, int bits)
{
    const std::uint64_t sign = 1ULL << (bits - 1);
    return static_cast<std::int64_t>(((value & maskFor(bits)) ^ sign) - sign);
}

int digitValue(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return 99;
}

int precedence(Op op)
{
    switch (op) {
    case Op::Or:
    case Op::Nor:
        return 1;
    case Op::Xor:
        return 2;
    case Op::And:
    case Op::Nand:
        return 3;
    case Op::ShiftLeft:
    case Op::ShiftRight:
    case Op::RotateLeft:
    case Op::RotateRight:
        return 4;
    case Op::Add:
    case Op::Subtract:
        return 5;
    case Op::Multiply:
    case Op::Divide:
    case Op::Modulo:
        return 6;
    default:
        return 0;
    }
}

class Engine {
public:
    Engine(std::string_view input, int base, IntegerFormat format)
        : m_base(base), m_format(format), m_mask(maskFor(format.bits))
    {
        tokenize(input);
    }

    std::uint64_t run()
    {
        const std::uint64_t result = expression(1);
        if (current().op != Op::End)
            throw CalcError(ErrorCode::Syntax);
        return result & m_mask;
    }

private:
    [[nodiscard]] const Token &current() const { return m_tokens[m_position]; }

    void tokenize(std::string_view input)
    {
        if (input.size() > kMaxLength)
            throw CalcError(ErrorCode::TooLong);
        std::size_t i = 0;
        while (i < input.size()) {
            const std::string_view rest = input.substr(i);
            if (rest.front() == ' ') {
                ++i;
                continue;
            }
            const auto symbol = std::find_if(kSymbols.begin(), kSymbols.end(),
                                             [rest](const auto &s) { return rest.starts_with(s.first); });
            if (symbol != kSymbols.end()) {
                m_tokens.push_back({symbol->second, 0});
                i += symbol->first.size();
                continue;
            }
            std::string word;
            for (const char c : rest) {
                const char upper = (c >= 'a' && c <= 'z') ? static_cast<char>(c - 'a' + 'A') : c;
                if ((upper < 'A' || upper > 'Z') && (upper < '0' || upper > '9'))
                    break;
                word += upper;
            }
            if (word.empty())
                throw CalcError(ErrorCode::Syntax);
            m_tokens.push_back(wordToken(word));
            i += word.size();
        }
        m_tokens.push_back({});
    }

    [[nodiscard]] Token wordToken(const std::string &word) const
    {
        const auto known = std::find_if(kWords.begin(), kWords.end(),
                                        [&word](const auto &w) { return w.first == word; });
        if (known != kWords.end())
            return {known->second, 0};

        std::uint64_t value = 0;
        const auto base = static_cast<std::uint64_t>(m_base);
        for (const char c : word) {
            const int digit = digitValue(c);
            if (digit >= m_base)
                throw CalcError(ErrorCode::InvalidDigit);
            const auto d = static_cast<std::uint64_t>(digit);
            if (value > (m_mask - d) / base)
                throw CalcError(ErrorCode::Overflow);
            value = value * base + d;
        }
        return {Op::Number, value};
    }

    std::uint64_t expression(int minimum)
    {
        std::uint64_t left = operand();
        for (;;) {
            const Op op = current().op;
            const int level = precedence(op);
            if (level == 0 || level < minimum)
                return left;
            ++m_position;
            left = apply(op, left, expression(level + 1)) & m_mask;
        }
    }

    std::uint64_t operand()
    {
        if (++m_depth > kMaxDepth)
            throw CalcError(ErrorCode::TooLong);
        const std::uint64_t result = operandUnguarded();
        --m_depth;
        return result & m_mask;
    }

    std::uint64_t operandUnguarded()
    {
        const Token token = current();
        if (token.op == Op::End)
            throw CalcError(ErrorCode::Incomplete);
        ++m_position;
        switch (token.op) {
        case Op::Number:
            return token.value;
        case Op::Subtract:
            return 0ULL - operand();
        case Op::Add:
            return operand();
        case Op::Not:
            return ~operand();
        case Op::Open: {
            const std::uint64_t inner = expression(1);
            if (current().op == Op::Close)
                ++m_position;
            else if (current().op != Op::End)
                throw CalcError(ErrorCode::Syntax);
            return inner;
        }
        default:
            throw CalcError(ErrorCode::Syntax);
        }
    }

    [[nodiscard]] std::uint64_t divide(std::uint64_t a, std::uint64_t b, bool remainder) const
    {
        if (b == 0)
            throw CalcError(ErrorCode::DivisionByZero);
        if (!m_format.isSigned)
            return remainder ? a % b : a / b;
        const std::int64_t x = signExtend(a, m_format.bits);
        const std::int64_t y = signExtend(b, m_format.bits);
        if (y == -1) // INT64_MIN / -1 tanımsız davranıştır
            return remainder ? 0ULL : 0ULL - a;
        return static_cast<std::uint64_t>(remainder ? x % y : x / y);
    }

    [[nodiscard]] std::uint64_t shift(Op op, std::uint64_t a, std::uint64_t amount) const
    {
        const auto bits = static_cast<std::uint64_t>(m_format.bits);
        if (op == Op::RotateLeft || op == Op::RotateRight) {
            std::uint64_t n = amount % bits;
            if (op == Op::RotateRight)
                n = (bits - n) % bits;
            return n == 0 ? a : (a << n) | (a >> (bits - n));
        }
        if (op == Op::ShiftLeft)
            return amount >= bits ? 0ULL : a << amount;
        if (!m_format.isSigned)
            return amount >= bits ? 0ULL : a >> amount;
        return static_cast<std::uint64_t>(signExtend(a, m_format.bits) >> std::min<std::uint64_t>(amount, 63));
    }

    [[nodiscard]] std::uint64_t apply(Op op, std::uint64_t a, std::uint64_t b) const
    {
        switch (op) {
        case Op::Add:
            return a + b;
        case Op::Subtract:
            return a - b;
        case Op::Multiply:
            return a * b;
        case Op::Divide:
            return divide(a, b, false);
        case Op::Modulo:
            return divide(a, b, true);
        case Op::And:
            return a & b;
        case Op::Or:
            return a | b;
        case Op::Xor:
            return a ^ b;
        case Op::Nand:
            return ~(a & b);
        case Op::Nor:
            return ~(a | b);
        default:
            return shift(op, a, b);
        }
    }

    int m_base;
    IntegerFormat m_format;
    std::uint64_t m_mask;
    std::vector<Token> m_tokens;
    std::size_t m_position = 0;
    int m_depth = 0;
};

} // namespace

std::uint64_t evaluateInteger(std::string_view input, int base, IntegerFormat format)
{
    return Engine(input, base, format).run();
}

std::string formatInteger(std::uint64_t value, int base, IntegerFormat format)
{
    value &= maskFor(format.bits);
    bool negative = false;
    if (base == 10 && format.isSigned && signExtend(value, format.bits) < 0) {
        negative = true;
        value = (0ULL - value) & maskFor(format.bits);
    }
    std::string text;
    do {
        text += "0123456789ABCDEF"[value % static_cast<std::uint64_t>(base)];
        value /= static_cast<std::uint64_t>(base);
    } while (value != 0);
    std::reverse(text.begin(), text.end());
    return negative ? "−" + text : text;
}

} // namespace calc::core
