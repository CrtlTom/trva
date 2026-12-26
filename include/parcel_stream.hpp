/// \file
/// This file contains the declaration of the ParcelStream class

#ifndef PARCEL_STREAM_HPP
#define PARCEL_STREAM_HPP

#include <cstdint>
#include <queue>

/// Acts as a queue of 16bit instruction parcels as defined by the RISC-V spec.
/// Note an instruction may, and usually does, span over multiple parcels.
class ParcelStream {
  private:
    std::queue<uint16_t> container;

  public:
    /// \brief checks if the stream is empty,
    /// this must be done before every call to pop().
    bool empty() const;

    /// \brief pushes a parcel to the queue of the stream.
    void push(uint16_t parcel);

    /// Reads from the head of the stream, if empty() is true,
    /// the behavior is undefined.
    ///
    /// \returns the parcel at the head of the stream
    uint16_t pop();
};

#endif
