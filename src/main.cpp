/// \file
/// basic test harness for now

#include "diagnostic.hpp"
#include "isa.hpp"
#include "lexer.hpp"
#include "output_format.hpp"
#include "parser.hpp"
#include "stream.hpp"

#include <fstream>

#define TEST_FILE "test/general.s"

int main() {
    DiagnosticsHandler diagnostics{};
    std::ifstream input{TEST_FILE};

    if (!input.is_open()) {
        diagnostics.error("FATAL: unable to open file: " TEST_FILE);
        return 1;
    }

    const Lexer lexer{};
    const Parser parser{};
    const RV32I isa{};
    const IntelHex formatter{};

    auto analysis{lexer.lex(input, diagnostics)};
    if (!analysis) {
        diagnostics.error("FATAL: failed lexical analysis");
        return 1;
    }

    auto ir{parser.parse(analysis->first, analysis->second, diagnostics)};
    if (!ir) {
        diagnostics.error("FATAL: failed parsing");
        return 1;
    }

    ParcelStream parcels{};
    while (const auto instr{ir->pop()}) {
        const auto encoding{isa.validate_instruction(*instr, diagnostics)};

        if (!encoding) {
            diagnostics.error("FATAL: failed ");
            return 1;
        }

        parcels += *encoding;
    }

    formatter.format_stream(parcels);

    return 0;
}
