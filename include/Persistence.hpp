// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <string_view>
#include <utility>

class Vault;

// Stores and retrieves settings and vault data.
namespace Persistence {

    // Loads 'settings' from the settings file. Returns success status.
    // Failure-atomic; loads into a temporary container first, rejecting empty or invalidly formatted files, unknown, duplicate or missing keys, and invalid or out-of-range values.
    template <std::size_t N>
    bool loadSettings(std::array<std::pair<std::string_view, unsigned int>, N>& settings);
    extern template bool loadSettings<4>(std::array<std::pair<std::string_view, unsigned int>, 4>&);

    // Saves 'settings' to the settings file. Returns success status.
    // Failure-atomic; writes to a temporary file before replacing the current settings file.
    template <std::size_t N>
    bool saveSettings(const std::array<std::pair<std::string_view, unsigned int>, N>& settings);
    extern template bool saveSettings<4>(const std::array<std::pair<std::string_view, unsigned int>, 4>&);

    // Reports load result and error counts.
    // Errors include malformed lines or duplicate names in the save file, or mid-process allocation failures.
    class LoadReport {

        public:

        void incrementBadLine() noexcept {
            if (badLineE < std::numeric_limits<std::size_t>::max()) ++badLineE;
            else badLineEOverflow = true;
        }
        void incrementDuplicate() noexcept {
            if (duplicateE < std::numeric_limits<std::size_t>::max()) ++duplicateE;
            else duplicateEOverflow = true;
        }
        void incrementBadAlloc() noexcept {
            if (badAllocE < std::numeric_limits<std::size_t>::max()) ++badAllocE;
            else badAllocEOverflow = true;
        }

        enum class Result : unsigned char {F_FS_Exist, F_FS_Size, F_Open, F_Partial, F_NotFound, S_EmptyFile, S_Partial, S_Full};

        void setResult(Result r) noexcept { result = r; }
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

        private:

        std::size_t badLineE = 0, duplicateE = 0, badAllocE = 0;
        bool badLineEOverflow = false, duplicateEOverflow = false, badAllocEOverflow = false;
        Result result;

    };

    // Loads 'vault' from the save file and returns the load report.
    // Failure-atomic when 'rejectPartial' is true. Fault-tolerant otherwise; the successfully parsed subset will replace the current vault. Either way, non-empty save files are loaded into a temporary Vault first.
    LoadReport loadVault(Vault& vault, bool rejectPartial);

    // Returns the name of the save file.
    const char* saveFileName() noexcept;

    // Returns whether the save file exists, or nullopt if the filesystem query fails.
    std::optional<bool> saveFileExists() noexcept;

    enum class SaveResult : unsigned char {F_Open, F_Write, F_Close, F_Rename, S_Partial, S_Full};

    // Saves 'vault' to the save file using shortest-round-trip decimal representations and returns the save result.
    // Failure-atomic when 'rejectPartial' is true. Otherwise, partial data may be saved. Either way, writes to a temporary file before replacing the current save file.
    SaveResult saveVault(const Vault& vault, bool rejectPartial);

}