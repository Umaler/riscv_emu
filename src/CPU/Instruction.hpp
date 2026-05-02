#ifndef INSTRUCTION_HPP
#define INSTRUCTION_HPP

#include <cstddef>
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
};

struct I {
    USI opcode = 0;
    USI rd = 0;
    USI rs1 = 0;
    USI funct3 = 0;
    uint_least32_t imm = 0;
};

struct S {
    USI opcode = 0;
    USI rs1 = 0;
    USI rs2 = 0;
    USI funct3 = 0;
    uint_least32_t imm = 0;
};

struct B {
    USI opcode = 0;
    USI rs1 = 0;
    USI rs2 = 0;
    USI funct3 = 0;
    uint_least32_t imm = 0;
};

struct U {
    USI opcode = 0;
    USI rd = 0;
    uint_least32_t imm = 0;
};

struct J {
    USI opcode = 0;
    USI rd = 0;
    uint_least32_t imm = 0;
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
