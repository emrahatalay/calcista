#pragma once

#include "calc/core/Decimal.h"

#include <memory>
#include <string>
#include <vector>

namespace calc::core {

enum class NodeKind {
    Number,
    Variable,
    Function,
    Add,
    Subtract,
    Multiply,
    Divide,
    Modulo,
    Power,
    Negate,
    Factorial,
    Percent,
};

struct Node {
    NodeKind kind = NodeKind::Number;
    Decimal value;
    std::string name;
    std::vector<std::unique_ptr<Node>> children;
};

struct Statement {
    /// "x = 5" gibi atamalarda değişken adı, aksi halde boş.
    std::string assignTo;
    std::unique_ptr<Node> root;
};

} // namespace calc::core
