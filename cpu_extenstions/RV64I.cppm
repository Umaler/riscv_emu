module;

#include <cstdint>

export module RV64I;

namespace rve {

export class RV64I_Extension {
public:
    using RawInstructionType = uint32_t;
    static constexpr unsigned short instructionSize = 32;

    static bool isInstructionBelongs(RawInstructionType rawInstruction) {
        return true;
    }

    static void executeInstruction(RawInstructionType rawInstruction, ) {

    }

private:


};

}
