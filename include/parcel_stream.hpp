/// \file
/// This file contains the declaration of the ParcelStream class

#ifndef PARCEL_STREAM_HPP
#define PARCEL_STREAM_HPP

#include <cstdint>
#include "stream.hpp"

/// Acts as a queue of 16bit instruction parcels as defined by the RISC-V spec.
/// Note an instruction may, and usually does, span over multiple parcels.
using ParcelStream = Stream<uint16_t>;

#endif
