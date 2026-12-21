// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#include "../include/Vault.hpp"

#include "../include/List.hpp"

#include <cstddef>
#include <exception>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

Vault& Vault::operator=(Vault&&) noexcept = default;

Vault::~Vault() = default;

bool Vault::addList(std::string_view name, std::unique_ptr<List>& list) noexcept {
    if (!list) return false;
    auto it = vault.lower_bound(name);
    if (it != vault.end() && it->first == name) return false;
    try {
        vault.emplace_hint(it, std::string(name), std::move(list));
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool Vault::renameList(std::string_view oldName, std::string_view newName) noexcept {
    auto oldNameIt = vault.find(oldName);
    if (oldNameIt == vault.end()) return false;
    if (oldName == newName) return true;
    if (vault.contains(newName)) return false;
    try {
        std::string newKey(newName);
        auto node = vault.extract(oldNameIt);
        node.key().swap(newKey);
        vault.insert(std::move(node));
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

void Vault::deleteList(std::string_view name) noexcept {
    if (auto it = vault.find(name); it != vault.end()) vault.erase(it);
}

bool Vault::hasList(std::string_view name) const noexcept {
    return vault.contains(name);
}

List* Vault::getList(std::string_view name) const noexcept {
    auto it = vault.find(name);
    return (it != vault.end()) ? it->second.get() : nullptr;
}

bool Vault::empty() const noexcept {
    return vault.empty();
}

std::size_t Vault::size() const noexcept {
    return vault.size();
}

void Vault::clear() noexcept {
    vault.clear();
}