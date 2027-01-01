/// \file
/// This file contains the implementation of the Isa child classes.

#include "isa.hpp"

#include "isa_tables.inc"

// The destructor is defined here so that the abstract class's
// vtable will only be emitted in this translation unit.
Isa::~Isa() = default;

//=======
// RV32I
//=======

uint8_t RV32I::IALIGN() const { return 32; }
uint8_t RV32I::ILEN() const { return 32; }
uint8_t RV32I::XLEN() const { return 32; }

std::unique_ptr<Encoding> RV32I::entry_to_encoding(const EncodingFormat &type,
                                               const Primer &primer,
                                               const IrInstruction &instr,
                                               DiagnosticsHandler &diagnostics) const {
    switch (type) {
    case EncodingFormat::R:
        return std::make_unique<Rtype>(instr, primer, diagnostics);
    case EncodingFormat::I:
        return std::make_unique<Itype>(instr, primer, diagnostics);
    case EncodingFormat::S:
        return std::make_unique<Stype>(instr, primer, diagnostics);
    case EncodingFormat::B:
        return std::make_unique<Btype>(instr, primer, diagnostics);
    case EncodingFormat::U:
        return std::make_unique<Utype>(instr, primer, diagnostics);
    case EncodingFormat::J:
        return std::make_unique<Jtype>(instr, primer, diagnostics);
    default:
        diagnostics.error_debuggable(instr, "ISA: mangled mnemonic table, unsupported instruction type");
        return nullptr;
    }
}

std::unique_ptr<Encoding>
RV32I::validate_instruction(const IrInstruction &instr,
                            DiagnosticsHandler &diagnostics) const {
    const auto val{_mnemonic_table.lookup(instr.mnemonic())};
    return val ? entry_to_encoding(val->first, val->second, instr, diagnostics) : nullptr;
}

//=======
// RV32M
//=======

std::unique_ptr<Encoding>
RV32M::validate_instruction(const IrInstruction &instr,
                            DiagnosticsHandler &diagnostics) const {
    // check if this instruction belongs to the parent
    auto parent_lookup{RV32I::validate_instruction(instr, diagnostics)};
    if (parent_lookup)
        return parent_lookup;

    // otherwise check in our own table
    const auto val{_mnemonic_table.lookup(instr.mnemonic())};
    return val ? entry_to_encoding(val->first, val->second, instr, diagnostics) : nullptr;
}
