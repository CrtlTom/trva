/// \file
/// This file contains the implementation of the OutputFormat
/// and child classes.

#include "output_format.hpp"

#include <iomanip>

void OutputFormat::format_stream(ParcelStream &parcel_stream,
                                 std::ostream &output) const {
    while (const auto parcel{parcel_stream.pop()})
        format_parcel(*parcel, output);
}

void IntelHex::format_parcel(uint16_t parcel, std::ostream &output) const {
    output << std::hex << std::showbase << std::internal << std::setfill('0')
           << std::setw(6) << parcel << '\n';
}

void IntelHex::format_stream(ParcelStream &parcel_stream, std::ostream &output) const {
    output << "v2.0 raw\n";

    while (auto parcel{parcel_stream.pop()}) {
        uint32_t block{*parcel};

        parcel = parcel_stream.pop();
        if (parcel)
            block += static_cast<uint32_t>(*parcel << 16);

        output << std::hex << std::showbase << std::internal << std::setfill('0')
               << std::setw(10) << block << '\n';
    }
}
