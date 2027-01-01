/// \file
/// This file contains the implementation of the Formatter class
/// and child classes.

#include "formatter.hpp"

#include <iomanip>

void Formatter::format_stream(ParcelStream &parcel_stream) const {
    while (const auto parcel{parcel_stream.pop()})
        format_parcel(*parcel);
}

void IntelHex::format_parcel(uint16_t parcel) const {
    _output_stream << std::hex << std::showbase << std::internal << std::setfill('0')
                   << std::setw(6) << parcel << '\n';
}

void IntelHex::format_stream(ParcelStream &parcel_stream) const {
    _output_stream << "v2.0 raw\n";

    while (auto parcel{parcel_stream.pop()}) {
        uint32_t block{*parcel};

        parcel = parcel_stream.pop();
        if (parcel)
            block += static_cast<uint32_t>(*parcel << 16);

        _output_stream << std::hex << std::showbase << std::internal << std::setfill('0')
                       << std::setw(10) << block << '\n';
    }
}
