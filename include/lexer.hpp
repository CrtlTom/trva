/// \file
/// This file contains the Lexer class.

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
    /// \brief Performs lexical analysis on a given \p input stream,
    /// by tokenising the input whilst building the label table,
    /// emitting warnings or causing errors as needed.
    ///
    /// \returns a valid TokenStream and LabelTable on success, std::nullopt otherwise.
    std::optional<std::pair<TokenStream, LabelTable>>
    lex(std::istream &input, DiagnosticsHandler &diagnostics) const;
};

#endif
