/// \file
/// This file contains the Stream class template and associated specialisations.

#ifndef STREAM_HPP
#define STREAM_HPP

#include "ir.hpp"
#include "token.hpp"

#include <cstdint>
#include <optional>
#include <queue>

/// Acts as a safe queue with slightly different semantics
/// than std::queue.
template <class T> class Stream {
  private:
    std::queue<T> _container;

  public:
    Stream(std::initializer_list<T> l) : _container(l) {}

    /// \brief pushes an element to the queue of the stream.
    void push(const T &val);

    /// Reads from the head of the stream and removes the element,
    /// with defined behavior if the stream is empty.
    ///
    /// Typical Usage:
    /// \code
    ///     T val{};
    ///     while (val = stream.pop())
    ///         // some logic
    /// \endcode
    ///
    /// \returns the element at the head of the stream
    std::optional<T> pop();
};

///=================
/// Specialisations
///=================

/// Acts as a queue of 16bit instruction parcels as defined by the RISC-V spec.
/// Note an instruction may, and usually does, span over multiple parcels.
using ParcelStream = Stream<uint16_t>;

using IrStream = Stream<IrInstruction>;
using TokenStream = Stream<Token>;

///================
/// Implementation
///================

template <class T> void Stream<T>::push(const T &val) { _container.push(val); }

template <class T> std::optional<T> Stream<T>::pop() {
    const auto val{_container.front()};

    if (val == _container.end())
        return std::nullopt;

    _container.pop();
    return std::make_optional(val);
}

#endif
