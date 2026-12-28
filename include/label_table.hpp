/// \file
/// This file contains the declaration of the LabelTable class

#ifndef LABEL_TABLE_HPP
#define LABEL_TABLE_HPP

#include <optional>
#include <string>
#include <unordered_map>

/// Maps a label name to it's position, ie, the order of the instruction it leads to
/// starting from 0. Supports dynamic insertions and lookup in amortised constant time.
/// A key/value pair can never be changed or removed after it has been inserted.
class LabelTable {
  private:
    std::unordered_map<std::string, int> _container;

  public:
    LabelTable(std::initializer_list<std::pair<const std::string, int>> list)
        : _container(list) {}

    /// Looks up the position associated with \p label.
    ///
    /// Typical usage:
    /// \code
    ///     auto res{labeltable.lookup("label");
    ///     int position{res.value_or(0)};
    /// \endcode
    ///
    /// \returns the wrapped position if the label is valid, std::nullopt otherwise
    std::optional<int> lookup(const std::string &label) const;

    /// Inserts a new \p label mapped to \p position in the table.
    ///
    /// Typical usage:
    /// \code
    ///     if (!labeltable.insert("l0", 12))
    ///         // error logic
    /// \endcode
    ///
    /// \returns true on successful insertion, nothing happens on failure.
    bool insert(std::string &&label, int position);
    bool insert(const std::string &label, int position);
};

#endif
