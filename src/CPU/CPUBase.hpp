#ifndef CPU_BASE_HPP
#define CPU_BASE_HPP

#include <cstddef>
#include <map>
#include <memory>
#include <set>
#include <variant>

#include "CPU/Instruction.hpp"
#include "RAM/RAMBase.hpp"
#include "Utilities/utilities.hpp"

namespace rv_emu {

class ExtentionBase;

class CPUBase {
public:

    enum class BasicExtension : uint8_t {
        RV32I = 0,
        RV32E,
        RV64I,
        RV128I,

        EXTENTIONS_N
    };

    enum class AdditionalExtention : uint16_t {
        A = 0,
        B, C, D, F,
        G, H, J, L,
        M, N, P, Q,
        S, T, V,

        EXTENTIONS_N
    };

    virtual void setMemory(std::shared_ptr<RAMBase> ram) = 0;

    virtual BasicExtension getBasicExtentionType() const = 0;
    virtual ExtentionBase* getBasicExtention() = 0;
    virtual uint_least16_t getXLEN() const = 0;

    virtual std::array<bool, util::to_underlying(AdditionalExtention::EXTENTIONS_N)> getAdditionalExtentionsTypes() const = 0;

    virtual void execute(unsigned long long instructions) = 0;

};

class ExtentionBase {
public:

    virtual void execute(inst_type::InstructionsVariant instruction,
                         CPUBase* cpu) = 0;

};

class ExtandableCPU : public CPUBase {
public:

    virtual void addExtensions(std::map<CPUBase::AdditionalExtention, std::unique_ptr<ExtentionBase>>) = 0;

};

}

#endif // CPU_BASE_HPP
