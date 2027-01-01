/// \file
/// Orchestrates the assembly pipeline.

#include "config.hpp"
#include "stream.hpp"

int main(int argc, char *argv[]) {
    Config config{argc, argv};
    DiagnosticsHandler &diagnostics{config.diagnostics()};

    std::istream &input{config.input()};

    auto analysis{config.lexer().lex(input, diagnostics)};
    if (!analysis) {
        diagnostics.error("FATAL: failed lexical analysis");
        return 1;
    }

    auto ir{config.parser().parse(analysis->first, analysis->second, diagnostics)};
    if (!ir) {
        diagnostics.error("FATAL: failed parsing");
        return 1;
    }

    ParcelStream parcels{};
    while (const auto instr{ir->pop()}) {
        const auto encoding{config.isa().validate_instruction(*instr, diagnostics)};

        if (!encoding) {
            diagnostics.error("FATAL: failed instruction validation");
            return 1;
        }

        parcels += *encoding;
    }

    config.formatter().format_stream(parcels);

    return 0;
}
