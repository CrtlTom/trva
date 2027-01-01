/// \file
/// This file contains the Table class template and associated specialisation.

#ifndef TABLE_HPP
#define TABLE_HPP

#include "encoding.hpp"
#include "primer.hpp"

#include <map>
#include <optional>
#include <string>

/// Acts as a safe map with different semantics.
/// Supports dynamic insertions and lookup in amortised logarithmic time.
/// A (key,value) pair can never be changed or removed after it has been inserted.
template <class K, class T> class Table {
  private:
    /// The original plan was to use an unordered_map for O(1) operations,
    /// however c++17 was apparently designed to blow it's own head off at the mere
    /// sight of a const unordered_map. Maybe the whole language is just a practical joke.
    std::map<K, T> _container{};

  public:
    Table() = default;
    Table(std::initializer_list<std::pair<K, T>> &&list) : _container{list} {}

    /// \brief Looks up the value associated with \p key.
    ///
    /// Typical usage:
    /// \code
    ///     Table<std::string, int> table{};
    ///     ...
    ///     auto res{table.lookup(key);
    ///     int value{res.value_or(0)};
    /// \endcode
    ///
    /// \returns the wrapped value reference if the key is valid, std::nullopt otherwise.
    //
    // I would've liked this to return an std::optional<const  &T>, but std::optional<T &>
    // has only been standardised in c++26.
    std::optional<const T> lookup(const K &key) const;

    /// \brief Inserts a new \p key mapped to \p value in the table.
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
    bool insert(const K &key, const T &val);
};

//=================
// Specialisations
//=================

/// Maps a label name to it's position, ie, the order of the instruction it leads to
/// starting from 0.
using LabelTable = Table<const std::string, const size_t>;

/// Maps a mnemonic to the format type and requisite primer to be identified by the ISA.
using MnemonicTable = Table<const std::string, const std::pair<EncodingFormat, Primer>>;

//================
// Implementation
//================

template <class K, class T> std::optional<const T> Table<K, T>::lookup(const K &key) const {
    const auto val{_container.find(key)};
    return val == _container.end() ? std::nullopt : std::make_optional(val->second);
}

template <class K, class T> bool Table<K, T>::insert(const K &key, const T &val) {
    return _container.try_emplace(key, val).second;
}

#endif
