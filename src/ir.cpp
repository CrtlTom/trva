/// \file
/// This file contains the implementation of the IrInstruction class.

#include "ir.hpp"

uint32_t IrInstruction::r1() const { return _r1; }
uint32_t IrInstruction::r2() const { return _r2; }
uint32_t IrInstruction::r3() const { return _r3; }
const std::string &IrInstruction::mnemonic() const [[clang::lifetimebound]] {
    return _mnemonic;
}

///===================
/// Inherited methods
///===================

const DebugInfo &IrInstruction::info() const [[clang::lifetimebound]] {
    return _info;
}
