/// \file
/// This file contains the implementation of the Config class.

#include "config.hpp"

#include <stdexcept>
#include <string>
#include <string_view>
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
}

//=========
// getters
//=========

const Isa &Config::isa() const [[clang::lifetimebound]] {
    return *_isa; // this pointer must be valid after construction
}
const Formatter &Config::formatter() const [[clang::lifetimebound]] {
    return *_formatter; // this pointer must be valid after construction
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
