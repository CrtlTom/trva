/// \file
/// This contains the implementation of diagnostics related classes

#include "diagnostic.hpp"

// The destructor is defined here so that the abstract class's
// vtable will only be emitted in this translation unit.
Debuggable::~Debuggable() = default;

///===========
/// DebugInfo
///===========

size_t DebugInfo::line_number() const { return _line_num; }
size_t DebugInfo::char_number() const { return _char_num; }

///====================
/// DiagnosticsHandler
///====================

// These functions are very similar, but require slightly different formatting

void DiagnosticsHandler::warn(const Debuggable &object, const std::string &message) {
    warn(object.info(), message);
}
void DiagnosticsHandler::error(const Debuggable &object, const std::string &message) {
    error(object.info(), message);
}
void DiagnosticsHandler::info(const Debuggable &object, const std::string &message) {
    info(object.info(), message);
}

void DiagnosticsHandler::warn(const DebugInfo &info, const std::string &message) {
    if (LogLevel::Warn > _log_level)
        return;

    _output_stream << info.line_number() << ":" << info.char_number()
                   << " warning:" << message << std::endl;
}

void DiagnosticsHandler::error(const DebugInfo &info, const std::string &message) {
    if (LogLevel::Error > _log_level)
        return;

    _output_stream << info.line_number() << ":" << info.char_number()
                   << " error:" << message << std::endl;
}

void DiagnosticsHandler::info(const DebugInfo &info, const std::string &message) {
    if (LogLevel::Info > _log_level)
        return;

    _output_stream << info.line_number() << ":" << info.char_number()
                   << " info:" << message << std::endl;
}
