#include <iostream>
#include <vector>
#include <string>
#include "CPU/Decoder.hpp"

bool test(std::array<std::byte, 4> rawData, rv_emu::inst_type::InstructionsVariant instruction) {
    auto resultingInstruction = rv_emu::BasicDecoder<>::getDecodedInstruction(rawData.data());

    try {
        return std::visit([](auto&& arg1, auto&& arg2) {
            using T = std::decay_t<decltype(arg1)>;
            if constexpr (std::is_same_v<T, std::decay_t<decltype(arg2)>>) {
                return arg1 == arg2;
            }
            return false;
        }, instruction, resultingInstruction);
    }
    catch(const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return false;
    }
    catch(...) {
        std::cerr << "Unknown error" << std::endl;
        return false;
    }
}

uint8_t char2int(char input)
{
    if(input >= '0' && input <= '9') {
        return input - '0';
    }
    if(input >= 'A' && input <= 'F') {
        return input - 'A' + 10;
    }
    if(input >= 'a' && input <= 'f') {
        return input - 'a' + 10;
    }
    return 0;
}

std::array<std::byte, 4> strToWord(std::string str) {
    if(str.size() < 8) {
        return {};
    }

    std::array<std::byte, 4> result;
    for(int i = 0; i < 4; i++) {
        char firstOctet = str[i * 2];
        char secondOctet = str[i * 2 + 1];
        result[i] = std::byte{static_cast<uint8_t>((char2int(firstOctet) << 4) | char2int(secondOctet))};
    }
    return result;
}

struct Test {
    std::string originalData;
    rv_emu::inst_type::InstructionsVariant resultingInstruction;
};

int main() {
    std::vector<Test> tests {
        // R-тип: add x1, x2, x3
        {"003100B3", rv_emu::inst_type::InstructionsVariant{rv_emu::inst_type::R{0x33, 1, 2, 3, 0, 0, 0}}},

        // I-тип: addi x1, x2, 10
        {"00A10093", rv_emu::inst_type::InstructionsVariant{rv_emu::inst_type::I{0x13, 1, 2, 0, 10}}},

        // S-тип: sw x1, 32(x2)
        {"02112023", rv_emu::inst_type::InstructionsVariant{rv_emu::inst_type::S{0x23, 2, 1, 0b010, 32}}},

        // B-тип: beq x1, x2, 8
        {"00208263", rv_emu::inst_type::InstructionsVariant{rv_emu::inst_type::B{0x63, 1, 2, 0, 8}}},

        // U-тип: lui x1, 0x12345
        {"123450b7", rv_emu::inst_type::InstructionsVariant{rv_emu::inst_type::U{0x37, 1, 0x12345000
        }}},

        // J-тип: jal x1, 0x1000
        {"000800EF", rv_emu::inst_type::InstructionsVariant{rv_emu::inst_type::J{0x6F, 1, 0x100000}}}
    };

    for(const auto& _test : tests) {
        if(test(strToWord(_test.originalData), _test.resultingInstruction)) {
            std::cout << "TRUE" << std::endl;
        }
        else {
            std::cout << "FALSE" << std::endl;
        }
    }

    return 0;
}
