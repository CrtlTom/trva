/// \file
/// This file contains the regular expressions use by the Lexer
/// to identify token types.

#include "lexer.hpp"

// clang-format off
const std::regex Lexer::integer_regex{
    "([+,-]?[[:digit:]]+)|(0[x,b,o][[:digit:],a-f]+)",
    std::regex::extended
};
const std::regex Lexer::register_regex{
    "x[[:digit:]]{1,2}", // only accepts x.. notation for now, simplified the parser.
    std::regex::extended
};
const std::regex Lexer::label_regex{
    "[[:alnum:]]+",
    std::regex::extended
};
const std::regex Lexer::label_line_regex{
    "[[:alnum:]]+[[:space:]]*:[[:space:]]*",
    std::regex::extended
};
// clang-format on

// vim: ft=cpp
