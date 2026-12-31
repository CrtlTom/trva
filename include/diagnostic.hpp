/// \file
/// This file contains the declaration of diagnostics related classes

#ifndef DIAGNOSTIC_HPP
#define DIAGNOSTIC_HPP

#include <cstdint>
#include <iostream>
#include <string>

/// Provides a generic API to store and access basic information
/// necessary to emit diagnostics.
class DebugInfo {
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
};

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
    LogLevel _log_level;

  public:
    DiagnosticsHandler(std::ostream &output [[clang::lifetimebound]] = std::cerr,
                       const LogLevel &log_level = LogLevel::Warn)
        : _output_stream{output}, _log_level{log_level} {}

    /// \brief Emits a \p message concerning \p object at log level Warn.
    ///
    /// Typical usage:
    /// \code
    ///     handler.warn(object, "this is a warning message");
    /// \endcode
    void warn(const Debuggable &object, const std::string &message);
    void warn(const DebugInfo &info, const std::string &message);
    /// \brief Emits a \p message concerning \p object at log level Error.
    ///
    /// Typical usage:
    /// \code
    ///     handler.warn(object, "this is an error message");
    /// \endcode
    void error(const Debuggable &object, const std::string &message);
    void error(const DebugInfo &info, const std::string &message);
    /// \brief Emits a \p message concerning \p object at log level Info.
    ///
    /// Typical usage:
    /// \code
    ///     handler.warn(object, "this is an info message");
    /// \endcode
    void info(const Debuggable &object, const std::string &message);
    void info(const DebugInfo &info, const std::string &message);
};

#endif
