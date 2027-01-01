/// \file
/// This file contains the Isa virtual class
/// and child classes corresponding to different profiles.

#ifndef ISA_HPP
#define ISA_HPP

#include "diagnostic.hpp"
#include "encoding.hpp"
#include "ir.hpp"
#include "table.hpp"

#include <cstdint>
#include <memory>

class Encoding;

/// Aggregates features and attributes of a RISC-V ISA.
/// This class is tasked with identifying instructions, their ISA-specific
/// instruction format, checking their compliance with the spec and providing
/// extra metadata on the ISA.
class Isa {
  public:
    // need to respect the rule of five because of the
    // user-declared virtual destructor.
    Isa() = default;
    Isa(const Isa &) = default;
    Isa(Isa &&) = default;
    Isa &operator=(const Isa &) = default;
    Isa &operator=(Isa &&) = default;

    /// \brief Instruction alignement in bits
    virtual uint8_t IALIGN() const = 0;
    /// \brief Instruction size in bits
    virtual uint8_t ILEN() const = 0;
    /// \brief Register size in bits
    virtual uint8_t XLEN() const = 0;

    /// \brief Validates an instruction for this ISA and constructs the corresponding
    /// instruction encoding, emiting warnings or causing errors as needed if the
    /// instruction is either invalid of malformed.
    ///
    /// Typical usage:
    /// \code
    ///     auto encoding{isa.validate_instruction(instr)};
    ///     if (encoding)
    ///         // normal logic
    ///     else
    ///         // the instruction is invalid
    /// \endcode
    ///
    /// \returns a pointer to an instance of the polymorphic Encoding class encoding the
    /// instruction if it is valid, a nullptr otherwise.
    virtual std::unique_ptr<Encoding>
    validate_instruction(const IrInstruction &instr,
                         DiagnosticsHandler &diagnostics) const = 0;

    virtual ~Isa();
};

//===============
// Child classes
//===============

/// Represents the RV32I base ISA.
class RV32I : public Isa {
  private:
    static const MnemonicTable _mnemonic_table;

  protected:
    std::unique_ptr<Encoding> entry_to_encoding(const EncodingFormat &type, const Primer &primer,
                                            const IrInstruction &instr,
                                            DiagnosticsHandler &diagnostics) const;

  public:
    uint8_t IALIGN() const override;
    uint8_t ILEN() const override;
    uint8_t XLEN() const override;

    std::unique_ptr<Encoding>
    validate_instruction(const IrInstruction &instr,
                         DiagnosticsHandler &diagnostics) const override;
};

/// Represents the RV32M extension to RV32I.
class RV32M : public RV32I {
  private:
    static const MnemonicTable _mnemonic_table;

  public:
    std::unique_ptr<Encoding>
    validate_instruction(const IrInstruction &instr,
                         DiagnosticsHandler &diagnostics) const override;
};

#endif
