#ifndef RAM_BASE_HPP
#define RAM_BASE_HPP

#include <cstddef>
#include <cstdint>
#include <array>
#include <type_traits>

namespace rv_emu {

class RAMBase {
public:
    using byte       = std::array<1,  std::byte>;
    using halfword   = std::array<2,  std::byte>;
    using word       = std::array<4,  std::byte>;
    using doubleword = std::array<8,  std::byte>;
    using quadword   = std::array<16, std::byte>;

    enum class MemoryCellStatus : std::uint8_t {
        mainMemory = 0,
        ioMemory
    };

    // read operations CAN'T be const, because they can
    // access IO memory and it may cause a side effect
    virtual byte       readByte(std::size_t position) = 0;
    virtual halfword   readHalfword(std::size_t position) = 0;
    virtual word       readWord(std::size_t position) = 0;
    virtual doubleword readDoubleword(std::size_t position) = 0;
    virtual quadword   readQuadword(std::size_t position) = 0;

    virtual void writeByte(std::size_t position,       byte value) = 0;
    virtual void writeHalfword(std::size_t position,   halfword value) = 0;
    virtual void writeWord(std::size_t position,       word value) = 0;
    virtual void writeDoubleword(std::size_t position, doubleword value) = 0;
    virtual void writeQuadword(std::size_t position,   quadword value) = 0;

    virtual std::size_t getMemorySize() const = 0;
    virtual MemoryCellStatus getCellStatus(std::size_t position) const = 0;

    template<typename T = word>
    T read(std::size_t position) {
        if constexpr (std::is_same_v<T, byte>) {
            return readByte(position);
        } else if constexpr (std::is_same_v<T, halfword>) {
            return readHalfword(position);
        } else if constexpr (std::is_same_v<T, word>) {
            return readWord(position);
        } else if constexpr (std::is_same_v<T, doubleword>) {
            return readDoubleword(position);
        } else if constexpr (std::is_same_v<T, quadword>) {
            return readQuadword(position);
        } else {
            static_assert(false, "Unsupported type for RAMBase::read");
        }
    }

    template<typename T>
    void write(std::size_t position, T value) {
        if constexpr (std::is_same_v<T, byte>) {
            writeByte(position, value);
        } else if constexpr (std::is_same_v<T, halfword>) {
            writeHalfword(position, value);
        } else if constexpr (std::is_same_v<T, word>) {
            writeWord(position, value);
        } else if constexpr (std::is_same_v<T, doubleword>) {
            writeDoubleword(position, value);
        } else if constexpr (std::is_same_v<T, quadword>) {
            writeQuadword(position, value);
        } else {
            static_assert(false, "Unsupported type for RAMBase::write");
        }
    }
};

}

#endif // RAM_BASE_HPP
