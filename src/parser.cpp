/// \file
/// This file contains the implementation of the Parser class

#include "parser.hpp"

#include <string>
#include <utility>

std::optional<IrStream> Parser::parse(TokenStream &tk_stream,
                                      const LabelTable &label_table,
                                      DiagnosticsHandler &diagnostics) const {
    IrStream ir_stream{};

    while (const auto tk{tk_stream.pop()}) {
        if (tk->type() != TokenType::Mnemonic) {
            diagnostics.error_debuggable(*tk, "expected mnemonic, got \"", tk->value(),
                                         "\"");
            return std::nullopt;
        }

        const auto mnemonic = tk->value();
        const auto r1{evaluate_value(tk_stream, label_table, diagnostics)};
        const auto r2{evaluate_value(tk_stream, label_table, diagnostics)};
        const auto r3{evaluate_value(tk_stream, label_table, diagnostics)};

        if (!r1)
            return std::nullopt;
        if (!r2)
            return std::nullopt;
        if (!r3)
            return std::nullopt;

        ir_stream.push(IrInstruction{*r1, *r2, *r3, std::move(mnemonic), tk->info()});

        // the token owning mnemonic goes out of scope here
    }

    return ir_stream;
}

//=================
// Private methods
//=================

std::optional<uint32_t> Parser::evaluate_value(TokenStream &tk_stream,
                                               const LabelTable &label_table,
                                               DiagnosticsHandler &diagnostics) const {
    const auto tk{tk_stream.pop()};

    if (!tk) {
        diagnostics.error_debuggable(*tk, "expected value token");
        return std::nullopt;
    }

    switch (tk->type()) {
    case TokenType::Label:
        return evaluate_label(*tk, label_table, diagnostics);
    case TokenType::Register:
        return evaluate_register(*tk, diagnostics);
    case TokenType::Integer:
        return evaluate_integer(*tk, diagnostics);
    case TokenType::Mnemonic:
    default:
        diagnostics.error_debuggable(*tk, "invalid or unknown token type for \"",
                                     tk->value(), "\"");
        return std::nullopt;
    }
}

std::optional<uint32_t> Parser::evaluate_integer(const Token &tk,
                                                 DiagnosticsHandler &diagnostics) const {
    try {
        return std::stoul(tk.value(), nullptr, 0);
    } catch (...) {
        diagnostics.error_debuggable(tk, "malformed integer token \"", tk.value(), "\"");
        return std::nullopt;
    }
}

std::optional<uint32_t> Parser::evaluate_register(const Token &tk,
                                                  DiagnosticsHandler &diagnostics) const {
    const auto value{tk.value()};

    if (value.front() != 'x' or value.length() < 2) {
        diagnostics.error_debuggable(tk, "malformed register token \"", value, "\"");
        return std::nullopt;
    }

    std::string_view reg_number{value};
    reg_number.remove_prefix(1);

    try {
        // we'll need to perform a copy here regardless, the string_view helps
        // make a single one.
        return std::stoul(static_cast<std::string>(reg_number), nullptr, 0);
    } catch (...) {
        diagnostics.error_debuggable(tk, "malformed register token \"", value, "\"");
        return std::nullopt;
    }
}

std::optional<uint32_t> Parser::evaluate_label(const Token &tk,
                                               const LabelTable &label_table,
                                               DiagnosticsHandler &diagnostics) const {
    const auto label{tk.value()};
    const auto position{label_table.lookup(label)};

    if (!position) {
        diagnostics.error_debuggable(tk, "unknown label \"", label, "\"");
        return std::nullopt;
    }

    return position;
}
