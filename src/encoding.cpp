/// \file
/// This file contains the implementation of the Encoding child classes.

#include "encoding.hpp"

// The destructor is defined here so that the abstract class's
// vtable will only be emitted in this translation unit.
Encoding::~Encoding() = default;
Rtype::~Rtype() = default;
Itype::~Itype() = default;
Stype::~Stype() = default;
Btype::~Btype() = default;
Utype::~Utype() = default;
Jtype::~Jtype() = default;

//==========
// Format32
//==========

Format32::operator ParcelStream() const {
    return ParcelStream{
        static_cast<unsigned short>(_encoding & 0xffff),
        static_cast<unsigned short>(_encoding >> 16),
    };
}

//=====================================
// Format32 derived class constructors
//=====================================

#define OVERFLOWS(INTEGER, BITS) static_cast<bool>(INTEGER & ~((1u << BITS) - 1))

// FIXME: more repetition than I'd like here
// very straightforward code though.
//
// This is the nasty looking bit manipulations that assemblers require

Rtype::Rtype(const IrInstruction &instr, const Primer &primer,
             DiagnosticsHandler &diagnostics) {
    // these need to be casted as we'll be shifting them over 32 bits,
    // using auto + static_cast is just a style preference.
    const auto opcode{static_cast<uint32_t>(primer.opcode())};
    const auto funct3{static_cast<uint32_t>(primer.funct3())};
    const auto funct7{static_cast<uint32_t>(primer.funct7())};

    if (OVERFLOWS(opcode, 7))
        diagnostics.error_debuggable(instr, "mangled opcode ", std::hex, opcode,
                                     " longer than 7 bits");
    if (OVERFLOWS(funct3, 3))
        diagnostics.error_debuggable(instr, "mangled funct3 ", std::hex, funct3,
                                     " longer than 3 bits");
    if (OVERFLOWS(funct7, 7))
        diagnostics.error_debuggable(instr, "mangled funct7 ", std::hex, funct7,
                                     " longer than 7 bits");

    const auto rd{instr.r1()};
    const auto rs1{instr.r2()};
    const auto rs2{instr.r3()};

    if (OVERFLOWS(rd, 5))
        diagnostics.warn_debuggable(instr, "rd ", std::hex, rd,
                                    " truncated to fit in 5 bits");
    if (OVERFLOWS(rs1, 5))
        diagnostics.warn_debuggable(instr, "rs1 ", std::hex, rs1,
                                    " truncated to fit in 5 bits");
    if (OVERFLOWS(rs2, 5))
        diagnostics.warn_debuggable(instr, "rs2 ", std::hex, rs2,
                                    " truncated to fit in 5 bits");

    _encoding = opcode | rd << 7 | funct3 << 12 | rs1 << 15 | rs2 << 20 | funct7 << 25;
}

Itype::Itype(const IrInstruction &instr, const Primer &primer,
             DiagnosticsHandler &diagnostics) {
    const auto opcode{static_cast<uint32_t>(primer.opcode())};
    const auto funct3{static_cast<uint32_t>(primer.funct3())};

    if (OVERFLOWS(opcode, 7))
        diagnostics.error_debuggable(instr, "mangled opcode ", std::hex, opcode,
                                     " longer than 7 bits");
    if (OVERFLOWS(funct3, 3))
        diagnostics.error_debuggable(instr, "mangled funct3 ", std::hex, funct3,
                                     " longer than 3 bits");

    const auto rd{instr.r1()};
    const auto rs1{instr.r2()};
    const auto imm{instr.r3()};

    if (OVERFLOWS(rd, 5))
        diagnostics.warn_debuggable(instr, "rd ", std::hex, rd,
                                    " truncated to fit in 5 bits");
    if (OVERFLOWS(rs1, 5))
        diagnostics.warn_debuggable(instr, "rs1 ", std::hex, rs1,
                                    " truncated to fit in 5 bits");
    if (OVERFLOWS(imm, 12))
        diagnostics.warn_debuggable(instr, "imm ", std::hex, imm,
                                    " truncated to fit in 12 bits");

    _encoding = opcode | rd << 7 | funct3 << 12 | rs1 << 15 | imm << 20;
}

