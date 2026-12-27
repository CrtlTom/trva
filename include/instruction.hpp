/// \file
/// This file contains the declaration of the Instruction class

#ifndef INSTRUCTION_HPP
#define INSTRUCTION_HPP

#include <cstdint>
#include <string>

/// Abstract 3-register representation of an instruction.
/// Each register is only 32bits, as no RISC-V ISA requires greater values.
/// The sign of the registers is irrelevant.
class Instruction {
  public:
    uint32_t r1{};
    uint32_t r2{};
    uint32_t r3{};
    std::string mnemonic{};

    Instruction(uint32_t reg1, uint32_t reg2, uint32_t reg3, std::string name)
        : r1{reg1}, r2{reg2}, r3{reg3}, mnemonic{name} {}
};

#endif
