/// \file
/// This file contains the Encoding virtual class, the EncodingFormat enum,
/// and child classes corresponding to different instruction formats.

#ifndef FORMAT_HPP
#define FORMAT_HPP

#include "diagnostic.hpp"
#include "ir.hpp"
#include "primer.hpp"
#include "stream.hpp"

#include <cstdint>

/// Responsible for encoding an abstract instruction
/// into it's binary representation, emitting warnings or errors as needed.
/// It is intended to be cast into a ParcelStream.
class Encoding {
  public:
    // need to respect the rule of five because of the
    // user-declared virtual destructor.
    Encoding() = default;
    Encoding(const Encoding &) = default;
    Encoding(Encoding &&) = default;
    Encoding &operator=(const Encoding &) = default;
    Encoding &operator=(Encoding &&) = default;

    virtual operator ParcelStream() const = 0;

    virtual ~Encoding();
};

/// Used by the Isas to identify the format associated with an instruction
/// or it's mnemonic.
enum class EncodingFormat {
    R,
    I,
    S,
    B,
    U,
    J,
};

//===============
// Child classes
//===============

/// 32bit long instruction formats
class Format32 : public Encoding {
  protected:
    uint32_t _encoding{};

  public:
    operator ParcelStream() const override;
};

// all of these are identical, but still need to be declared and explicitly override,
// so we use a macro to avoid repition. This does confuse doxygen a bit.

#define FORMAT32CHILD(NAME)                                                              \
    class NAME : public Format32 {                                                       \
      public:                                                                            \
        NAME(const IrInstruction &instr, const Primer &primer,                           \
             DiagnosticsHandler &diagnostics);                                           \
        ~NAME() override;                                                                \
    };

FORMAT32CHILD(Rtype);
FORMAT32CHILD(Itype);
FORMAT32CHILD(Stype);
FORMAT32CHILD(Btype);
FORMAT32CHILD(Utype);
FORMAT32CHILD(Jtype);

#endif
