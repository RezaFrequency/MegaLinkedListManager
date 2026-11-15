// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#include "../include/Persistence.hpp"

#include "../include/fInput.hpp"
#include "../include/List.hpp"
#include "../include/Vault.hpp"

#include <array>
#include <cstddef>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <new>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

namespace {
    constexpr const char* settingscsv = "MLLM_settings.csv";
    constexpr const char* settingstmp = "MLLM_settings.tmp";
    constexpr const char* savecsv = "MLLM_vault.csv";
    constexpr const char* savetmp = "MLLM_vault.tmp";
}

template <std::size_t N>
bool Persistence::loadSettings(std::array<std::pair<std::string_view, unsigned int>, N>& settings) {
    std::error_code ec;
    if (!std::filesystem::exists(settingscsv, ec)) {
        if (ec) return false;
        return true;
    }
    auto fileSize = std::filesystem::file_size(settingscsv, ec);
    if (ec || fileSize == 0) return false;
    std::ifstream saveFile(settingscsv);
    if (!saveFile.is_open()) return false;

    std::array<unsigned int, N> tempValues = {};
    std::array<bool, N> seen = {};
    std::string line;
    unsigned int settingValue;
    std::size_t itemsCount = 0;

    while (fInput::getline(saveFile, line)) {
        const std::string::size_type commaPtr = line.find(',');
        if (commaPtr == std::string::npos) return false;
        const std::string_view setting = {line.data(), commaPtr};
        std::size_t index = N;
        for (std::size_t i = 0; i < N; ++i)
            if (settings[i].first == setting) {
                index = i;
                break;
            }
        if (index == N || seen[index]) return false;
        if (!fInput::isUnsigned(std::string_view{line}.substr(commaPtr + 1), settingValue) || settingValue > 1) return false;
        tempValues[index] = settingValue;
        seen[index] = true;
        ++itemsCount;
    }
    if (itemsCount != N) return false;

    for (std::size_t i = 0; i < N; ++i) settings[i].second = tempValues[i];
    return true;
}

template bool Persistence::loadSettings<4>(std::array<std::pair<std::string_view, unsigned int>, 4>&);

template <std::size_t N>
bool Persistence::saveSettings(const std::array<std::pair<std::string_view, unsigned int>, N>& settings) {
    std::error_code ec;
    auto badSave = [&ec]() {
        std::filesystem::remove(settingstmp, ec);
        return false;
    };

    std::ofstream tempFile(settingstmp);
    if (!tempFile.is_open()) return badSave();

    for (const auto& [name, value] : settings) {
        tempFile << name << ',' << value << std::endl;
        if (!tempFile) {
            tempFile.close();
            return badSave();
        }
    }

    tempFile.close();
    if (!tempFile) return badSave();

    std::filesystem::rename(settingstmp, settingscsv, ec);
    if (ec) return badSave();
    return true;
}

template bool Persistence::saveSettings<4>(const std::array<std::pair<std::string_view, unsigned int>, 4>&);

Persistence::LoadReport Persistence::loadVault(Vault& vault, bool rejectPartial) {
    using enum LoadReport::Result;
    LoadReport report;
    std::error_code ec;
    auto withResult = [&report](LoadReport::Result r) {
        report.setResult(r);
        return report;
    };

    // Checking whether the save file exists.
    if (!std::filesystem::exists(savecsv, ec)) {
        if (ec) return withResult(F_FS_Exist);
        return withResult(F_NotFound);
    }

    // Opening the save file
    std::ifstream saveFile(savecsv);
    if (!saveFile.is_open()) return withResult(F_Open);
    else {
        auto fileSize = std::filesystem::file_size(savecsv, ec);
        if (ec) return withResult(F_FS_Size);
        if (fileSize == 0) {
            vault.clear();
            return withResult(S_EmptyFile);
        }
    }

    // Loading to temporary vault + error logging
    Vault tempVault;
    std::string line;
    while (fInput::getline(saveFile, line)) {
        if (!fInput::cleanString(line)) { report.incrementBadLine(); continue; }

        // List creation
        std::string::size_type commaPtr = line.find(',');
        std::string name = (commaPtr == std::string::npos) ? line : line.substr(0, commaPtr);
        if (!fInput::cleanString(name)) { report.incrementBadLine(); continue; }
        if (tempVault.hasList(name)) { report.incrementDuplicate(); continue; }
        std::unique_ptr<List> newList;
        try {
            newList = std::make_unique<List>();
        } catch (const std::bad_alloc&) {
            report.incrementBadAlloc(); continue;
        }
        List* targetList = newList.get();
        if (!tempVault.addList(name, newList)) { report.incrementBadAlloc(); continue; }
        if (commaPtr == std::string::npos) continue;

        // Loading the list nodes
        line.erase(0, commaPtr + 1);
        line += ',';
        auto isSuccessful = [](List::InsertResult r) { using enum List::InsertResult; return (r == S_End || r == S_Empty); };
        for (std::string::size_type valuePtr = 0; (commaPtr = line.find(',', valuePtr)) != std::string::npos; valuePtr = commaPtr + 1) {
            std::string token = line.substr(valuePtr, commaPtr - valuePtr);
            double value;
            if (!fInput::cleanString(token) || !fInput::isNumber(token, value)) {
                report.incrementBadLine();
                tempVault.deleteList(name);
                break;
            }
            if (!isSuccessful(targetList->insertNodeAfter(targetList->size(), value))) {
                report.incrementBadAlloc();
                tempVault.deleteList(name);
                break;
            }
        }
    }

    // Replacing the current Vault with the loaded Vault
    if (report.hasError()) {
        if (rejectPartial) return withResult(F_Partial);
        vault = std::move(tempVault);
        return withResult(S_Partial);
    }
    vault = std::move(tempVault);
    return withResult(S_Full);
}

const char* Persistence::saveFileName() noexcept {
    return savecsv;
}

std::optional<bool> Persistence::saveFileExists() noexcept {
    try {
        return std::filesystem::exists(savecsv);
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

Persistence::SaveResult Persistence::saveVault(const Vault& vault, bool rejectPartial) {
    using enum SaveResult;
    std::error_code ec;
    auto badSave = [&ec](SaveResult e) {
        std::filesystem::remove(savetmp, ec);
        return e;
    };

    std::ofstream tempFile(savetmp);
    if (!tempFile.is_open()) return badSave(F_Open);

    // Saving to temporary file
    bool saveError = false;
    tempFile << std::fixed << std::setprecision(std::numeric_limits<double>::max_digits10);
    vault.visitLists([&tempFile, &saveError](std::string_view name, const List* list) {
        tempFile << name;
        for (const auto& value : *list) tempFile << ',' << value;
        tempFile << std::endl;
        if (!tempFile) {
            saveError = true;
            return false;
        }
        return true;
    });

    tempFile.close();
    if (saveError && rejectPartial) return badSave(F_Write);
    if (!tempFile && !saveError) {
        if (rejectPartial) return badSave(F_Close);
        saveError = true;
    }

    // Replacing the current save file with the temporary file
    std::filesystem::rename(savetmp, savecsv, ec);
    if (ec) return badSave(F_Rename);
    return saveError ? S_Partial : S_Full;
}