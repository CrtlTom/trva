/// \file
/// This file contains the implementation of the Isa child classes.

#include "isa.hpp"

#include "isa_tables.inc"

// The destructor is defined here so that the abstract class's
// vtable will only be emitted in this translation unit.
Isa::~Isa() = default;

///======================
/// RV32I implementation
///======================

uint8_t RV32I::IALIGN() const { return 32; }
uint8_t RV32I::ILEN() const { return 32; }
uint8_t RV32I::XLEN() const { return 32; }

std::unique_ptr<Format>
RV32I::entry_to_format(const FormatType &type, const Primer &primer,
                       const Instruction &instr) const {
    switch (type) {
    case R:
        return std::make_unique<Rtype>(instr, primer);
    case I:
        return std::make_unique<Itype>(instr, primer);
    case Ishift:
        return std::make_unique<ItypeShift>(instr, primer);
    case Isys:
        return std::make_unique<ItypeSys>(instr, primer);
    case S:
        return std::make_unique<Stype>(instr, primer);
    case B:
        return std::make_unique<Btype>(instr, primer);
    case U:
        return std::make_unique<Utype>(instr, primer);
    case J:
        return std::make_unique<Jtype>(instr, primer);
    default:
        return nullptr;
    }
}

std::unique_ptr<Format>
RV32I::validate_instruction(const Instruction &instr) const {
    const auto val{_mnemonic_table.lookup(instr.mnemonic())};
    return val ? entry_to_format(val->first, val->second, instr) : nullptr;
}

///======================
/// RV32M implementation
///======================

std::unique_ptr<Format>
RV32M::validate_instruction(const Instruction &instr) const {
    // check if this instruction belongs to the parent
    auto parent_lookup{RV32I::validate_instruction(instr)};
    if (parent_lookup)
        return parent_lookup;

    // otherwise check in our own table
    const auto val{_mnemonic_table.lookup(instr.mnemonic())};
    return val ? entry_to_format(val->first, val->second, instr) : nullptr;
}
