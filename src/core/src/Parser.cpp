#include "calc/core/Parser.h"

#include "calc/core/CalcError.h"
#include "calc/core/Evaluator.h"
#include "calc/core/Lexer.h"

#include <utility>

namespace calc::core {

namespace {

using NodePtr = std::unique_ptr<Node>;

constexpr int kMaxDepth = 200;

NodePtr makeNode(NodeKind kind, NodePtr first, NodePtr second = nullptr)
{
    auto node = std::make_unique<Node>();
    node->kind = kind;
    node->children.push_back(std::move(first));
    if (second)
        node->children.push_back(std::move(second));
    return node;
}

class Parser {
public:
    explicit Parser(std::vector<Token> tokens) : m_tokens(std::move(tokens)) {}

    Statement statement()
    {
        Statement result;
        if (current().type == TokenType::Identifier && m_tokens[m_position + 1].type == TokenType::Assign) {
            result.assignTo = current().text;
            if (isReservedName(result.assignTo))
                throw CalcError(ErrorCode::ReservedName);
            m_position += 2;
        }
        result.root = additive();
        if (current().type != TokenType::End)
            throw CalcError(ErrorCode::Syntax);
        return result;
    }

private:
    class DepthGuard {
    public:
        explicit DepthGuard(int &depth) : m_depth(depth)
        {
            if (++m_depth > kMaxDepth) {
                --m_depth;
                throw CalcError(ErrorCode::TooLong);
            }
        }
        ~DepthGuard() { --m_depth; }
        DepthGuard(const DepthGuard &) = delete;
        DepthGuard &operator=(const DepthGuard &) = delete;

    private:
        int &m_depth;
    };

    [[nodiscard]] const Token &current() const { return m_tokens[m_position]; }

    bool accept(TokenType type)
    {
        if (current().type != type)
            return false;
        ++m_position;
        return true;
    }

    /// Satır sonundaki eksik parantez hata sayılmaz.
    void closeParen()
    {
        if (!accept(TokenType::RightParen) && current().type != TokenType::End)
            throw CalcError(ErrorCode::Syntax);
    }

    NodePtr additive()
    {
        NodePtr left = multiplicative();
        for (;;) {
            if (accept(TokenType::Plus))
                left = makeNode(NodeKind::Add, std::move(left), multiplicative());
            else if (accept(TokenType::Minus))
                left = makeNode(NodeKind::Subtract, std::move(left), multiplicative());
            else
                return left;
        }
    }

    [[nodiscard]] bool startsImplicitFactor() const
    {
        switch (current().type) {
        case TokenType::Identifier:
        case TokenType::LeftParen:
        case TokenType::Root:
            return true;
        case TokenType::Number:
            return m_tokens[m_position - 1].type != TokenType::Number;
        default:
            return false;
        }
    }

    NodePtr multiplicative()
    {
        NodePtr left = unary();
        for (;;) {
            if (accept(TokenType::Multiply))
                left = makeNode(NodeKind::Multiply, std::move(left), unary());
            else if (accept(TokenType::Divide))
                left = makeNode(NodeKind::Divide, std::move(left), unary());
            else if (accept(TokenType::Modulo))
                left = makeNode(NodeKind::Modulo, std::move(left), unary());
            else if (startsImplicitFactor())
                left = makeNode(NodeKind::Multiply, std::move(left), power());
            else
                return left;
        }
    }

    NodePtr unary()
    {
        const DepthGuard guard(m_depth);
        if (accept(TokenType::Minus))
            return makeNode(NodeKind::Negate, unary());
        if (accept(TokenType::Plus))
            return unary();
        return power();
    }

    NodePtr power()
    {
        NodePtr base = postfix();
        if (accept(TokenType::Power))
            return makeNode(NodeKind::Power, std::move(base), unary());
        return base;
    }

    NodePtr postfix()
    {
        const DepthGuard guard(m_depth);
        if (accept(TokenType::Root)) {
            auto node = makeNode(NodeKind::Function, postfix());
            node->name = "sqrt";
            return node;
        }
        NodePtr operand = primary();
        for (;;) {
            if (accept(TokenType::Factorial))
                operand = makeNode(NodeKind::Factorial, std::move(operand));
            else if (accept(TokenType::Percent))
                operand = makeNode(NodeKind::Percent, std::move(operand));
            else
                return operand;
        }
    }

    NodePtr primary()
    {
        const Token token = current();
        switch (token.type) {
        case TokenType::Number: {
            ++m_position;
            auto node = std::make_unique<Node>();
            node->value = token.value;
            return node;
        }
        case TokenType::Identifier:
            ++m_position;
            return identifier(token.text);
        case TokenType::LeftParen: {
            ++m_position;
            NodePtr inner = additive();
            closeParen();
            return inner;
        }
        case TokenType::End:
            throw CalcError(ErrorCode::Incomplete);
        default:
            throw CalcError(ErrorCode::Syntax);
        }
    }

    NodePtr identifier(const std::string &name)
    {
        auto node = std::make_unique<Node>();
        node->name = name;
        node->kind = NodeKind::Variable;
        if (!isFunctionName(name)) // "x(2+1)" örtük çarpmadır
            return node;

        node->kind = NodeKind::Function;
        if (!accept(TokenType::LeftParen))
            throw CalcError(current().type == TokenType::End ? ErrorCode::Incomplete : ErrorCode::Syntax);
        do {
            node->children.push_back(additive());
        } while (accept(TokenType::Separator));
        closeParen();
        return node;
    }

    std::vector<Token> m_tokens;
    std::size_t m_position = 0;
    int m_depth = 0;
};

} // namespace

Statement parse(std::string_view input)
{
    return Parser(tokenize(input)).statement();
}

} // namespace calc::core
