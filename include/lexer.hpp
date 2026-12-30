/// \file
/// This file contains the declaration of the Lexer class

#ifndef LEXER_HPP
#define LEXER_HPP

#include "diagnostic.hpp"
#include "stream.hpp"
#include "table.hpp"

#include <istream>
#include <optional>
#include <regex>
#include <utility>

/// Responsible for reading the input assembly, emitting an intermediate
/// representation of instructions and generating the label table.
class Lexer {
  private:
    static const std::regex integer_regex;
    static const std::regex register_regex;
    static const std::regex label_regex;
    static const std::regex label_line_regex;

  public:
    std::optional<std::pair<TokenStream, LabelTable>>
    lex(std::istream &input, DiagnosticsHandler &diagnostics) const;
};

#endif
