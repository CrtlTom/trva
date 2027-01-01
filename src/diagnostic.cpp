/// \file
/// This contains the implementation of diagnostics related classes

#include "diagnostic.hpp"

// The destructor is defined here so that the abstract class's
// vtable will only be emitted in this translation unit.
Debuggable::~Debuggable() = default;

//===========
// DebugInfo
//===========

size_t DebugInfo::line_number() const { return _line_num; }
size_t DebugInfo::char_number() const { return _char_num; }
const DebugInfo &DebugInfo::info() const [[clang::lifetimebound]] { return *this; }

//====================
// DiagnosticsHandler
//====================

void DiagnosticsHandler::output_debuginfo(const DebugInfo &info) {
    _output_stream << "\x1b[0;1m";
    _output_stream << info.line_number() << ":" << info.char_number() << " ";
}

