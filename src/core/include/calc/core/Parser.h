#pragma once

#include "calc/core/Ast.h"

#include <string_view>

namespace calc::core {

/// Öncelik (düşükten yükseğe): + −, × ÷ mod ve örtük çarpma, işaret, ^, ! %.
/// Sondaki eksik ')' işaretleri tamamlanmış sayılır.
Statement parse(std::string_view input);

} // namespace calc::core
