module;

#include <cstdint>
#include <optional>

export module SizeCheckers;

export std::optional<unsigned short> getInstructionSize(const uint16_t instruction) {
    if ((instruction & 0x3)  != 0x3) return 16;
    if ((instruction & 0x1F) != 0x1F) return 32;
    if ((instruction & 0x3F) == 0x1F) return 48;
    if ((instruction & 0x7F) == 0x3F) return 64;

    return std::nullopt;
}
