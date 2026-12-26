/// \file
/// This file contains the implementation of the ParcelStream class

#include "parcel_stream.hpp"

bool ParcelStream::empty() const { return container.empty(); }

void ParcelStream::push(uint16_t parcel) { container.push(parcel); }

uint16_t ParcelStream::pop() {
    const auto parcel = container.front();
    container.pop();
    return parcel;
}
