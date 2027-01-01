/// \file
/// This file contains the OutputFormat virtual class
/// and child classes.

#ifndef OUTPUT_FORMAT_HPP
#define OUTPUT_FORMAT_HPP

#include "stream.hpp"

#include <iostream>

/// Responsible for outputting the generated parcels in a given format.
class OutputFormat {
  public:
    /// \brief Pushes a single parcel to \p output.
    virtual void format_parcel(uint16_t parcel,
                               std::ostream &output = std::cout) const = 0;
    /// \brief Pushes the whole \p parcel_stream to \p output.
    virtual void format_stream(ParcelStream &parcel_stream,
                               std::ostream &output = std::cout) const;

    virtual ~OutputFormat() = default;
};

/// Outputs parcels in intel hex v2.0 raw format.
class IntelHex : public OutputFormat {
  public:
    /// \brief Additionaly appends the intel 'v2.0 raw' header at the start of the output.
    /// groups parcels in 4 byte blocks.
    void format_stream(ParcelStream &parcel_stream,
                       std::ostream &output = std::cout) const override;
    /// \brief outputs parcels in hexadecimal format
    void format_parcel(uint16_t parcel, std::ostream &output = std::cout) const override;
};

#endif
