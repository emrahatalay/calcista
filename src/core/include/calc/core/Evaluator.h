#pragma once

#include "calc/core/Ast.h"
#include "calc/core/MathFunctions.h"

#include <map>
#include <string>
#include <string_view>

namespace calc::core {

using VariableMap = std::map<std::string, Decimal, std::less<>>;

struct EvaluationContext {
    AngleUnit angleUnit = AngleUnit::Degree;
    VariableMap variables;
};

Decimal evaluate(const Node &node, const EvaluationContext &context);

/// Grafik çizimi için hızlı yol: temel fonksiyonlar double ile hesaplanır.
/// Tanımsız noktalarda NaN döner, hata fırlatmaz.
double evaluateFast(const Node &node, double x, AngleUnit unit, const VariableMap &variables);

bool isFunctionName(std::string_view name);
/// Sabit veya yerleşik fonksiyon adları değişken olarak atanamaz.
bool isReservedName(std::string_view name);

} // namespace calc::core
