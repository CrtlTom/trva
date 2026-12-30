/// \file
/// This file contains the implementation of the Lexer class

#include "lexer.hpp"
#include "token.hpp"

#include <sstream>
#include <string>

// clang-format off
const std::regex Lexer::integer_regex{
    "x[[:digit:]]{1,2})", // only accepts x.. notation for now, simplified the parser.
    std::regex::extended
};
const std::regex Lexer::register_regex{
    "([+,-]?[[:digit:]]+)|(0[x,b,o][[:digit:],a-f]+)",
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

std::optional<std::pair<TokenStream, LabelTable>>
Lexer::lex(std::istream &input, DiagnosticsHandler &diagnostics) const {
    TokenStream tk_stream{};
    LabelTable label_table{};

    size_t instr_number{0}; // just used for the labels
    size_t line_number{0};

    std::string buffer{};

    while (std::getline(input, buffer)) {
        std::istringstream line{buffer};

        // is the whole line just a label ?
        if (std::regex_match(buffer, label_line_regex)) {
            std::string label{};
            line >> label;

            // remove the : if it's stuck to the label name.
            if (label.back() == ':')
                label.pop_back();

            // add the label to the table
            if (!label_table.insert(label, instr_number)) {
                diagnostics.error(DebugInfo{line_number}, "duplicate label");
                return std::nullopt;
            }

            ++line_number;
            continue;
        }

        // read the mnemonic

        std::string lexem{};
        size_t char_number{0};

        if (!(line >> lexem))
            continue; // this is just an empty line

        char_number = static_cast<size_t>(line.gcount());
        tk_stream.push(
            Token{TokenType::Mnemonic, lexem, DebugInfo{line_number, char_number}});

        // read the three values
        for (auto i{0}; i < 3; ++i) {
            const bool read_failure{!(line >> lexem)};
            TokenType type{};
            char_number += static_cast<size_t>(line.gcount());

            if (read_failure) {
                diagnostics.error(DebugInfo{line_number, char_number},
                                  "failed to read next token");
                return std::nullopt;
            }

            if (std::regex_match(lexem, register_regex))
                type = TokenType::Register;
            else if (std::regex_match(lexem, integer_regex))
                type = TokenType::Integer;
            else if (std::regex_match(lexem, label_regex))
                type = TokenType::Label;
            else {
                diagnostics.error(DebugInfo{line_number, char_number}, "mangled token");
                return std::nullopt;
            }

            tk_stream.push(Token{type, lexem, DebugInfo{line_number, char_number}});
        }

        ++line_number;
        ++instr_number;
    }

    return std::make_pair(tk_stream, label_table);
}
