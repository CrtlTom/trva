/// \file
/// This file contains the Format virtual class, the FormatType enum,
/// and child classes corresponding to different instruction formats.

#ifndef FORMAT_HPP
#define FORMAT_HPP

#include "instruction.hpp"
#include "primer.hpp"
#include "stream.hpp"

/// Responsible for encoding an abstract instruction
/// into it's binary representation, emitting warnings or errors as needed.
/// It is intended to be cast into a ParcelStream.
class Format {
  public:
    virtual operator ParcelStream() const = 0;

    virtual ~Format() = 0;
};

/// Used to identify the format associated with an instruction
/// or it's mnemonic.
enum FormatType {
    R,
    I,
    /// I-type specialisation for shift instructions
    Ishift,
    /// I-type specialisation for SYSTEM instructions, ie ECALL and EBREAK
    Isys,
    S,
    B,
    U,
    J,
};

///===============
/// Child classes
///===============
/// all of these are nearly identical

/// \brief R-type, 4 bytes
class Rtype : public Format {
  private:
    uint32_t encoding{};

  public:
    Rtype(Instruction instr, Primer primer);
    operator ParcelStream() const override;
};

/// \brief I-type, 4 bytes
class Itype : public Format {
  private:
    uint32_t encoding{};

  public:
    Itype(Instruction instr, Primer primer);
    operator ParcelStream() const override;
};

/// \brief I-type, 4 bytes
/// I-type specialisation for shift instructions
class ItypeShift : public Format {
  private:
    uint32_t encoding{};

  public:
    ItypeShift(Instruction instr, Primer primer);
    operator ParcelStream() const override;
};

/// \brief I-type, 4 bytes
/// I-type specialisation for SYSTEM instructions, ie ECALL and EBREAK
class ItypeSys : public Format {
  private:
    uint32_t encoding{};

  public:
    ItypeSys(Instruction instr, Primer primer);
    operator ParcelStream() const override;
};

/// \brief S-type, 4 bytes
class Stype : public Format {
  private:
    uint32_t encoding{};

  public:
    Stype(Instruction instr, Primer primer);
    operator ParcelStream() const override;
};

/// \brief B-type, 4 bytes
class Btype : public Format {
  private:
    uint32_t encoding{};

  public:
    Btype(Instruction instr, Primer primer);
    operator ParcelStream() const override;
};

/// \brief U-type, 4 bytes
class Utype : public Format {
  private:
    uint32_t encoding{};

  public:
    Utype(Instruction instr, Primer primer);
    operator ParcelStream() const override;
};

/// \brief J-type, 4 bytes
class Jtype : public Format {
  private:
    uint32_t encoding{};

  public:
    Jtype(Instruction instr, Primer primer);
    operator ParcelStream() const override;
};

#endif
