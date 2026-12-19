#include "calc/core/Evaluator.h"

#include "calc/core/CalcError.h"

#include <algorithm>
#include <cmath>
#include <numbers>
#include <functional>
#include <limits>

namespace calc::core {

namespace {

constexpr int kMaxExponent = 1'000'000;
/// floor/ceil gibi adımlardan önce 1/3×3 = 0,999… artığını gidermek için.
constexpr int kStableDigits = 60;

using Arguments = std::vector<Decimal>;

struct Function {
    std::size_t minArguments;
    std::size_t maxArguments;
    std::function<Decimal(const Arguments &, AngleUnit)> call;
};

using Unary = Decimal (*)(const Decimal &);
using Angular = Decimal (*)(const Decimal &, AngleUnit);
using Binary = Decimal (*)(const Decimal &, const Decimal &);

Function unary(Unary f)
{
    return {1, 1, [f](const Arguments &a, AngleUnit) { return f(a[0]); }};
}

Function angular(Angular f)
{
    return {1, 1, [f](const Arguments &a, AngleUnit unit) { return f(a[0], unit); }};
}

Function binary(Binary f)
{
    return {2, 2, [f](const Arguments &a, AngleUnit) { return f(a[0], a[1]); }};
}

Function variadic(std::function<Decimal(const Arguments &)> f)
{
    return {1, std::numeric_limits<std::size_t>::max(),
            [f = std::move(f)](const Arguments &a, AngleUnit) { return f(a); }};
}

Decimal sum(const Arguments &values)
{
    Decimal total;
    for (const Decimal &v : values)
        total = math::add(total, v);
    return total;
}

Decimal roundTo(const Arguments &a, AngleUnit)
{
    if (a.size() == 1)
        return a[0].roundedTo(kStableDigits).round();
    const auto places = a[1].toInt64();
    if (!places || std::abs(*places) > kMaxExponent)
        throw CalcError(ErrorCode::IntegerRequired);
    const int shift = static_cast<int>(*places);
    return a[0].roundedTo(kStableDigits).scaled10(shift).round().scaled10(-shift);
}

const std::map<std::string, Function, std::less<>> &functions()
{
    static const std::map<std::string, Function, std::less<>> table{
        {"sin", angular(math::sin)},
        {"cos", angular(math::cos)},
        {"tan", angular(math::tan)},
        {"asin", angular(math::asin)},
        {"acos", angular(math::acos)},
        {"atan", angular(math::atan)},
        {"sinh", unary(math::sinh)},
        {"cosh", unary(math::cosh)},
        {"tanh", unary(math::tanh)},
        {"asinh", unary(math::asinh)},
        {"acosh", unary(math::acosh)},
        {"atanh", unary(math::atanh)},
        {"ln", unary(math::ln)},
        {"log", {1, 2, [](const Arguments &a, AngleUnit) {
             return a.size() == 1 ? math::log10(a[0]) : math::log(a[0], a[1]);
         }}},
        {"log2", unary([](const Decimal &x) { return math::log(x, 2); })},
        {"exp", unary(math::exp)},
        {"sqrt", unary(math::sqrt)},
        {"cbrt", unary([](const Decimal &x) { return math::root(x, 3); })},
        {"root", binary(math::root)},
        {"abs", unary([](const Decimal &x) { return x.abs(); })},
        {"sign", unary([](const Decimal &x) { return Decimal(x.isZero() ? 0 : x.isNegative() ? -1 : 1); })},
        {"floor", unary([](const Decimal &x) { return x.roundedTo(kStableDigits).floor(); })},
        {"ceil", unary([](const Decimal &x) { return x.roundedTo(kStableDigits).ceil(); })},
        {"trunc", unary([](const Decimal &x) { return x.roundedTo(kStableDigits).trunc(); })},
        {"round", {1, 2, roundTo}},
        {"nCr", binary(math::combinations)},
        {"nPr", binary(math::permutations)},
        {"gcd", binary(math::gcd)},
        {"lcm", binary(math::lcm)},
        {"min", variadic([](const Arguments &a) { return *std::min_element(a.begin(), a.end()); })},
        {"max", variadic([](const Arguments &a) { return *std::max_element(a.begin(), a.end()); })},
        {"sum", variadic(sum)},
        {"avg", variadic([](const Arguments &a) {
             return sum(a) / Decimal(static_cast<long long>(a.size()));
         })},
    };
    return table;
}

const Decimal *findConstant(std::string_view name)
{
    static const VariableMap constants{
        {"π", math::pi()},
        {"pi", math::pi()},
        {"e", math::e()},
        {"φ", (Decimal(1) + math::sqrt(5)) / 2},
    };
    const auto it = constants.find(name);
    return it == constants.end() ? nullptr : &it->second;
}

Decimal checkRange(Decimal value)
{
    const int exponent = value.exponent10();
    if (exponent > kMaxExponent)
        throw CalcError(ErrorCode::Overflow);
    return exponent < -kMaxExponent ? Decimal{} : value;
}

Decimal callFunction(const Node &node, const EvaluationContext &context)
{
    const auto it = functions().find(node.name);
    if (it == functions().end())
        throw CalcError(ErrorCode::UnknownName);
    const Function &function = it->second;
    if (node.children.size() < function.minArguments || node.children.size() > function.maxArguments)
        throw CalcError(ErrorCode::WrongArgumentCount);

    Arguments arguments;
    arguments.reserve(node.children.size());
    for (const auto &child : node.children)
        arguments.push_back(evaluate(*child, context));
    return function.call(arguments, context.angleUnit);
}

Decimal variable(const std::string &name, const EvaluationContext &context)
{
    if (const Decimal *constant = findConstant(name))
        return *constant;
    const auto it = context.variables.find(name);
    if (it == context.variables.end())
        throw CalcError(ErrorCode::UnknownName);
    return it->second;
}

/// "100 + 10%" hesap makinesi alışkanlığıyla 110 eder.
Decimal addOrSubtract(const Node &node, const EvaluationContext &context)
{
    const Decimal left = evaluate(*node.children[0], context);
    const Node &rightNode = *node.children[1];
    Decimal right = evaluate(rightNode, context);
    if (rightNode.kind == NodeKind::Percent)
        right *= left;
    return math::add(left, node.kind == NodeKind::Add ? right : -right);
}

Decimal evaluateUnchecked(const Node &node, const EvaluationContext &context)
{
    const auto child = [&](std::size_t i) { return evaluate(*node.children[i], context); };
    switch (node.kind) {
    case NodeKind::Number:
        return node.value;
    case NodeKind::Variable:
        return variable(node.name, context);
    case NodeKind::Function:
        return callFunction(node, context);
    case NodeKind::Add:
    case NodeKind::Subtract:
        return addOrSubtract(node, context);
    case NodeKind::Multiply:
        return child(0) * child(1);
    case NodeKind::Divide:
        return child(0) / child(1);
    case NodeKind::Modulo:
        return math::mod(child(0), child(1));
    case NodeKind::Power:
        return math::pow(child(0), child(1));
    case NodeKind::Negate:
        return -child(0);
    case NodeKind::Factorial:
        return math::factorial(child(0));
    case NodeKind::Percent:
        return child(0).scaled10(-2);
    }
    throw CalcError(ErrorCode::Syntax);
}

} // namespace

Decimal evaluate(const Node &node, const EvaluationContext &context)
{
    return checkRange(evaluateUnchecked(node, context));
}

namespace {

double toRadians(double x, AngleUnit unit)
{
    switch (unit) {
    case AngleUnit::Degree:
        return x * std::numbers::pi / 180.0;
    case AngleUnit::Gradian:
        return x * std::numbers::pi / 200.0;
    case AngleUnit::Radian:
        break;
    }
    return x;
}

double fromRadians(double x, AngleUnit unit)
{
    return x / toRadians(1.0, unit);
}

double fastFunction(const std::string &name, const std::vector<double> &a, AngleUnit unit)
{
    using Fn = double (*)(double);
    static const std::map<std::string, Fn, std::less<>> plain{
        {"sinh", [](double v) { return std::sinh(v); }},   {"cosh", [](double v) { return std::cosh(v); }},
        {"tanh", [](double v) { return std::tanh(v); }},   {"asinh", [](double v) { return std::asinh(v); }},
        {"acosh", [](double v) { return std::acosh(v); }}, {"atanh", [](double v) { return std::atanh(v); }},
        {"ln", [](double v) { return std::log(v); }},      {"log2", [](double v) { return std::log2(v); }},
        {"exp", [](double v) { return std::exp(v); }},     {"sqrt", [](double v) { return std::sqrt(v); }},
        {"cbrt", [](double v) { return std::cbrt(v); }},   {"abs", [](double v) { return std::fabs(v); }},
        {"floor", [](double v) { return std::floor(v); }}, {"ceil", [](double v) { return std::ceil(v); }},
        {"trunc", [](double v) { return std::trunc(v); }},
    };
    if (a.size() == 1) {
        if (const auto it = plain.find(name); it != plain.end())
            return it->second(a[0]);
        if (name == "sin")
            return std::sin(toRadians(a[0], unit));
        if (name == "cos")
            return std::cos(toRadians(a[0], unit));
        if (name == "tan")
            return std::tan(toRadians(a[0], unit));
        if (name == "asin")
            return fromRadians(std::asin(a[0]), unit);
        if (name == "acos")
            return fromRadians(std::acos(a[0]), unit);
        if (name == "atan")
            return fromRadians(std::atan(a[0]), unit);
        if (name == "log")
            return std::log10(a[0]);
    }

    // Seyrek kullanılan fonksiyonlar kesin yoldan hesaplanır.
    const auto it = functions().find(name);
    if (it == functions().end() || a.size() < it->second.minArguments || a.size() > it->second.maxArguments)
        return std::nan("");
    Arguments exact;
    for (const double v : a)
        exact.push_back(Decimal::fromDouble(v));
    return it->second.call(exact, unit).toDouble();
}

double fast(const Node &node, double x, AngleUnit unit, const VariableMap &variables)
{
    const auto child = [&](std::size_t i) { return fast(*node.children[i], x, unit, variables); };
    switch (node.kind) {
    case NodeKind::Number:
        return node.value.toDouble();
    case NodeKind::Variable:
        if (node.name == "x")
            return x;
        if (const Decimal *constant = findConstant(node.name))
            return constant->toDouble();
        if (const auto it = variables.find(node.name); it != variables.end())
            return it->second.toDouble();
        return std::nan("");
    case NodeKind::Function: {
        std::vector<double> arguments;
        for (std::size_t i = 0; i < node.children.size(); ++i)
            arguments.push_back(child(i));
        return fastFunction(node.name, arguments, unit);
    }
    case NodeKind::Add:
    case NodeKind::Subtract: {
        const double left = child(0);
        double right = child(1);
        if (node.children[1]->kind == NodeKind::Percent)
            right *= left;
        return node.kind == NodeKind::Add ? left + right : left - right;
    }
    case NodeKind::Multiply:
        return child(0) * child(1);
    case NodeKind::Divide:
        return child(0) / child(1);
    case NodeKind::Modulo: {
        const double b = child(1);
        const double a = child(0);
        return a - b * std::floor(a / b);
    }
    case NodeKind::Power: {
        const double base = child(0);
        const double exponent = child(1);
        if (base < 0 && std::fabs(exponent) < 1) {
            // (-8)^(1/3) gibi tek dereceli kökler gerçel sonuç verir.
            const double inverse = 1.0 / exponent;
            const double rounded = std::round(inverse);
            if (std::fabs(inverse - rounded) < 1e-9 && static_cast<long long>(rounded) % 2 != 0)
                return -std::pow(-base, exponent);
        }
        return std::pow(base, exponent);
    }
    case NodeKind::Negate:
        return -child(0);
    case NodeKind::Factorial:
        return std::tgamma(child(0) + 1.0);
    case NodeKind::Percent:
        return child(0) / 100.0;
    }
    return std::nan("");
}

} // namespace

double evaluateFast(const Node &node, double x, AngleUnit unit, const VariableMap &variables)
{
    try {
        return fast(node, x, unit, variables);
    } catch (const CalcError &) {
        return std::nan("");
    }
}

bool isFunctionName(std::string_view name)
{
    return functions().contains(name);
}

bool isReservedName(std::string_view name)
{
    return name == "Ans" || isFunctionName(name) || findConstant(name) != nullptr;
}

} // namespace calc::core
