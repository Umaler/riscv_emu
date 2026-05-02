#ifndef FULL_MAIN_RAM_HPP
#define FULL_MAIN_RAM_HPP

#include "RAM/RAMBase.hpp"
#include <vector>
#include <algorithm>
#include <stdexcept>

namespace rv_emu {

class FullMainRAM : public RAMBase {
public:
    explicit FullMainRAM(const std::size_t size) :
        this->size(size),
        memory(size, 0)
    {
        if (size < sizeof(FullMainRAM::word)) {
            throw std::invalid_argument("RAM size cannot be less then size of word");
        }
    }

    byte readByte(std::size_t position) final {
        return readMemory<byte>(position);
    }

    halfword readHalfword(std::size_t position) final {
        return readMemory<halfword>(position);
    }

    word readWord(std::size_t position) final {
        return readMemory<word>(position);
    }

    doubleword readDoubleword(std::size_t position) final {
        return readMemory<doubleword>(position);
    }

    quadword readQuadword(std::size_t position) final {
        return readMemory<quadword>(position);
    }

    void writeByte(std::size_t position, byte value) final {
        writeMemory<byte>(position, value);
    }

    void writeHalfword(std::size_t position, halfword value) final {
        writeMemory<halfword>(position, value);
    }

    void writeWord(std::size_t position, word value) final {
        writeMemory<word>(position, value);
    }

    void writeDoubleword(std::size_t position, doubleword value) final {
        writeMemory<doubleword>(position, value);
    }

    void writeQuadword(std::size_t position, quadword value) final {
        writeMemory<quadword>(position, value);
    }

    std::size_t getMemorySize() const final {
        return size;
    }

    RAMBase::MemoryCellStatus getCellStatus(std::size_t) const final {
        return RAMBase::MemoryCellStatus::mainMemory;
    }

private:
    template<typename ReadT>
    ReadT readMemory(size_t position) const {
        position %= size;

        ReadT result;

        if(size - position <= sizeof(ReadT)) { // if the memory to be read is located at different ends of the allocated area
            for(size_t i = 0; i < sizeof(ReadT); ++i) {
                result[i] = memory[(position + i) % size];
            }
        }
        else {
            std::copy(memory.begin() + position, memory.begin() + position + result.size(), result.begin());
        }

        return result;
    }

    template<typename WriteT>
    void writeMemory(size_t position, WriteT value) {
        position %= size;

        if(size - position < sizeof(WriteT)) { // if the memory to be written is located at different ends of the allocated area
            for(size_t i = 0; i < sizeof(WriteT); ++i) {
                memory[(position + i) % size] = value[i];
            }
        }
        else { // else we have to manually copy data and each iteration use %
            std::copy(value.begin(), value.end(), memory.begin() + position);
        }
    }

    const size_t size;
    std::vector<std::byte> memory;

};

}

#endif // FULL_MAIN_RAM_HPP
