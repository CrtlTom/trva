/// \file
/// This file contains the implementation of the Token class

#include "token.hpp"

TokenType Token::type() const { return _type; }
const std::string &Token::value() const [[clang::lifetimebound]] { return _value; }

//===================
// Inherited methods
//===================

const DebugInfo &Token::info() const [[clang::lifetimebound]] { return _info; }
