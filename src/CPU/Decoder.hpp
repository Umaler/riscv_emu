#ifndef DECODER_HPP
#define DECODER_HPP

#include <stdexcept>
#include <optional>

#include "CPU/CPUBase.hpp"

namespace rv_emu {

template<typename MemoryGetter = std::byte*>
class BasicDecoder {
public:

    static InstructionsVariant getDecodedInstruction(MemoryGetter getter) {
        auto getAndMove = [&getter]() {
            auto value = *getter;
            ++getter;
            return value;
        }


        std::byte firstByte = getAndMove();
        unsigned short opcode = to_int(firstByte & 0b0111'1111); // because opcode length is 7 bits, not 8
        if(opcode & 0b0000'0011 == 0b0000'0011 && opcode & 0b0001'1111 != 0b0001'1111) { //32 bits length instruction
            RAMBase::word rawInstruction;
            rawInstruction[0] = firstByte;
            for(unsigned short i = 1; i < 4; i++) {
                rawInstruction[i] = getAndMove();
            }

            return RV32Decode(rawInstruction);
        }
        else if (opcode & 0b0000'0011 != 0b0000'0011){ // 16 bits length instruction
            throw std::invalid_argument( "16 bits length instructions are not implemented yet");
        }
        else if (opcode & 0b0011'1111 == 0b0001'1111){ // 48 bits length instruction
            throw std::invalid_argument( "48 bits length instructions are not implemented yet");
        }
        else {
            throw std::invalid_argument( "long instructions are not implemented yet");
        }

    }

    static std::optional<std::variant<CPUBase::BasicExtension, CPUBase::AdditionalExtention>> getInstructionExtention(InstructionsVariant instruction) {

    }

protected:
    static InstructionsVariant RV32Decode(RAMBase::word rawInstruction) {
        unsigned short opcode = to_int(rawInstruction[0] & 0b0111'1111); // because opcode length is 7 bits, not 8
        opcode = opcode >> 2; // because for 32 bits length instructions opcode finishes only by 0b11

        constexpr unsigned short opcodesVars = 32;
        const std::array<opcodesVars, std::optional<inst_type::InstructionsVariant>> opcodeToInstructionType {
            inst_type::I,
            inst_type::I,
            std::nullopt,
            inst_type::I,
            inst_type::I,
            inst_type::U,
            inst_type::I,
            std::nullopt,

            inst_type::S,
            inst_type::S,
            std::nullopt,
            inst_type::R,
            inst_type::R,
            inst_type::U,
            inst_type::R,
            std::nullopt,

            inst_type::R,
            inst_type::R,
            inst_type::R,
            inst_type::R,
        };

        switch(opcode) {
        case
        }
    }

};

}

#endif // DECODER_HPP
