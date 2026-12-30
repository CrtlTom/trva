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

/// Basic lexical token, only defined by its lexical category (type) and its value.
class Token : public Debuggable {
  private:
    std::string _value{};
    DebugInfo _info{};
    TokenType _type{};

  public:
    Token() = default;
    Token(TokenType type, const std::string &value, DebugInfo dbg_info = DebugInfo{})
        : _value{value}, _info{dbg_info}, _type{type} {}

    /// \brief The token's lexical category
    TokenType type() const;
    /// \brief The token's value
    const std::string &value() const [[clang::lifetimebound]];

    const DebugInfo &info() const [[clang::lifetimebound]] override;

    ~Token() override;
};

#endif
