/// \file
/// This file contains the OutputFormat virtual class
/// and child classes.

#ifndef OUTPUT_FORMAT_HPP
#define OUTPUT_FORMAT_HPP

#include "stream.hpp"

#include <iostream>

class OutputFormat {
  public:
    virtual void format_parcel(uint16_t parcel,
                               std::ostream &output = std::cout) const = 0;
    virtual void format_stream(ParcelStream &parcel_stream,
                               std::ostream &output = std::cout) const;

    virtual ~OutputFormat() = default;
};

class Hexadecimal : public OutputFormat {
    void format_parcel(uint16_t parcel, std::ostream &output = std::cout) const override;
};

#endif
