/// \file
/// This file contains the implementation of the LabelTable class

#include "label_table.hpp"

std::optional<int> LabelTable::lookup(const std::string &label) const {
    const auto val{_container.find(label)};
    return val == _container.end() ? std::nullopt : std::make_optional(val->second);
}

bool LabelTable::insert(std::string &&label, int position) {
    return _container.try_emplace(std::move(label), position).second;
}
