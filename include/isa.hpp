/// \file
/// This file contains the Isa virtual class
/// and child classes corresponding to different profiles.

#ifndef ISA_HPP
#define ISA_HPP

#include "format.hpp"
#include "instruction.hpp"
#include "primer.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

class Format;

/// Aggregates features and attributes of a RISC-V ISA profile.
/// This class is tasked with identifying instructions, their ISA-specific
/// instruction format, checking their compliance with the spec and providing
/// extra metadata on the ISA profile.
class Isa {
  public:
    /// \brief Instruction alignement in bits
    virtual uint8_t IALIGN() const = 0;
    /// \brief Instruction size in bits
    virtual uint8_t ILEN() const = 0;
    /// \brief Register size in bits
    virtual uint8_t XLEN() const = 0;
    /// \brief Standard profile string
    virtual std::string PROFILE_STRING() const = 0;

    /// emiting warnings or causing errors as needed if the instruction
    /// is either invalid of malformed.
    virtual std::unique_ptr<Format> validate_instruction(Instruction instr) const = 0;

    virtual ~Isa() = 0;
};

using MnemonicTable = std::unordered_map<std::string, std::pair<FormatType, Primer>>;

class RV32I : public Isa {
  protected:
    // TODO: validation functions
  private:
    static const MnemonicTable _mnemonic_table;
};

class RV32M : public RV32I {
  private:
    static const MnemonicTable _mnemonic_table;
};

#endif
