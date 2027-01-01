/// \file
/// This file contains the declaration of the IrInstruction class

#ifndef IR_HPP
#define IR_HPP

#include "diagnostic.hpp"

#include <cstdint>
#include <string>

/// Abstract 3-register representation of an instruction.
/// Each register is only 32bits, as no RISC-V ISA requires greater values.
/// The sign of the registers is irrelevant.
class IrInstruction : public Debuggable {
  private:
    uint32_t _r1{};
    uint32_t _r2{};
    uint32_t _r3{};
    std::string _mnemonic{};
    DebugInfo _info{};

  public:
    IrInstruction() = default;
    IrInstruction(uint32_t r1, uint32_t r2, uint32_t r3, const std::string &mnemonic,
                  DebugInfo dbg_info = DebugInfo{})
        : _r1{r1}, _r2{r2}, _r3{r3}, _mnemonic{mnemonic}, _info{dbg_info} {}
    IrInstruction(uint32_t r1, uint32_t r2, uint32_t r3, std::string &&mnemonic,
                  DebugInfo dbg_info = DebugInfo{})
        : _r1{r1}, _r2{r2}, _r3{r3}, _mnemonic{mnemonic}, _info{dbg_info} {}

    /// \brief First register argument.
    uint32_t r1() const;
    /// \brief Second register argument.
    uint32_t r2() const;
    /// \brief Third register argument.
    uint32_t r3() const;
    /// \brief Name identifying the instruction
    const std::string &mnemonic() const [[clang::lifetimebound]];

    const DebugInfo &info() const [[clang::lifetimebound]] override;
};

#endif
