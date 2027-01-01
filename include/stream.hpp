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
    std::queue<T> _container{};

  public:
    Stream() = default;
    Stream(std::initializer_list<T> &&list) : _container{list} {}

    /// \brief pushes an element to the queue of the stream.
    void push(const T &val);

    /// \brief Reads from the head of the stream and removes the element,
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

    Stream &operator+=(Stream &&other);
};

//=================
// Specialisations
//=================

/// Acts as a stream of 16bit instruction parcels as defined by the RISC-V spec.
/// Note an instruction may, and usually does, span over multiple parcels.
using ParcelStream = Stream<uint16_t>;

/// Acts a stream for intermediate representation assembly
using IrStream = Stream<IrInstruction>;
/// Acts a stream for intermediate lexical tokens
using TokenStream = Stream<Token>;

//================
// Implementation
//================

template <class T> void Stream<T>::push(const T &val) { _container.push(val); }

template <class T> std::optional<T> Stream<T>::pop() {
    if (_container.empty())
        return std::nullopt;

    const auto val{_container.front()};
    _container.pop();
    return std::make_optional(val);
}

template <class T> Stream<T> &Stream<T>::operator+=(Stream &&other) {
    while (const auto val{other.pop()})
        push(*val);
    return *this;
}

#endif
