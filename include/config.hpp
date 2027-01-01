/// \file
/// This file contains the definiton of the Config class.

#ifndef CONFIG_HPP
#define CONFIG_HPP

#include "diagnostic.hpp"
#include "formatter.hpp"
#include "isa.hpp"
#include "lexer.hpp"
#include "parser.hpp"

#include <fstream>
#include <iostream>
#include <memory>

/// Decides on and contains the assembler's configuration
class [[gsl::Owner]] Config {
  private:
    std::unique_ptr<Isa> _isa{};
    std::unique_ptr<Formatter> _formatter{};
    Lexer _lexer{};
    Parser _parser{};
    DiagnosticsHandler _diagnostics{};

    // these are only required if io is set to files,
    // in which case Config must have ownership over those streams.
    std::optional<std::ifstream> _input{};
    std::optional<std::ofstream> _output{};

  public:
    /// \brief Reads program arguments to decide on a configuration, may throw on bad
    /// arguments.
    Config(int argc, char *argv[]);

    const Isa &isa() const [[clang::lifetimebound]];
    const Formatter &formatter() const [[clang::lifetimebound]];
    const Lexer &lexer() const [[clang::lifetimebound]];
    const Parser &parser() const [[clang::lifetimebound]];

    std::istream &input() [[clang::lifetimebound]];
    std::ostream &output() [[clang::lifetimebound]];
    DiagnosticsHandler &diagnostics() [[clang::lifetimebound]];
};

#endif
