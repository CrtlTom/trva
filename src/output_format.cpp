/// \file
/// This file contains the implementation of the OutputFormat
/// and child classes.

#include "output_format.hpp"

#include <iomanip>

void OutputFormat::format_stream(ParcelStream &parcel_stream, std::ostream &output) const {
    while (const auto parcel{parcel_stream.pop()})
        format_parcel(*parcel, output);
}

void Hexadecimal::format_parcel(uint16_t parcel, std::ostream &output) const {
    output << std::hex << std::showbase << std::internal << std::setfill('0')
           << std::setw(10) << parcel << '\n';
}
