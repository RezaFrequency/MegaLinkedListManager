// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <string_view>
#include <utility>

class List;
class Vault;

// Owns application state (the vault and settings).
// Serves as the access point for settings, Vault, and Persistence operations.
class Application {

    // Database
    std::unique_ptr<Vault> vault;

    // Multi-state-ready Settings
    std::array<std::pair<std::string_view, unsigned int>, 4> settings = {{
        {"Auto Load", 0},
        {"Auto Save", 0},
        {"Partial Load", 0},
        {"Partial Save", 0}
    }};

    Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    public:

    // Returns the single Application instance.
    static Application& getInstance();

    ~Application();

    // ==== Vault Operations ====

    enum class CreateListResult : unsigned char {F_DuplicateName, F_BadAlloc, F_AddList, Success};

    // Creates an empty list and transfers its ownership to the vault.
    // Returns creation result and a non-owning pointer to the new list, or nullptr on failure.
    std::pair<CreateListResult, List*> createList(std::string_view name) noexcept;

    // Renames a list.
    // Failure-atomic; returns false if 'oldName' is missing, 'newName' already exists or a failure occurs. Returns true otherwise.
    bool renameList(std::string_view oldName, std::string_view newName) noexcept;

    // Deletes a list by 'name'.
    void deleteList(std::string_view name) noexcept;

    // Returns whether a list with 'name' exists.
    bool hasList(std::string_view name) const noexcept;

    // Returns a non-owning pointer to the list named 'name', or nullptr if it doesn't exist.
    List* getList(std::string_view name) const noexcept;

    // Returns whether the vault is empty.
    bool emptyVault() const noexcept;

    // Returns the number of stored lists.
    std::size_t vaultSize() const noexcept;

    // Deletes all stored lists.
    void clearLists() noexcept;

    // Iterates over stored lists in name order and calls 'visitor' for each list.
    // Iteration stops if 'visitor' returns false.
    void visitLists(const std::function<bool(std::string_view, const List*)>& visitor) const;

    // ==== Settings Operations ====

    // Loads settings from persistent storage. Returns success status.
    bool loadSettings();

    // Saves the current settings to persistent storage. Returns success status.
    bool saveSettings() const noexcept;

    // Iterates over settings and calls 'visitor' for each one.
    template <std::invocable<std::string_view, unsigned int> F>
    void visitSettings(F&& visitor) const {
        for (const auto& [setting, value] : settings) visitor(setting, value);
    }

    // Toggles a setting by its 1-based 'ordinal'. Returns success status.
    // Failure-atomic; restores the previous value if persistence fails.
    bool changeSetting(unsigned int ordinal) noexcept;

    // Returns a setting value, or nullopt if 'name' isn't present.
    std::optional<unsigned int> getSetting(std::string_view name) const noexcept;

    // ==== Persistence Operations ====

    // Returns the name of the save file.
    const char* saveFileName() const noexcept;

    // Returns whether the save file exists, or nullopt if the filesystem query fails.
    std::optional<bool> saveFileExists() const noexcept;

    // Reports the result and error counts of a vault load operation.
    class LoadReport {

        public:

        enum class Result : unsigned char {Fail, F_FS_Exist, F_FS_Size, F_Open, F_Partial, F_NotFound, S_EmptyFile, S_Partial, S_Full};

        private:

        std::size_t badLineE, duplicateE, badAllocE;
        bool badLineEOverflow, duplicateEOverflow, badAllocEOverflow;
        Result result;

        public:

        // Constructs an unsuccessful load report.
        LoadReport() noexcept :
            badLineE(0),
            duplicateE(0),
            badAllocE(0),
            badLineEOverflow(false),
            duplicateEOverflow(false),
            badAllocEOverflow(false),
            result(Result::Fail) {
        }

        LoadReport(std::size_t bl, std::size_t du, std::size_t ba, bool blO, bool duO, bool baO, Result r) noexcept :
            badLineE(bl),
            duplicateE(du),
            badAllocE(ba),
            badLineEOverflow(blO),
            duplicateEOverflow(duO),
            badAllocEOverflow(baO),
            result(r) {
        }

        Result getResult() const noexcept { return result; }

        std::size_t badLineCount() const noexcept { return badLineE; }
        std::size_t duplicateCount() const noexcept { return duplicateE; }
        std::size_t badAllocCount() const noexcept { return badAllocE; }

        bool badLineOverflow() const noexcept { return badLineEOverflow; }
        bool duplicateOverflow() const noexcept { return duplicateEOverflow; }
        bool badAllocOverflow() const noexcept { return badAllocEOverflow; }

        bool hasError() const noexcept {
            return (badLineE != 0 || duplicateE != 0 || badAllocE != 0);
        }

    };

    // Loads the vault according to the "Partial Load" setting unless 'ignorePartialPolicy' is true.
    // Returns the load report; MLLM exceptions are propagated, while other standard exceptions produce a Fail result.
    LoadReport loadVault(bool ignorePartialPolicy);

    enum class SaveResult : unsigned char {Fail, F_Open, F_Write, F_Close, F_Rename, S_Partial, S_Full};

    // Saves the vault according to the "Partial Save" setting unless 'ignorePartialPolicy' is true.
    // Returns the save result; standard exceptions produce a Fail result.
    SaveResult saveVault(bool ignorePartialPolicy) const noexcept;

};