#ifndef RAM_BASE_HPP
#define RAM_BASE_HPP

#include <cstddef>
#include <cstdint>
#include <array>
#include <type_traits>

namespace rv_emu {

class RAMBase {
public:
    using byte       = std::array<std::byte, 1>;
    using halfword   = std::array<std::byte, 2>;
    using word       = std::array<std::byte, 4>;
    using doubleword = std::array<std::byte, 8>;
    using quadword   = std::array<std::byte, 16>;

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
