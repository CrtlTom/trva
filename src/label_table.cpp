/// \file
/// This file contains the implementation of the LabelTable class

#include "label_table.hpp"

std::optional<int> LabelTable::lookup(const std::string &label) const {
    const auto val{_container.find(label)};
    return val == _container.end() ? std::nullopt : std::make_optional(val->second);
}

/// constructs an element in-place with the moved label
bool LabelTable::insert(std::string &&label, int position) {
    return _container.try_emplace(label, position).second;
}
/// copies the label to the table
bool LabelTable::insert(const std::string &label, int position) {
    return _container.insert(std::make_pair(label, position)).second;
}
