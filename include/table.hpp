/// \file
/// This file contains the Table class template and associated specialisation.

#ifndef TABLE_HPP
#define TABLE_HPP

#include "format.hpp"
#include "primer.hpp"

#include <optional>
#include <string>
#include <unordered_map>

/// Acts as a safe map with different semantics.
/// Supports dynamic insertions and lookup in amortised constant time.
/// A (key,value) pair can never be changed or removed after it has been inserted.
template <class K, class T> class Table {
  private:
    std::unordered_map<K, T> _container;

  public:
    Table(std::initializer_list<std::pair<K, T>> list) : _container(list) {}

    /// Looks up the value associated with \p key.
    ///
    /// Typical usage:
    /// \code
    ///     Table<std::string, int> table{};
    ///     ...
    ///     auto res{table.lookup(key);
    ///     int value{res.value_or(0)};
    /// \endcode
    ///
    /// \returns the wrapped value if the key is valid, std::nullopt otherwise
    std::optional<T> lookup(K &&key) const;

    /// Inserts a new \p key mapped to \p value in the table.
    /// If \p key is already mapped, nothing happens.
    ///
    /// Typical usage:
    /// \code
    ///     Table<std::string, int> table{};
    ///     ...
    ///     if (!table.insert("l0", 12))
    ///         // error logic
    /// \endcode
    ///
    /// \returns true on successful insertion, false otherwise.
    bool insert(K &&key, T value);
    bool insert(const K &key, T value);
};

///=================
/// Specialisations
///=================

/// Maps a label name to it's position, ie, the order of the instruction it leads to
/// starting from 0.
using LabelTable = Table<std::string, int>;

/// Maps a mnemonic to the format type and requisite primer to be identified by the ISA.
using MnemonicTable = Table<std::string, std::pair<FormatType, Primer>>;

///================
/// Implementation
///================

template <class K, class T> std::optional<T> Table<K, T>::lookup(K &&key) const {
    const auto val{_container.find(key)};
    return val == _container.end() ? std::nullopt : std::make_optional(val->second);
}

/// constructs an element in-place with the moved key
template <class K, class T> bool Table<K, T>::insert(K &&key, T value) {
    return _container.try_emplace(key, value).second;
}
/// copies the key to the table
template <class K, class T> bool Table<K, T>::insert(const K &key, T value) {
    return _container.insert(std::make_pair(key, value)).second;
}

#endif
