/// \file
/// This file contains the tables used by ISA profiles to identify formats and primers
/// associated with mnemonics.

#include "isa.hpp"

#define ENTRY(MNEMONIC, TYPE, ...)                                                       \
    {MNEMONIC, std::make_pair(EncodingFormat::TYPE, Primer{__VA_ARGS__})}

const MnemonicTable RV32I::_mnemonic_table{
    // clang-format off
    ENTRY("lui",    U, 0x37),
    ENTRY("auipc",  U, 0x17),

    ENTRY("jal",    J, 0x6f),
    ENTRY("jalr",   I, 0x67, 0x0),

    ENTRY("beq",    B, 0x63, 0x0),
    ENTRY("bne",    B, 0x63, 0x1),
    ENTRY("blt",    B, 0x63, 0x4),
    ENTRY("bge",    B, 0x63, 0x5),
    ENTRY("bltu",   B, 0x63, 0x6),
    ENTRY("bgeu",   B, 0x63, 0x7),

    ENTRY("lb",     I, 0x03, 0x0),
    ENTRY("lh",     I, 0x03, 0x1),
    ENTRY("lw",     I, 0x03, 0x2),
    ENTRY("lbu",    I, 0x03, 0x4),
    ENTRY("lhu",    I, 0x03, 0x5),

    ENTRY("sb",     S, 0x23, 0x0),
    ENTRY("sh",     S, 0x23, 0x1),
    ENTRY("sw",     S, 0x23, 0x2),

    ENTRY("addi",   I, 0x13, 0x0),
    ENTRY("slti",   I, 0x13, 0x2),
    ENTRY("sltiu",  I, 0x13, 0x3),
    ENTRY("xori",   I, 0x13, 0x4),
    ENTRY("ori",    I, 0x13, 0x6),
    ENTRY("andi",   I, 0x13, 0x7),

    ENTRY("slli",   R, 0x13, 0x1, 0x00),
    ENTRY("srli",   R, 0x13, 0x5, 0x00),
    ENTRY("srai",   R, 0x13, 0x5, 0x20),

    ENTRY("add",    R, 0x33, 0x0, 0x00),
    ENTRY("sub",    R, 0x33, 0x0, 0x20),
    ENTRY("sll",    R, 0x33, 0x1, 0x00),
    ENTRY("slt",    R, 0x33, 0x2, 0x00),
    ENTRY("sltu",   R, 0x33, 0x3, 0x00),
    ENTRY("xor",    R, 0x33, 0x4, 0x00),
    ENTRY("srl",    R, 0x33, 0x5, 0x00),
    ENTRY("sra",    R, 0x33, 0x5, 0x20),
    ENTRY("or",     R, 0x33, 0x6, 0x00),
    ENTRY("and",    R, 0x33, 0x7, 0x00),

    ENTRY("fence",  I, 0x0f, 0x0),
    // clang-format on
};

const MnemonicTable RV32M::_mnemonic_table{
    // clang-format off
    ENTRY("mul",    R, 0x33, 0x0, 0x0),
    ENTRY("mulh",   R, 0x33, 0x0, 0x1),
    ENTRY("mulhsu", R, 0x33, 0x0, 0x2),
    ENTRY("mulhu",  R, 0x33, 0x0, 0x3),
    ENTRY("div",    R, 0x33, 0x0, 0x4),
    ENTRY("divu",   R, 0x33, 0x0, 0x5),
    ENTRY("rem",    R, 0x33, 0x0, 0x6),
    ENTRY("remu",   R, 0x33, 0x0, 0x7),
    // clang-format on
};

// vim: ft=cpp
