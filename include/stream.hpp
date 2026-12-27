/// \file
/// This file contains the Stream class template

#ifndef STREAM_HPP
#define STREAM_HPP

#include <optional>
#include <queue>

/// Acts as a safe queue with slightly different semantics
/// than std::queue.
template <class T> class Stream {
  private:
    std::queue<T> container;

  public:
    Stream(std::initializer_list<T> l) : container(l) {}

    /// \brief pushes an element to the queue of the stream.
    void push(T &&val);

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

// Implementation

template <class T> void Stream<T>::push(T &&val) { container.push(val); }

template <class T> std::optional<T> Stream<T>::pop() {
    const auto val{container.front()};

    if (val == container.end())
        return std::nullopt;

    container.pop();
    return std::make_optional(val);
}

#endif
