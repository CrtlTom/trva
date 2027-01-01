/// \file
/// This file contains the Formatter virtual class
/// and child classes.

#ifndef OUTPUT_FORMAT_HPP
#define OUTPUT_FORMAT_HPP

#include "stream.hpp"

#include <iostream>

/// Acts as a formatting interface for a given output stream.
///
/// Note: it does not own this stream and thus must go out of scope before it.
class [[gsl::Pointer(std::ostream)]] Formatter {
  protected:
    std::ostream &_output_stream;

  public:
    Formatter(std::ostream &output [[clang::lifetimebound]] = std::cout)
        : _output_stream{output} {}

    /// \brief Pushes a single parcel to the output.
    virtual void format_parcel(uint16_t parcel) const = 0;
    /// \brief Pushes the whole \p parcel_stream to the output.
    virtual void format_stream(ParcelStream &parcel_stream) const;

    virtual ~Formatter() = default;
};

/// Outputs parcels in intel hex v2.0 raw format.
class IntelHex : public Formatter {
  public:
    /// \brief Additionaly appends the intel 'v2.0 raw' header at the start of the output.
    /// groups parcels in 4 byte blocks.
    void format_stream(ParcelStream &parcel_stream) const override;
    /// \brief outputs parcels in hexadecimal format
    void format_parcel(uint16_t parcel) const override;
};

#endif
