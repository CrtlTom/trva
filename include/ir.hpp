/// \file
/// This file contains the declaration of the IrInstruction class

#ifndef IR_HPP
#define IR_HPP

#include <cstdint>
#include <string>

/// Abstract 3-register representation of an instruction.
/// Each register is only 32bits, as no RISC-V ISA requires greater values.
/// The sign of the registers is irrelevant.
class IrInstruction {
  private:
    uint32_t _r1{};
    uint32_t _r2{};
    uint32_t _r3{};
    std::string _mnemonic{};

  public:
    IrInstruction(uint32_t r1, uint32_t r2, uint32_t r3, std::string mnemonic)
        : _r1{r1}, _r2{r2}, _r3{r3}, _mnemonic{mnemonic} {}

    uint32_t r1() const { return _r1; }
    uint32_t r2() const { return _r2; }
    uint32_t r3() const { return _r3; }
    const std::string& mnemonic() const [[clang::lifetimebound]] { return _mnemonic; }

    void warn(std::string msg) const;
    void error(std::string msg) const;
};

#endif
