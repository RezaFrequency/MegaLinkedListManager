// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>

class List;

// Owns List objects by name.
// Provides insertion, deletion, renaming, lookup, and visitation.
class Vault {
    
    // std::map with a transparent comparator; allowing heterogeneous lookups, to avoid temporary std::string constructions.
    std::map<std::string, std::unique_ptr<List>, std::less<>> vault;
    
    public:

    // Constructs an empty Vault.
    Vault() noexcept = default;

    Vault(const Vault&) = delete;
    Vault& operator=(const Vault&) = delete;

    Vault(Vault&&) noexcept = default;
    Vault& operator=(Vault&&) noexcept;

    ~Vault();

    // Transfers 'list' ownership to 'vault' under 'name'. Returns whether the list was added.
    // Failure-atomic; caller retains 'list' ownership if 'name' already exists or allocations fail.
    bool addList(std::string_view name, std::unique_ptr<List>& list) noexcept;

    // Renames a list without recreating or transferring ownership of its associated unique pointer.
    // Returns false if 'oldName' is missing, 'newName' already exists or its string allocation fails. Returns true otherwise.
    // Failure-atomic; 'vault' remains unchanged if string allocation fails.
    bool renameList(std::string_view oldName, std::string_view newName) noexcept;

    // Deletes a list by 'name'.
    void deleteList(std::string_view name) noexcept;

    // Returns whether a list with 'name' exists.
    bool hasList(std::string_view name) const noexcept;

    // Returns a non-owning pointer to the list named 'name', or nullptr if it doesn't exist.
    List* getList(std::string_view name) const noexcept;

    // Returns whether 'vault' is empty.
    bool empty() const noexcept;

    // Returns the number of stored lists.
    std::size_t size() const noexcept;

    // Deletes all stored lists.
    void clear() noexcept;

    // Iterates over stored lists in name order and calls 'visitor' for each list.
    // Iteration stops if 'visitor' returns false.
    template <std::predicate<std::string_view, const List*> F>
    void visitLists(F&& visitor) const {
        for (const auto& [name, list] : vault) if (!visitor(name, list.get())) break;
    }

};