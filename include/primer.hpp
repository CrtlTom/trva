/// \file
/// This file contains the declaration of the Primer class

#ifndef PRIMER_HPP
#define PRIMER_HPP

#include <cstdint>

/// Necessary information to identify an instruction in any given format,
/// intended to be combined with the information in the IrInstruction class
/// to encode an instruction.
class Primer {
  private:
    uint8_t _opcode{};
    uint8_t _funct3{};
    uint8_t _funct7{};
    uint16_t _funct12{};

  public:
    Primer() = default;
    Primer(uint8_t opcode, uint8_t funct3 = 0, uint8_t funct7 = 0, uint16_t funct12 = 0)
        : _opcode{opcode}, _funct3{funct3}, _funct7{funct7}, _funct12{funct12} {}

    /// \brief Instruction opcode
    uint8_t opcode() const { return _opcode; }
    /// \brief Instruction funct3
    uint8_t funct3() const { return _funct3; }
    /// \brief Instruction funct7
    uint8_t funct7() const { return _funct7; }
    /// \brief Instruction funct12
    uint16_t funct12() const { return _funct12; }
};

#endif
