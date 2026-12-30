/// \file
/// This file contains the definition of the Token class.

#ifndef TOKEN_HPP
#define TOKEN_HPP

#include "diagnostic.hpp"

enum class TokenType {
    Mnemonic,
    Label,
    Register,
    Integer,
};

class Token : Debuggable {
  private:
    std::string _value{};
    DebugInfo _info{};
    TokenType _type{};

  public:
    Token() {}
    Token(TokenType type, const std::string &value, DebugInfo dbg_info = DebugInfo{})
        : _value{value}, _info{dbg_info}, _type{type} {}

    TokenType type() const;
    const std::string &value() const [[clang::lifetimebound]];

    virtual const DebugInfo &info() const [[clang::lifetimebound]] override;

    ~Token() override;
};

#endif
