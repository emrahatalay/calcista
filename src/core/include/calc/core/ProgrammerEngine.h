#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace calc::core {

struct IntegerFormat {
    int bits = 64; // 8, 16, 32 veya 64
    bool isSigned = true;
};

/// Sabit genişlikli tamsayı ifadeleri. Taşma, donanımdaki gibi başa sarar.
/// İşleçler: + - × ÷ MOD AND OR XOR NAND NOR NOT SHL SHR ROL ROR ve parantez.
std::uint64_t evaluateInteger(std::string_view input, int base, IntegerFormat format);

std::string formatInteger(std::uint64_t value, int base, IntegerFormat format);

} // namespace calc::core
