/// \file
/// This file contains the declaration of the Lexer class

#ifndef LEXER_HPP
#define LEXER_HPP

#include "label_table.hpp"
#include "stream.hpp"
#include <istream>
#include <utility>

/// Responsible for reading the input assembly, emitting an abstract
/// representation of instructions and generating the label table.
class Lexer {
  public:
    std::pair<InstructionStream, LabelTable> lex(std::istream input) const;
};

#endif
