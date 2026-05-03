#ifndef INSTRUCTION_HPP
#define INSTRUCTION_HPP

#include <cstdint>
#include <variant>

namespace rv_emu {

namespace inst_type {

using USI = unsigned short int;

struct R {
    USI opcode = 0;
    USI rd = 0;
    USI rs1 = 0;
    USI rs2 = 0;
    USI funct3 = 0;
    USI funct7 = 0;
    uint_least32_t imm = 0;

    auto operator<=>(const R&) const = default;
};

struct I {
    USI opcode = 0;
    USI rd = 0;
    USI rs1 = 0;
    USI funct3 = 0;
    uint_least32_t imm = 0;

    auto operator<=>(const I&) const = default;
};

struct S {
    USI opcode = 0;
    USI rs1 = 0;
    USI rs2 = 0;
    USI funct3 = 0;
    uint_least32_t imm = 0;

    auto operator<=>(const S&) const = default;
};

struct B {
    USI opcode = 0;
    USI rs1 = 0;
    USI rs2 = 0;
    USI funct3 = 0;
    uint_least32_t imm = 0;

    auto operator<=>(const B&) const = default;
};

struct U {
    USI opcode = 0;
    USI rd = 0;
    uint_least32_t imm = 0;

    auto operator<=>(const U&) const = default;
};

struct J {
    USI opcode = 0;
    USI rd = 0;
    uint_least32_t imm = 0;

    auto operator<=>(const J&) const = default;
};

using InstructionsVariant = std::variant<inst_type::R,
                                         inst_type::I,
                                         inst_type::S,
                                         inst_type::B,
                                         inst_type::U,
                                         inst_type::J>;

}

}

#endif // INSTRUCTION_HPP
