/// \file
/// basic test harness for now

#include "diagnostic.hpp"
#include "isa.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "stream.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>

#define TEST_FILE "test/general.s"

int main() {
    DiagnosticsHandler diagnostics{};
    std::ifstream input{TEST_FILE};

    if (!input.is_open()) {
        diagnostics.error(DebugInfo{}, "FATAL: unable to open file: " TEST_FILE);
        return 1;
    }

    const Lexer lexer{};
    const Parser parser{};
    const RV32I isa{};

    auto analysis{lexer.lex(input, diagnostics)};
    if (!analysis) {
        diagnostics.error(DebugInfo{}, "FATAL: failed lexical analysis");
        return 1;
    }

    auto ir{parser.parse(analysis->first, analysis->second, diagnostics)};
    if (!ir) {
        diagnostics.error(DebugInfo{}, "FATAL: failed parsing");
        return 1;
    }

    while (const auto instr{ir->pop()}) {
        const auto format{isa.validate_instruction(*instr, diagnostics)};

        if (!format) {
            diagnostics.error(DebugInfo{}, "FATAL: failed ");
            return 1;
        }

        ParcelStream parcels{*format};
        uint32_t encoding{
            static_cast<uint32_t>(parcels.pop().value() + (parcels.pop().value() << 16))};

        std::cout << std::hex << std::showbase << std::internal << std::setfill('0')
                  << std::setw(10) << encoding << '\n';
    }

    return 0;
}
