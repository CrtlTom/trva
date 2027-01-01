/// \file
/// This file contains the implementation of the Config class.

#include "config.hpp"

#include <stdexcept>
#include <string>
#include <vector>

Config::Config(int argc, char *argv[]) {
    // convert C-style args to a vector of strings
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunsafe-buffer-usage"
    std::vector<std::string> args{argv, argv + argc};
#pragma clang diagnostic pop

    // set default values
    _isa = std::make_unique<RV32M>();
    _formatter = std::make_unique<IntelHex>();

    if (args.size() <= 1)
        return;

    // read input file
    _input = std::ifstream{args.at(1)};
    if (!_input) {
        _diagnostics.error("FATAL: bad filename \"", args.at(1), "\"");
        throw std::domain_error{"bad filename"};
    }

    if (args.size() <= 2)
        return;

    // read isa
    const auto isa_name{args.at(2)};
    if (isa_name == "RV32I")
        _isa = std::make_unique<RV32M>();
    else if (isa_name == "RV32M")
        ; // already the default
    else {
        _diagnostics.error("FATAL: bad isa name \"", isa_name, "\"");
        throw std::domain_error{"bad isa name"};
    }
}

//=========
// getters
//=========

const Isa &Config::isa() const [[clang::lifetimebound]] {
    if (!_isa)
        throw std::bad_alloc{};
    return *_isa;
}
const Formatter &Config::formatter() const [[clang::lifetimebound]] {
    if (!_formatter)
        throw std::bad_alloc{};
    return *_formatter;
}
const Lexer &Config::lexer() const [[clang::lifetimebound]] { return _lexer; }
const Parser &Config::parser() const [[clang::lifetimebound]] { return _parser; }

std::istream &Config::input() [[clang::lifetimebound]] {
    if (_input)
        return *_input;
    return std::cin;
}

std::ostream &Config::output() [[clang::lifetimebound]] {
    if (_output)
        return *_output;
    return std::cout;
}

DiagnosticsHandler &Config::diagnostics() [[clang::lifetimebound]] {
    return _diagnostics;
}