Stype::Stype(const IrInstruction &instr, const Primer &primer,
             DiagnosticsHandler &diagnostics) {
    const auto opcode{static_cast<uint32_t>(primer.opcode())};
    const auto funct3{static_cast<uint32_t>(primer.funct3())};

    if (OVERFLOWS(opcode, 7))
        diagnostics.error_debuggable(instr, "mangled opcode ", std::hex, opcode,
                                     " longer than 7 bits");
    if (OVERFLOWS(funct3, 3))
        diagnostics.error_debuggable(instr, "mangled funct3 ", std::hex, funct3,
                                     " longer than 3 bits");

    // careful with rs1 and rs2 being flipped here.
    const auto rs2{instr.r1()};
    const auto rs1{instr.r2()};
    const auto imm{instr.r3()};

    if (OVERFLOWS(rs1, 5))
        diagnostics.warn_debuggable(instr, "rs1 ", std::hex, rs1,
                                    " truncated to fit in 5 bits");
    if (OVERFLOWS(rs2, 5))
        diagnostics.warn_debuggable(instr, "rs2 ", std::hex, rs2,
                                    " truncated to fit in 5 bits");
    if (OVERFLOWS(imm, 12))
        diagnostics.warn_debuggable(instr, "imm ", std::hex, imm,
                                    " truncated to fit in 12 bits");

    _encoding = opcode | (imm & 0x1f) << 7 | funct3 << 12 | rs1 << 15 | rs2 << 20 |
                (imm & 0xfe0) << 20;
}

Btype::Btype(const IrInstruction &instr, const Primer &primer,
             DiagnosticsHandler &diagnostics) {
    const auto opcode{static_cast<uint32_t>(primer.opcode())};
    const auto funct3{static_cast<uint32_t>(primer.funct3())};

    if (OVERFLOWS(opcode, 7))
        diagnostics.error_debuggable(instr, "mangled opcode ", std::hex, opcode,
                                     " longer than 7 bits");
    if (OVERFLOWS(funct3, 3))
        diagnostics.error_debuggable(instr, "mangled funct3 ", std::hex, funct3,
                                     " longer than 3 bits");

    // careful with rs1 and rs2 being flipped here.
    const auto rs2{instr.r1()};
    const auto rs1{instr.r2()};
    const auto imm{instr.r3()};

    if (OVERFLOWS(rs1, 5))
        diagnostics.warn_debuggable(instr, "rs1 ", std::hex, rs1,
                                    " truncated to fit in 5 bits");
    if (OVERFLOWS(rs2, 5))
        diagnostics.warn_debuggable(instr, "rs2 ", std::hex, rs2,
                                    " truncated to fit in 5 bits");
    if (OVERFLOWS(imm, 13) or imm & 0x1)
        diagnostics.warn_debuggable(instr, "imm ", std::hex, imm,
                                    " truncated to fit in bits 12:1");

    _encoding = opcode | (imm & 0x800) >> 4 | (imm & 0x1e) << 7 | funct3 << 12 |
                rs1 << 15 | rs2 << 20 | (imm & 0x7e0) << 20 | (imm & 0x1000) << 19;
}

Utype::Utype(const IrInstruction &instr, const Primer &primer,
             DiagnosticsHandler &diagnostics) {
    const auto opcode{static_cast<uint32_t>(primer.opcode())};

    if (OVERFLOWS(opcode, 7))
        diagnostics.error_debuggable(instr, "mangled opcode ", std::hex, opcode,
                                     " longer than 7 bits");

    const auto rd{instr.r1()};
    const auto imm{instr.r2()};

    if (OVERFLOWS(rd, 5))
        diagnostics.warn_debuggable(instr, "rd ", std::hex, rd,
                                    " truncated to fit in 5 bits");
    if (imm & 0xfff)
        diagnostics.warn_debuggable(instr, "lower 12 bits of imm truncated");

    _encoding = opcode | rd << 7 | (imm & 0xfffff000);
}

Jtype::Jtype(const IrInstruction &instr, const Primer &primer,
             DiagnosticsHandler &diagnostics) {
    const auto opcode{static_cast<uint32_t>(primer.opcode())};

    if (OVERFLOWS(opcode, 7))
        diagnostics.error_debuggable(instr, "mangled opcode ", std::hex, opcode,
                                     " longer than 7 bits");

    const auto rd{instr.r1()};
    const auto imm{instr.r2()};

    if (OVERFLOWS(rd, 5))
        diagnostics.warn_debuggable(instr, "rd ", std::hex, rd,
                                    " truncated to fit in 5 bits");
    if (OVERFLOWS(imm, 21) or imm & 0x1)
        diagnostics.warn_debuggable(instr, "imm ", std::hex, imm,
                                    " truncated to fit in bits 20:1");

    _encoding = opcode | rd << 7 | (imm & 0xff000) | (imm & 0x800) << 9 |
                (imm & 0x7fe) << 20 | (imm & 0x10000) << 11;
}
