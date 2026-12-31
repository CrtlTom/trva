/// \file
/// This file contains the Parser class.

#ifndef PARSER_HPP
#define PARSER_HPP

#include "diagnostic.hpp"
#include "stream.hpp"
#include "table.hpp"

#include <optional>

/// Responsible for parsing tokens to produce the intermediate representation
/// of the assembly.
class Parser {
  private:
    /// \brief Subroutine of parse() meant specifically for evaluation of tokens
    /// representing a numeric value.
    std::optional<uint32_t> evaluate_value(TokenStream &tk_stream,
                                        const LabelTable &label_table,
                                        DiagnosticsHandler &diagnostics) const;

    std::optional<uint32_t> evaluate_integer(const Token &tk,
                                          DiagnosticsHandler &diagnostics) const;
    std::optional<uint32_t> evaluate_register(const Token &tk,
                                           DiagnosticsHandler &diagnostics) const;
    std::optional<uint32_t> evaluate_label(const Token &tk,
                                        const LabelTable &label_table,
                                        DiagnosticsHandler &diagnostics) const;

  public:
    /// \brief Parses all tokens in \p tk_stream to produce an IrStream of the assembly,
    /// emitting diagnostics as needed.
    ///
    /// \returns a valid IrStream on success, std::nullopt otherwise.
    std::optional<IrStream> parse(TokenStream &tk_stream, const LabelTable &label_table,
                                  DiagnosticsHandler &diagnostics) const;
};

#endif
