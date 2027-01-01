/// \file
/// This file contains the declaration of diagnostics related classes

#ifndef DIAGNOSTIC_HPP
#define DIAGNOSTIC_HPP

#include <cstdint>
#include <iostream>

/// Provides a generic API to store and access basic information
/// necessary to emit diagnostics.
class DebugInfo;

/// Abstract class indicating a derived class can emit or be converted to a DebugInfo
/// object, provides a generic class to be handled by a DiagnosticsHandler object.
class Debuggable {
  public:
    // need to respect the rule of five because of the
    // user-declared virtual destructor.
    Debuggable() = default;
    Debuggable(const Debuggable &) = default;
    Debuggable(Debuggable &&) = default;
    Debuggable &operator=(const Debuggable &) = default;
    Debuggable &operator=(Debuggable &&) = default;

    /// \returns The DebugInfo associated with this Debuggable object.
    virtual const DebugInfo &info() const [[clang::lifetimebound]] = 0;

    virtual ~Debuggable();
};

class DebugInfo : public Debuggable {
  private:
    size_t _line_num{};
    size_t _char_num{};

  public:
    DebugInfo(size_t line_number = 0, size_t char_number = 0)
        : _line_num{line_number}, _char_num{char_number} {}

    /// \brief the line number of the input referred to by the DebugInfo object.
    size_t line_number() const;
    /// \brief the character number of the input referred to by the DebugInfo object
    /// starting from the beginning of the line.
    size_t char_number() const;

    const DebugInfo &info() const [[clang::lifetimebound]] override;
};

enum class LogLevel : uint8_t {
    // clang-format off
    None  = 0,
    Error = 1,
    Warn  = 2,
    Info  = 3,
    // clang-format on
};

/// Acts as the diagnostic API for a given output stream,
/// outputing DebugInfo in a standardised form, and ensuring a respected log level.
///
/// Note: it does not own this stream and thus must go out of scope before it.
class [[gsl::Pointer(std::ostream)]] DiagnosticsHandler {
  private:
    std::ostream &_output_stream;
    LogLevel _log_level{};

    void output_debuginfo(const DebugInfo &info);

  public:
    DiagnosticsHandler(std::ostream &output [[clang::lifetimebound]] = std::cerr,
                       const LogLevel &log_level = LogLevel::Warn)
        : _output_stream{output}, _log_level{log_level} {}

    /// \brief Emits an error with proper formatting.
    ///
    /// All \p args are forwarded to the underlying output stream with operator<<().
    /// Nothing will be emitted if the log_level is lower than LogLevel::Error.
    ///
    /// Typical usage:
    /// \code
    ///     diagnostics.error("this is error number ", 13);
    /// \endcode
    template <class... Args> void error(Args &...args);
    /// \brief Same as error, but first emits debug information on \p object.
    ///
    /// Typical usage:
    /// \code
    ///     diagnostics.error(obj, "unexpected error on ", obj.value());
    /// \endcode
    template <class... Args>
    void error_debuggable(const Debuggable &object, Args &...args);

    /// \brief same as error.
    template <class... Args> void warn(Args &...args);
    /// \brief same as error_debuggable.
    template <class... Args>
    void warn_debuggable(const Debuggable &object, Args &...args);

    /// \brief same as error.
    template <class... Args> void info(Args &...args);
    /// \brief same as error_debuggable.
    template <class... Args>
    void info_debuggable(const Debuggable &object, Args &...args);
};

//================
// Implementation
//================

// These functions are very similar, but require slightly different formatting

template <class... Args> void DiagnosticsHandler::warn(Args &...args) {
    if (_log_level < LogLevel::Warn)
        return;

    _output_stream << "\x1b[0;1m";
    _output_stream << "\x1b[35m" << "warning: " << "\x1b[0;1m";
    (_output_stream << ... << args) << std::endl;
    _output_stream << "\x1b[0m";
}

template <class... Args>
void DiagnosticsHandler::warn_debuggable(const Debuggable &object, Args &...args) {
    if (_log_level < LogLevel::Warn)
        return;

    output_debuginfo(object.info());
    warn(args...);
}

template <class... Args> void DiagnosticsHandler::error(Args &...args) {
    if (_log_level < LogLevel::Error)
        return;

    _output_stream << "\x1b[0;1m";
    _output_stream << "\x1b[31m" << "error: " << "\x1b[0;1m";
    (_output_stream << ... << args) << std::endl;
    _output_stream << "\x1b[0m";
}

template <class... Args>
void DiagnosticsHandler::error_debuggable(const Debuggable &object, Args &...args) {
    if (_log_level < LogLevel::Error)
        return;

    output_debuginfo(object.info());
    error(args...);
}

template <class... Args> void DiagnosticsHandler::info(Args &...args) {
    if (_log_level < LogLevel::Info)
        return;

    _output_stream << "\x1b[0;1m";
    _output_stream << "\x1b[36m" << "info: " << "\x1b[0;1m";
    (_output_stream << ... << args) << std::endl;
    _output_stream << "\x1b[0m";
}

template <class... Args>
void DiagnosticsHandler::info_debuggable(const Debuggable &object, Args &...args) {
    if (_log_level < LogLevel::Info)
        return;

    output_debuginfo(object.info());
    info(args...);
}

#endif
