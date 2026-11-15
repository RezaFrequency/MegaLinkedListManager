// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#include "../include/Application.hpp"

#include "../include/List.hpp"
#include "../include/Exception.hpp"
#include "../include/Vault.hpp"
#include "../include/Persistence.hpp"

#include <cstddef>
#include <exception>
#include <functional>
#include <memory>
#include <new>
#include <optional>
#include <string_view>
#include <utility>

namespace {
    // Converts a Persistence save result to an Application save result, preserving the abstraction boundary.
    Application::SaveResult toSaveResult(Persistence::SaveResult r) noexcept {
        using enum Persistence::SaveResult;
        switch (r) {
            case F_Open:    return Application::SaveResult::F_Open;
            case F_Write:   return Application::SaveResult::F_Write;
            case F_Close:   return Application::SaveResult::F_Close;
            case F_Rename:  return Application::SaveResult::F_Rename;
            case S_Partial: return Application::SaveResult::S_Partial;
            case S_Full:    return Application::SaveResult::S_Full;
            default:        return Application::SaveResult::Fail;
        }
    }

    // Converts the result of a Persistence load report to that of an Application load report, preserving the abstraction boundary.
    Application::LoadReport::Result toLoadResult(Persistence::LoadReport::Result r) noexcept {
        using enum Persistence::LoadReport::Result;
        switch (r) {
            case F_FS_Exist:  return Application::LoadReport::Result::F_FS_Exist;
            case F_FS_Size:   return Application::LoadReport::Result::F_FS_Size;
            case F_Open:      return Application::LoadReport::Result::F_Open;
            case F_Partial:   return Application::LoadReport::Result::F_Partial;
            case F_NotFound:  return Application::LoadReport::Result::F_NotFound;
            case S_EmptyFile: return Application::LoadReport::Result::S_EmptyFile;
            case S_Partial:   return Application::LoadReport::Result::S_Partial;
            case S_Full:      return Application::LoadReport::Result::S_Full;
            default:          return Application::LoadReport::Result::Fail;
        }
    }
}

Application::Application() : vault(std::make_unique<Vault>()) {}

Application& Application::getInstance() {
    static Application instance;
    return instance;
}

Application::~Application() = default;

std::pair<Application::CreateListResult, List*> Application::createList(std::string_view name) noexcept {
    using enum Application::CreateListResult;

    if (vault->hasList(name)) return {F_DuplicateName, nullptr};

    std::unique_ptr<List> newList;
    try {
        newList = std::make_unique<List>();
    } catch (const std::bad_alloc&) {
        return {F_BadAlloc, nullptr};
    }

    List* const returnList = newList.get();
    if (!vault->addList(name, newList)) return {F_AddList, nullptr};

    return {Success, returnList};
}

bool Application::renameList(std::string_view oldName, std::string_view newName) noexcept {
    return vault->renameList(oldName, newName);
}

void Application::deleteList(std::string_view name) noexcept {
    vault->deleteList(name);
}

bool Application::hasList(std::string_view name) const noexcept {
    return vault->hasList(name);
}

List* Application::getList(std::string_view name) const noexcept {
    return vault->getList(name);
}

bool Application::emptyVault() const noexcept {
    return vault->empty();
}

std::size_t Application::vaultSize() const noexcept {
    return vault->size();
}

void Application::clearLists() noexcept {
    vault->clear();
}

void Application::visitLists(const std::function<bool(std::string_view, const List*)>& visitor) const {
    vault->visitLists(visitor);
}

bool Application::loadSettings() {
    try {
        return Persistence::loadSettings(settings);
    } catch (const mllm_exception&) {
        throw;
    } catch (const std::exception&) {
        return false;
    }
}

bool Application::saveSettings() const noexcept {
    try {
        return Persistence::saveSettings(settings);
    } catch (const std::exception&) {
        return false;
    }
}

bool Application::changeSetting(unsigned int ordinal) noexcept {
    unsigned int i = 0;
    for (auto& [setting, value] : settings) {
        if (++i != ordinal) continue;
        value = 1 - value;
        if (saveSettings()) return true;
        value = 1 - value;
        return false;
    }
    return false;
}

std::optional<unsigned int> Application::getSetting(std::string_view name) const noexcept {
    for (const auto& [setting, value] : settings) if (setting == name) return value;
    return std::nullopt;
}

const char* Application::saveFileName() const noexcept {
    return Persistence::saveFileName();
}

std::optional<bool> Application::saveFileExists() const noexcept {
    return Persistence::saveFileExists();
}

Application::LoadReport Application::loadVault(bool ignorePartialPolicy) {
    auto partialLoad = getSetting("Partial Load");
    bool rejectPartial = (ignorePartialPolicy || !partialLoad || partialLoad == 0);
    try {
        auto r = Persistence::loadVault(*vault, rejectPartial);
        // Converting a Persistence load report to an Application load report, preserving the abstraction boundary.
        return LoadReport(
            r.badLineCount(), r.duplicateCount(), r.badAllocCount(),
            r.badLineOverflow(), r.duplicateOverflow(), r.badAllocOverflow(),
            toLoadResult(r.getResult())
        );
    } catch (const mllm_exception&) {
        throw;
    } catch (const std::exception&) {
        return LoadReport();
    }
}

Application::SaveResult Application::saveVault(bool ignorePartialPolicy) const noexcept {
    auto partialSave = getSetting("Partial Save");
    bool rejectPartial = (ignorePartialPolicy || !partialSave || partialSave == 0);
    try {
        return toSaveResult(Persistence::saveVault(*vault, rejectPartial));
    } catch (const std::exception&) {
        return SaveResult::Fail;
    }
}