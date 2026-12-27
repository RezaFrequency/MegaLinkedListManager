// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#include "../include/Operator.hpp"

#include "../include/Exception.hpp"
#include "../include/fInput.hpp"
#include "../include/List.hpp"
#include "../include/ValueFormat.hpp"
#include "../include/Application.hpp"

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <new>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

namespace {
    constexpr List::size_type largeInsertConfirmationThreshold = 22;

    // Deletes the maintained number of nodes inserted by a range operation on scope exit unless dismissed.
    class RangeRollback {

        List& list;
        List::size_type firstNode, insertedCount = 0;
        bool dismissed = false;

        public:

        RangeRollback(List& target, List::size_type first) noexcept : list(target), firstNode(first) {}
        ~RangeRollback() noexcept { if (!dismissed) list.deleteNodesAtLocation(firstNode, insertedCount); }
        RangeRollback(const RangeRollback&) = delete;
        RangeRollback& operator=(const RangeRollback&) = delete;

        void incrementInserted() noexcept { ++insertedCount; }
        void dismiss() noexcept { dismissed = true; }

    };

    // Deletes a list on scope exit unless dismissed.
    class ListRollback {

        Application& app;
        std::string_view name;
        bool dismissed = false;

        public:

        ListRollback(Application& application, std::string_view listName) noexcept : app(application), name(listName) {}
        ~ListRollback() noexcept { if (!dismissed) app.deleteList(name); }
        ListRollback(const ListRollback&) = delete;
        ListRollback& operator=(const ListRollback&) = delete;

        void dismiss() noexcept { dismissed = true; }

    };

    // Inserts 'insertCount' nodes after the given 1-based node index (0 for beginning or empty list), prompting for each value.
    // Returns success status.
    // Failure-atomic; rolls back inserted nodes on insertion failure or thrown exceptions.
    bool insertRangeInteractively(List& list, std::size_t locIndex, std::size_t insertCount) {
        if (locIndex > list.size() || insertCount == 0 || insertCount > list.maxSize() - list.size()) return false;

        RangeRollback rollbackGuard(list, locIndex + 1);
        auto isSuccessful = [](List::InsertResult r) noexcept {
            using enum List::InsertResult;
            switch (r) {
                case F_NonFinite:  /* Unreachable */
                case F_BadParam:   /* Unreachable */
                case F_Full:
                case F_BadAlloc:  return false;
                case S_Empty:
                case S_Beginning:
                case S_Position:
                case S_End:       return true;
            }
            return false;
        };

        // Nodes creation
        for (std::size_t i = 0; i < insertCount; ++i) {
            std::cout << "Enter value for node " << locIndex + i + 1;
            if (locIndex != 0) std::cout << " (new node " << i + 1 << " of " << insertCount << ')';
            std::cout << ":\n";

            if (!isSuccessful(list.insertNodeAfter(locIndex + i, fInput::getValue()))) return false;
            rollbackGuard.incrementInserted();
        }
        rollbackGuard.dismiss();

        return true;
    }

}

Operator::Operator() : app(Application::getInstance()) {
    std::cout << "\n\n"
        << "\t=== Mega Linked List Manager ===\n"
        << "\t  === By M. Reza Saberi J. ===\n\n"
        << "\t            Welcome\n";

    // Loading settings
    if (!app.loadSettings()) {
        std::cout << "\nLoading settings failed. Defaults will be used, and the vault starts empty.\n";
        return;
    }

    // Loading the vault when "Auto Load" is enabled.
    if (auto autoLoad = app.getSetting("Auto Load"); autoLoad) {
        if (*autoLoad == 0)
            std::cout << "\nAuto load is disabled";
        else {
            using enum Application::LoadReport::Result;
            switch (app.loadVault(true).getResult()) {
                case Fail:        std::cout << "\nAuto load failed"; break;
                case F_FS_Exist:  std::cout << "\nUnable to check save file \"" << app.saveFileName() << "\" existence"; break;
                case F_FS_Size:   std::cout << "\nUnable to check save file \"" << app.saveFileName() << "\" size"; break;
                case F_Open:      std::cout << "\nUnable to open save file \"" << app.saveFileName() << '\"'; break;
                case F_Partial:   std::cout << "\nEncountered issues during auto load. Attempt load to inspect the issues"; break;
                case F_NotFound:  std::cout << "\nSave file \"" << app.saveFileName() << "\" not found"; break;
                case S_EmptyFile: std::cout << "\nSave file \"" << app.saveFileName() << "\" is empty"; break;
                case S_Partial:   /* Unreachable */
                case S_Full: {
                    const std::size_t count = app.vaultSize();
                    std::cout << "\nAuto load complete. " << count << " list" << (count == 1 ? "" : "s") << " loaded.\n";
                    return;
                }
            }
        }
        std::cout << ". The vault starts empty.\n";
    }
}

bool Operator::isEmpty(NamedListView nl) const {
    const auto& [name, list] = nl;
    if (list->empty()) {
        std::cout << "List \"" << name << "\" is empty.\n";
        return true;
    }
    return false;
}

void Operator::printList(NamedListView nl) const {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    auto it = list->cbegin();
    std::string buffer;
    std::cout << "\nVisualization of list \"" << name << "\":\n\n" << "[Node 1]: " << ValueFormat::shortestRoundTrip(*it, buffer) << " --> ";
    ++it;
    List::size_type node = 2;
    constexpr unsigned int nodesPerLine = 6;
    for (; it != list->cend(); ++it, ++node)
        std::cout << '[' << node << "]: " << ValueFormat::shortestRoundTrip(*it, buffer) << " -->" << ((node % nodesPerLine != 0) ? ' ' : '\n');
    std::cout << "Null\n" << std::endl;
}

void Operator::printNodes(NamedListView nl) const {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    unsigned int ordinalWidth = 1;
    for (auto remaining = list->size(); remaining >= 10; remaining /= 10) ++ordinalWidth;

    std::cout << "\nNodes' details of list \"" << name << "\":\n\n";
    List::size_type node = 1;
    std::string buffer;
    for (auto it = list->cbegin(); it != list->cend(); ++it, ++node)
        std::cout << "Node " << std::right << std::setw(static_cast<int>(ordinalWidth)) << node
            << " --> Address: " << it.address() << " --> Value: " << ValueFormat::shortestRoundTrip(*it, buffer) << '\n'; /* Show address to demonstrate DS */
    std::cout << std::endl;
}

void Operator::printNodeCount(NamedListView nl) const {
    const auto& [name, list] = nl;
    switch (const List::size_type nodeCount = list->size()) {
        case 0: std::cout << "List \"" << name << "\" is empty.\n"; break;
        case 1: std::cout << "List \"" << name << "\" has 1 node.\n"; break;
        default:std::cout << "List \"" << name << "\" has " << nodeCount << " nodes.\n";
    }
}

void Operator::printSumOrAverage(NamedListView nl, Stat which) const {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    bool printSum = (which == Stat::Sum);

    const std::optional<double> statValue = printSum ? list->getSum() : list->getAverage();
    if (!statValue) {
        std::cout << "Couldn't calculate nodes " << (printSum ? "sum" : "average") << ".\n";
        return;
    }

    std::string buffer;
    std::cout << ((list->size() == 1) ? "The sole node's value" : (printSum ? "Sum of nodes' values" : "Average of nodes' values"))
        << " of list \"" << name << "\" is " << ValueFormat::shortestRoundTrip(*statValue, buffer) << ".\n";
}

void Operator::printExtremeValue(NamedListView nl, Extreme which) const {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    List::Extreme listExtreme = (which == Extreme::Lowest) ? List::Extreme::Lowest : List::Extreme::Highest;
    const auto [extreme, occurrenceCount] = *list->getExtremeValue(listExtreme); /* getExtremeValue() always returns a value for a non-empty list */

    std::string buffer;
    std::cout << ((which == Extreme::Lowest) ? "Low" : "High") << "est value is " << ValueFormat::shortestRoundTrip(extreme, buffer) << ". Number";
    if (occurrenceCount == 1)
        std::cout << " of the sole node containing this value: ";
    else
        std::cout << "s of the " << occurrenceCount << " nodes containing this value: ";

    List::size_type seen = 0, node = 1;

    for (const auto& value : *list) {
        if (value == extreme) {
            std::cout << ((seen == 0) ? "" : ", ") << node;
            if (++seen == occurrenceCount) break;
        }
        ++node;
    }
    std::cout << ".\n";
}

void Operator::printSortedStatus(NamedListView nl) const {
    const auto& [name, list] = nl;
    std::cout << "List \"" << name << "\" is " << (list->isSorted() ? "" : "not ") << "sorted.\n";
}

void Operator::searchListPerformer(NamedListView nl) const {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    const double value = fInput::getValue("Enter the value you're searching for:\n");
    auto it = list->cbegin();
    List::size_type ordinal = 1;
    bool found = false;

    for (; ; ++it, ++ordinal) {
        const auto result = list->searchList(it, value);
        if (!result) break;
        it = result->first;
        ordinal += result->second;
        std::cout << "Value found at address " << it.address() << " as node " << ordinal << ".\n";
        found = true;
    }
    if (!found) std::cout << "Value not found.\n";
}

void Operator::sortListPerformer(const NamedList& nl) {
    auto& [name, list] = nl;
    if (list->isSorted()) {
        std::cout << "List \"" << name << "\" is " << (list->empty() ? "empty.\n" : "already sorted.\n");
        return;
    }

    std::cout << "Are you sure you want to sort list \"" << name << "\"?: (y/n)\n";
    if (fInput::getYesNo() == 'n') {
        std::cout << "Sorting canceled.\n";
        return;
    }

    std::cout << "Starting sort..." << std::endl;

    list->sortList();

    std::cout << "List \"" << name << "\" got sorted.\n";
}

void Operator::reverseListPerformer(const NamedList& nl) {
    if (isEmpty(nl)) return;
    auto& [name, list] = nl;

    list->reverseList();

    std::cout << "List \"" << name << "\" got reversed.\n";
}

void Operator::insertNodeAfterPerformer(const NamedList& nl, InsertAt which) {
    auto& [name, list] = nl;

    const List::size_type locIndex = [this, &which, &list, &nl]() {
        switch (which) {
            case InsertAt::Beginning: return List::size_type{0};
            case InsertAt::End:       return list->size();
            case InsertAt::Location:  printList(nl);
                return fInput::getUnsigned(List::size_type{0}, "Enter the node number, after which you wish to insert new node (0 for beginning or empty list):\n", list->size());
        }
    }();
    const double newValue = fInput::getValue("Enter value for new node:\n");

    std::string buffer;
    using enum List::InsertResult;
    switch (list->insertNodeAfter(locIndex, newValue)) {
        case F_NonFinite:         /* Unreachable */
        case F_BadParam:  break;  /* Unreachable */
        case F_Full:      std::cout << "List can't have more nodes.\n"; break;
        case F_BadAlloc:  std::cout << "Memory allocation failed. Can't create node.\n"; break;
        case S_Empty:     std::cout << "Node with value " << ValueFormat::shortestRoundTrip(newValue, buffer) << " inserted at empty list.\n"; break;
        case S_Beginning: std::cout << "Node with value " << ValueFormat::shortestRoundTrip(newValue, buffer) << " inserted at beginning.\n"; break;
        case S_Position:  std::cout << "Node with value " << ValueFormat::shortestRoundTrip(newValue, buffer) << " inserted after node " << locIndex << ".\n"; break;
        case S_End:       std::cout << "Node with value " << ValueFormat::shortestRoundTrip(newValue, buffer) << " inserted at end.\n";
    }
}

void Operator::insertNodeAtSortedListPerformer(const NamedList& nl) {
    auto& [name, list] = nl;
    if (!list->isSorted()) {
        std::cout << "List is not sorted. Sort the list first.\n";
        return;
    }

    const double newValue = fInput::getValue("Enter value for new node:\n");

    std::string buffer;
    using enum List::SortedInsertResult;
    switch (list->insertNodeAtSortedList(newValue)) {
        case F_NonFinite:         /* Unreachable */
        case F_NotSorted: break;  /* Unreachable */
        case F_Full:      std::cout << "List can't have more nodes.\n"; break;
        case F_BadAlloc:  std::cout << "Memory allocation failed. Can't create node.\n"; break;
        case Success:     std::cout << "Node with value " << ValueFormat::shortestRoundTrip(newValue, buffer) << " inserted at sorted list.\n";
    }
}

void Operator::insertNodeRangePerformer(const NamedList& nl) {
    auto& [name, list] = nl;

    printList(nl);
    const List::size_type locIndex = fInput::getUnsigned(List::size_type{0}, "Enter the node number, after which you wish to insert new nodes (0 for beginning or empty list):\n", list->size());
    List::size_type targetCount;
    while (true) {
        targetCount = fInput::getUnsigned(List::size_type{0}, "Enter how many nodes you want to insert, or 0 to cancel insertion:\n");
        if (targetCount == 0) {
            std::cout << "Insertion canceled.\n";
            return;
        }
        if (targetCount <= largeInsertConfirmationThreshold) break;
        std::cout << "Are you sure you want to insert " << targetCount << " nodes?: (y/n)\n";
        if (fInput::getYesNo() == 'y') break;
    }

    try {
        if (!insertRangeInteractively(*list, locIndex, targetCount))
            std::cout << "Insertion failed. No nodes were inserted.\n";
        else {
            std::cout << "Inserted " << targetCount << " node" << ((targetCount == 1) ? "" : "s");
            if (locIndex == 0)
                std::cout << " at the beginning";
            else
                std::cout << " after node " << locIndex;
            std::cout << " with values: ";
            std::string buffer;
            auto it = list->cbegin();
            for (List::size_type i = 0; i < locIndex; ++i, ++it);
            for (List::size_type i = 0; i < targetCount; ++i, ++it) std::cout << (i == 0 ? "" : ", ") << ValueFormat::shortestRoundTrip(*it, buffer);
            std::cout << ".\n";
        }
    } catch (const mllm_exception&) {
        std::cout << "Insertion failed. No nodes were inserted.\n";
        throw;
    }
}

void Operator::updateNodePerformer(const NamedList& nl) {
    if (isEmpty(nl)) return;
    auto& [name, list] = nl;

    printList(nl);
    const List::size_type locIndex = fInput::getUnsigned(List::size_type{0}, "Enter the node number to change its value, or 0 to cancel updating:\n", list->size());
    if (locIndex == 0) {
        std::cout << "Updating canceled.\n";
        return;
    }
    const double newValue = fInput::getValue("Enter new value:\n");

    list->updateNode(locIndex, newValue);

    std::string buffer;
    std::cout << "Value of node " << locIndex << " changed to " << ValueFormat::shortestRoundTrip(newValue, buffer) << ".\n";
}

void Operator::deleteNodeAtLocationPerformer(const NamedList& nl) {
    if (isEmpty(nl)) return;
    auto& [name, list] = nl;

    printList(nl);
    const List::size_type locIndex = fInput::getUnsigned(List::size_type{0}, "Enter node number to delete, or 0 to cancel deletion:\n", list->size());
    if (locIndex == 0) {
        std::cout << "Deletion canceled.\n";
        return;
    }

    list->deleteNodesAtLocation(locIndex, 1);

    std::cout << "Node deleted.\n";
}

void Operator::deleteNodesWithValuePerformer(const NamedList& nl) {
    if (isEmpty(nl)) return;
    auto& [name, list] = nl;

    const double deleteValue = fInput::getValue("Enter value to delete (all nodes with this value will be deleted):\n");
    std::string buffer;
    std::cout << "Are you sure you want to delete all nodes with value " << ValueFormat::shortestRoundTrip(deleteValue, buffer) << "?: (y/n)\n";
    if (fInput::getYesNo() == 'n') {
        std::cout << "Deletion canceled.\n";
        return;
    }

    const List::size_type deleteCount = list->deleteNodesWithValue(deleteValue);

    std::cout << deleteCount << " node" << ((deleteCount == 1) ? "" : "s") << " with value " << ValueFormat::shortestRoundTrip(deleteValue, buffer) << " found and deleted.\n";
}

void Operator::deleteNodeRangePerformer(const NamedList& nl) {
    if (isEmpty(nl)) return;
    auto& [name, list] = nl;

    printList(nl);
    const List::size_type firstNode = fInput::getUnsigned(List::size_type{0}, "Enter the number of the first node to delete, or 0 to cancel deletion:\n", list->size());
    if (firstNode == 0) {
        std::cout << "Deletion canceled.\n";
        return;
    }
    const List::size_type lastNode = fInput::getUnsigned(firstNode, "Enter the number of the last node to delete, or 0 to cancel deletion:\n", list->size(), true);
    if (lastNode == 0) {
        std::cout << "Deletion canceled.\n";
        return;
    }

    const std::size_t deleteCount = lastNode - firstNode + 1;
    list->deleteNodesAtLocation(firstNode, deleteCount);

    std::cout << deleteCount << " node" << ((deleteCount == 1) ? "" : "s") << " deleted.\n";
}

void Operator::clearListPerformer(const NamedList& nl) {
    auto& [name, list] = nl;

    std::cout << "Are you sure you want to reset list \"" << name << "\"?: (y/n)\n";
    if (fInput::getYesNo() == 'n') {
        std::cout << "Resetting canceled.\n";
        return;
    }

    list->clearList();

    std::cout << "List \"" << name << "\" got reset.\n";
}

void Operator::about() const {
    std::cout << "\n"
        << "\t========================================================\n"
        << "\t            Mega Linked List Manager v2.2.0\n"
        << "\t          Copyright (C) 2026 M. Reza Saberi J.\n"
        << "\tThis application is free software, licensed under GPLv3.\n"
        << "\t       GitLab, Codeberg and GitHub: RezaFrequency\n"
        << "\t            Email: m.reza.saberi.j@gmail.com\n"
        << "\t========================================================\n";
}

void Operator::printLists() const {
    if (app.emptyVault()) {
        std::cout << "No lists available.\n";
        return;
    }

    constexpr std::string_view nameHeading = "Name";
    constexpr std::string_view nodeCountHeading = "Nodes";
    constexpr std::string_view sortedHeading = "Sorted";
    constexpr std::string_view sortedYes = "Yes";
    constexpr std::string_view sortedNo = "No";

    const auto originalFlags = std::cout.flags();

    // Determining column widths to keep the overview aligned
    std::size_t nameWidth = nameHeading.size(), nodeCountWidth = nodeCountHeading.size();
    const std::size_t sortedWidth = std::max({sortedHeading.size(), sortedYes.size(), sortedNo.size()});
    app.visitLists([&](std::string_view name, const List* list) {
        if (name.size() > nameWidth) nameWidth = name.size();
        std::size_t digits = 1;
        for (List::size_type remaining = list->size(); remaining >= 10; remaining /= 10) ++digits;
        if (digits > nodeCountWidth) nodeCountWidth = digits;
        return true;
    });

    // Printing the column headings
    std::cout << "\nAvailable Lists:\n\n\t"
        << std::left  << std::setw(static_cast<int>(nameWidth)) << nameHeading << " | " 
        << std::right << std::setw(static_cast<int>(nodeCountWidth)) << nodeCountHeading << " | " 
        << std::left  << std::setw(static_cast<int>(sortedWidth)) << sortedHeading << '\n';

    // Drawing the separator
    std::cout << '\t';
    for (std::size_t i = 0; i < nameWidth; ++i) std::cout << '-';
    std::cout << "-|-";
    for (std::size_t i = 0; i < nodeCountWidth; ++i) std::cout << '-';
    std::cout << "-|-";
    for (std::size_t i = 0; i < sortedWidth; ++i) std::cout << '-';
    std::cout << '\n';

    // Printing each list's name and metadata
    app.visitLists([&](std::string_view name, const List* list) {
        std::cout << '\t'
            << std::left  << std::setw(static_cast<int>(nameWidth)) << name << " | " 
            << std::right << std::setw(static_cast<int>(nodeCountWidth)) << list->size() << " | " 
            << std::left  << std::setw(static_cast<int>(sortedWidth)) << (list->isSorted() ? sortedYes : sortedNo) << '\n';
        return true;
    });
    std::cout << '\n';
    std::cout.flags(originalFlags);
}

unsigned int Operator::printSettings() const {
    unsigned int setting = 0;
    app.visitSettings([&setting](std::string_view name, unsigned int value) {
        std::cout << '\t' << ++setting << ". " << name << ": " << ((value == 1) ? "On" : "Off") << '\n';
    });
    return setting;
}

std::optional<Operator::NamedList> Operator::selectList(bool selectTwoLists, const List* firstList, std::string_view prompt) const {
    if (!selectTwoLists && firstList) return std::nullopt;
    if (app.vaultSize() < (selectTwoLists ? 2 : 1)) {
        std::cout << (selectTwoLists ? "Less than 2 lists available. Create at least 2 lists" : "No lists available. Create a list") << " first.\n";
        return std::nullopt;
    }

    if (!firstList) printLists();
    std::string name;
    std::cout << prompt;
    while (true) {
        name = fInput::getCleanName();
        List* const list = app.getList(name);
        if (!list) {
            std::cout << "Invalid input. Enter an existing list name:\n";
            continue;
        }
        if (list == firstList) {
            std::cout << "This list is already selected. Enter another list name:\n";
            continue;
        }
        std::cout << "List \"" << name << "\" selected.\n";
        return std::pair{std::move(name), list};
    }
}

std::string Operator::getNewListName() const {
    std::cout << "Enter name of the new list:\n";
    std::string name;
    while (true) {
        name = fInput::getCleanName();
        if (!app.hasList(name)) return name;
        std::cout << "A list with this name already exists. Enter another name:\n";
    }
}

void Operator::createListPerformer() {
    const std::string name = getNewListName();
    const auto [result, list] = app.createList(name);

    using enum Application::CreateListResult;
    switch (result) {
        case F_DuplicateName: break; /* Unreachable */
        case F_BadAlloc:      std::cout << "Memory allocation failed. Can't create list.\n"; break;
        case F_AddList:       std::cout << "Failed to save the new list. Can't create list.\n"; break;
        case Success:
            if (fInput::getYesNo("Do you want to initialize the list?: (y/n)\n") == 'n')
                std::cout << "Empty list \"" << name << "\" created.\n";
            else initializeList(name, *list);
    }
}

void Operator::initializeList(std::string_view name, List& list) {
    if (!list.empty()) return;
    // Getting initial nodes count
    List::size_type targetCount;
    while (true) {
        targetCount = fInput::getUnsigned(List::size_type{0}, "Enter how many nodes you want this list to have, or 0 to cancel initialization:\n");
        if (targetCount == 0) {
            std::cout << "Initialization canceled. Empty list \"" << name << "\" created.\n";
            return;
        }
        if (targetCount <= largeInsertConfirmationThreshold) break;
        std::cout << "Are you sure you want to initialize " << targetCount << " nodes?: (y/n)\n";
        if (fInput::getYesNo() == 'y') break;
    }

    try {
        if (!insertRangeInteractively(list, 0, targetCount))
            std::cout << "Initialization failed. Empty list \"" << name << "\" created.\n";
        else {
            std::cout << "List \"" << name << "\" created with " << targetCount << " initial node" << ((targetCount == 1) ? "" : "s") << " with value" << ((targetCount == 1) ? "" : "s") << ": ";
            bool firstNode = true;
            std::string buffer;
            for (const auto& value : list) {
                std::cout << (firstNode ? "" : ", ") << ValueFormat::shortestRoundTrip(value, buffer);
                firstNode = false;
            }
            std::cout << ".\n";
        }
    } catch (const mllm_exception&) {
        std::cout << "Initialization failed. Empty list \"" << name << "\" created.\n";
        throw;
    }
}

void Operator::renameListPerformer(NamedList& nl) {
    const std::string_view oldName = nl.first;

    // Getting new name
    std::cout << "What name do you want to rename the current list \"" << oldName << "\" to?:\n";
    std::string newName;
    while (true) {
        newName = fInput::getCleanName();
        if (!app.hasList(newName)) break;
        std::cout << ((newName == oldName) ? "This is the current name" : "A list with this name already exists") << ". Enter another name:\n";
    }

    // Renaming
    if (!app.renameList(oldName, newName)) {
        std::cout << "Failed to rename list.\n";
        return;
    }
    std::cout << "List renamed to \"" << newName << "\".\n";

    nl.first = std::move(newName);
}

void Operator::deleteListPerformer() {
    if (app.emptyVault()) {
        std::cout << "No lists to delete.\n";
        return;
    }

    printLists();
    const std::string toDelete = fInput::getCleanName("Enter list name to delete:\n");
    if (!app.hasList(toDelete)) {
        std::cout << "List \"" << toDelete << "\" not found.\n";
        return;
    }

    std::cout << "Are you sure you want to delete list \"" << toDelete << "\"?: (y/n)\n";
    if (fInput::getYesNo() == 'n') {
        std::cout << "List \"" << toDelete << "\" deletion canceled.\n";
        return;
    }

    app.deleteList(toDelete);

    std::cout << "List \"" << toDelete << "\" deleted.\n";
}

void Operator::clearListsPerformer() {
    if (app.emptyVault()) {
        std::cout << "No lists to delete.\n";
        return;
    }

    if (fInput::getYesNo("Are you sure you want to delete all lists?: (y/n)\n") == 'n') {
        std::cout << "All lists deletion canceled.\n";
        return;
    }

    app.clearLists();

    std::cout << "All lists deleted.\n";
}

void Operator::loadVaultPerformer() {
    // Current lists protection
    if (!app.emptyVault() && fInput::getYesNo("Loading will overwrite current lists. Do you want to continue?: (y/n)\n") == 'n') {
        std::cout << "Load canceled.\n";
        return;
    }

    const auto report = app.loadVault(false);

    auto printLog = [&report](bool success) {
        const std::size_t BL = report.badLineCount(), DU = report.duplicateCount(), BA = report.badAllocCount();
        std::cout << "\nLoad " << (success ? "complete" : "failed") << ". Encountered issues during load:\n";
        if (BL != 0) std::cout << "\t" << (report.badLineOverflow() ? "Over " : "") << BL << " line" << ((BL != 1) ? "s" : "") << " in save file with invalid format (line" << ((BL != 1) ? "s" : "") << " skipped)\n";
        if (DU != 0) std::cout << "\t" << (report.duplicateOverflow() ? "Over " : "") << DU << " duplicate list name" << ((DU != 1) ? "s" : "") << " (first occurrence kept, later duplicates skipped)\n";
        if (BA != 0) std::cout << "\t" << (report.badAllocOverflow() ? "Over " : "") << BA << " list/node memory allocation error" << ((BA != 1) ? "s (lists" : " (list") << " skipped)\n";
    };

    using enum Application::LoadReport::Result;
    switch (report.getResult()) {
        case Fail:        std::cout << "Load failed.\n"; break;
        case F_FS_Exist:  std::cout << "Unable to check save file \"" << app.saveFileName() << "\" existence. Load failed.\n"; break;
        case F_FS_Size:   std::cout << "Unable to check save file \"" << app.saveFileName() << "\" size. Load failed.\n"; break;
        case F_Open:      std::cout << "Unable to open save file \"" << app.saveFileName() << "\". Load failed.\n"; break;
        case F_Partial:   printLog(false); std::cout << "To ignore encountered issues and load anyway, enable \"Partial Load\" in Settings.\n"; break;
        case F_NotFound:  std::cout << "Save file \"" << app.saveFileName() << "\" not found.\n"; break;
        case S_EmptyFile: std::cout << "Save file \"" << app.saveFileName() << "\" is empty. Load complete.\n"; break;
        case S_Partial:   printLog(true); break;
        case S_Full:      std::cout << "Load complete.\n";
    }
}

void Operator::saveVaultPerformer() {
    // Existing save file protection
    if (auto saveExists = app.saveFileExists(); saveExists) {
        if (*saveExists && fInput::getYesNo("Do you want to overwrite existing save file?: (y/n)\n") == 'n') {
            std::cout << "Save canceled.\n";
            return;
        }
    } else if (fInput::getYesNo("Failed to check save file existence. Continue anyway?: (y/n)\n") == 'n') {
        std::cout << "Save canceled.\n";
        return;
    }

    using enum Application::SaveResult;
    switch (app.saveVault(false)) {
        case Fail:      std::cout << "Save failed.\n"; break;
        case F_Open:    std::cout << "Unable to open save file. Save failed.\n"; break;
        case F_Write:   std::cout << "Unable to write to save file. Save failed. To ignore this error and save anyway, enable \"Partial Save\" in Settings.\n"; break;
        case F_Close:   std::cout << "Unable to close save file. Save failed. To ignore this error and save anyway, enable \"Partial Save\" in Settings.\n"; break;
        case F_Rename:  std::cout << "Unable to rename save file. Save failed.\n"; break;
        case S_Partial: std::cout << "Save to file \"" << app.saveFileName() << "\" with partial data complete. Save file may be incomplete or corrupt.\n"; break;
        case S_Full:    std::cout << "Save to file \"" << app.saveFileName() << "\" complete.\n";
    }
}

void Operator::nodeCopier() {
    // Getting lists
    const auto source = selectList(true, nullptr, "Enter source list name to select:\n");
    if (!source) return;
    auto& [sourceName, sourceList] = *source;
    const auto [destinationName, destinationList] = *selectList(true, sourceList, "Enter destination list name to select:\n");

    // Selecting nodes to copy and whether to delete them from the source list
    std::cout << "\nHow do you want to copy nodes?\n\n"
        << "\t1. Copy all nodes\n"
        << "\t2. Copy nodes with a specific value\n"
        << "\t3. Copy a range of nodes\n\n";
    const unsigned int menuNumber = fInput::getUnsigned(0u, "Enter corresponding number, or 0 to cancel:\n", 3u);
    if (menuNumber == 0) {
        std::cout << "Copy canceled.\n";
        return;
    }
    double copyValue;
    List::size_type firstNode, lastNode;
    switch (menuNumber) {
        case 2: copyValue = fInput::getValue("Enter the value to copy:\n"); break;
        case 3: printList(*source);
            firstNode = fInput::getUnsigned(List::size_type{0}, "Enter the number of the first node to copy, or 0 to cancel:\n", sourceList->size());
            if (firstNode == 0) {
                std::cout << "Copy canceled.\n";
                return;
            }
            lastNode = fInput::getUnsigned(firstNode, "Enter the number of the last node to copy, or 0 to cancel:\n", sourceList->size(), true);
            if (lastNode == 0) {
                std::cout << "Copy canceled.\n";
                return;
            }
    }
    const bool deleteCopied = fInput::getYesNo("Do you want to delete the copied nodes from the source list?: (y/n)\n") == 'y';

    // Copying nodes
    std::optional<List::size_type> result;
    switch (menuNumber) {
        case 1: result = sourceList->copyNodesTo(*destinationList); break;
        case 2: result = sourceList->copyNodesTo(*destinationList, copyValue); break;
        case 3: result = sourceList->copyRangeTo(*destinationList, firstNode, lastNode);
    }
    if (!result) {
        std::cout << "Copy failed.\n";
        return;
    }

    // Copied nodes deletion
    if (deleteCopied) {
        switch (menuNumber) {
            case 1: sourceList->clearList(); break;
            case 2: sourceList->deleteNodesWithValue(copyValue); break;
            case 3: sourceList->deleteNodesAtLocation(firstNode, lastNode - firstNode + 1);
        }
    }

    std::cout << *result << " requested node" << ((*result == 1) ? "" : "s") << " copied to \"" << destinationName;
    if (deleteCopied) std::cout << "\", and deleted from \"" << sourceName;
    std::cout << "\".\n";
}

void Operator::listMerger() {
    // Getting lists
    auto first = selectList(true);
    if (!first) return;
    auto& [firstName, firstList] = *first;
    auto [secondName, secondList] = *selectList(true, firstList, "Enter another list name to select:\n");

    std::cout << "\nHow do you want to merge?\n\n"
        << "\t1. Merge into a new list (\"" << firstName << "\" nodes first)\n"
        << "\t2. Merge into a new list (\"" << secondName << "\" nodes first)\n"
        << "\t3. Merge into a new list and sort\n"
        << "\t4. Merge into \"" << firstName << "\" and delete \"" << secondName << "\"\n"
        << "\t5. Merge into \"" << secondName << "\" and delete \"" << firstName << "\"\n\n";
    const unsigned int menuNumber = fInput::getUnsigned(0u, "Enter corresponding number, or 0 to cancel:\n", 5u);

    switch (menuNumber) {
        case 0: std::cout << "Merge canceled.\n"; return;
        case 2:
        case 5:
            std::swap(firstList, secondList);
            std::swap(firstName, secondName);
    }

    // Merging into a new list
    if (menuNumber <= 3) {
        // New list creation
        const std::string mergedName = getNewListName();
        List* const mergedList = app.createList(mergedName).second;
        if (!mergedList) {
            std::cout << "Merge failed.\n";
            return;
        }
        ListRollback rollbackGuard(app, mergedName);

        const bool deleteOriginals = (fInput::getYesNo("Do you want to delete the original lists?: (y/n)\n") == 'y');

        std::cout << "Starting merge..." << std::endl;
        try {
            if (deleteOriginals)
                *mergedList = std::move(*firstList) + std::move(*secondList);
            else
                *mergedList = *firstList + *secondList;
        } catch (const std::bad_alloc&) {
            std::cout << "Merge failed.\n";
            return;
        }
        if (menuNumber == 3) mergedList->sortList();
        rollbackGuard.dismiss();

        // Original lists deletion
        if (deleteOriginals) {
            app.deleteList(firstName);
            app.deleteList(secondName);
        }

        std::cout << "Created merged list \"" << mergedName << "\" from lists \"" << firstName << "\" and \"" << secondName
            << (deleteOriginals ? "\", and deleted original lists.\n" : "\".\n");
    // Merging into an existing list
    } else {
        std::cout << "Are you sure you want to merge into \"" << firstName << "\" and delete \"" << secondName << "\"?: (y/n)\n";
        if (fInput::getYesNo() == 'n') {
            std::cout << "Merge canceled.\n";
            return;
        }
        std::cout << "Starting merge..." << std::endl;
        try {
            *firstList += std::move(*secondList);
        } catch (const std::bad_alloc&) {
            std::cout << "Merge failed.\n";
            return;
        }
        app.deleteList(secondName);
        std::cout << "Merged both lists into \"" << firstName << "\".\n";
    }
}

void Operator::listDuplicator() {
    // Getting source list
    const auto source = selectList();
    if (!source) return;
    auto& [sourceName, sourceList] = *source;

    // Duplicate list creation
    const std::string duplicateName = getNewListName();
    List* const duplicateList = app.createList(duplicateName).second;
    if (!duplicateList) {
        std::cout << "Duplication failed.\n";
        return;
    }
    ListRollback rollbackGuard(app, duplicateName);

    // Copying nodes
    try {
        *duplicateList = *sourceList;
    } catch (const std::bad_alloc&) {
        std::cout << "Duplication failed.\n";
        return;
    }
    rollbackGuard.dismiss();

    std::cout << "List \"" << duplicateName << "\" created as duplicate of \"" << sourceName << "\".\n";
}

void Operator::listMenu(NamedList& list) {
    while (true) {
        std::cout
            << "\n\t\t== List \"" << list.first << "\" Menu ==\n\n"
            << "What do you wish to do?\n\n"
            << "\t 1. View list name\n"
            << "\t 2. View list type\n"
            << "\t 3. View list\n"
            << "\t 4. View nodes\n"
            << "\t 5. View nodes count\n"
            << "\t 6. View nodes sum\n"
            << "\t 7. View nodes average\n"
            << "\t 8. View nodes with highest value\n"
            << "\t 9. View nodes with lowest value\n"
            << "\t10. View sorted status\n"
            << "\t11. Rename list\n"
            << "\t12. Search list\n"
            << "\t13. Sort list\n"
            << "\t14. Reverse list\n"
            << "\t15. Insert node at location\n"
            << "\t16. Insert node at beginning\n"
            << "\t17. Insert node at end\n"
            << "\t18. Insert node at sorted list\n"
            << "\t19. Insert a range of nodes\n"
            << "\t20. Update node value\n"
            << "\t21. Delete node at location\n"
            << "\t22. Delete nodes with value\n"
            << "\t23. Delete a range of nodes\n"
            << "\t24. Reset list\n"
            << "\t 0. Go back\n\n";
        const unsigned int menuNumber = fInput::getUnsigned(0u, "Enter corresponding number:\n", 24u);

        switch (menuNumber) {
            case 1: std::cout << "This list's name is \"" << list.first << "\".\n"; break;
            case 2: std::cout << "This is a one-way (singly) linked list.\n"; break;
            case 3: printList(list); break;
            case 4: printNodes(list); break;
            case 5: printNodeCount(list); break;
            case 6: printSumOrAverage(list, Stat::Sum); break;
            case 7: printSumOrAverage(list, Stat::Average); break;
            case 8: printExtremeValue(list, Extreme::Highest); break;
            case 9: printExtremeValue(list, Extreme::Lowest); break;
            case 10: printSortedStatus(list); break;
            case 11: renameListPerformer(list); break;
            case 12: searchListPerformer(list); break;
            case 13: sortListPerformer(list); break;
            case 14: reverseListPerformer(list); break;
            case 15: insertNodeAfterPerformer(list); break;
            case 16: insertNodeAfterPerformer(list, InsertAt::Beginning); break;
            case 17: insertNodeAfterPerformer(list, InsertAt::End); break;
            case 18: insertNodeAtSortedListPerformer(list); break;
            case 19: insertNodeRangePerformer(list); break;
            case 20: updateNodePerformer(list); break;
            case 21: deleteNodeAtLocationPerformer(list); break;
            case 22: deleteNodesWithValuePerformer(list); break;
            case 23: deleteNodeRangePerformer(list); break;
            case 24: clearListPerformer(list); break;
            case 0: default: return;
        }
    }
}

void Operator::multiListOperationsMenu() {
    while (true) {
        std::cout
            << "\n\t\t== Multi-list Operations Menu ==\n\n"
            << "What do you wish to do?\n\n"
            << "\t 1. Merge 2 lists\n"
            << "\t 2. Duplicate a list\n"
            << "\t 3. Copy nodes from a list to another\n"
            << "\t 4. Delete all lists\n"
            << "\t 0. Go back\n\n";
        const unsigned int menuNumber = fInput::getUnsigned(0u, "Enter corresponding number:\n", 4u);

        switch (menuNumber) {
            case 1: listMerger(); break;
            case 2: listDuplicator(); break;
            case 3: nodeCopier(); break;
            case 4: clearListsPerformer(); break;
            case 0: default: return;
        }
    }
}

void Operator::settingsMenu() {
    while (true) {
        std::cout
            << "\n\t\t== System Settings ==\n\n"
            << "Which setting do you wish to change?\n\n";
        const unsigned int menuNumber = fInput::getUnsigned(0u, "\t0. Go back\n\nEnter corresponding number:\n", printSettings());
        if (menuNumber == 0) break;

        if (app.changeSetting(menuNumber))
            std::cout << "Setting changed.\n";
        else
            std::cout << "Setting change failed.\n";
    }
}

Operator& Operator::getInstance() {
    static Operator instance;
    return instance;
}

Operator::~Operator() {
    std::cout
        << "\n\tSystem shutdown initiated."
        << "\n\t==========================\n";

    // Saving settings
    if (!app.saveSettings()) std::cout << "\tSaving settings failed.\n"; /* Overwrites settings file to repair tampering or corruption */

    // Saving the vault when "Auto Save" is enabled
    if (auto autoSave = app.getSetting("Auto Save"); autoSave && *autoSave != 0)
        std::cout << "\tAuto save " << ((app.saveVault(true) == Application::SaveResult::S_Full) ? "complete" : "failed") << ".\n\n";
    else
        std::cout << '\n';
}

void Operator::mainMenu() {
    while (true) {
        std::cout
            << "\n\t\t== Main Menu ==\n\n"
            << "What do you wish to do?\n\n"
            << "\t 1. Create a list\n"
            << "\t 2. View current lists\n"
            << "\t 3. View and modify a list\n"
            << "\t 4. Delete a list\n"
            << "\t 5. Multi-list operations\n"
            << "\t 6. Save lists\n"
            << "\t 7. Load lists\n"
            << "\t 8. Settings\n"
            << "\t 9. About\n"
            << "\t 0. Exit application\n\n";
        const unsigned int menuNumber = fInput::getUnsigned(0u, "Enter corresponding number:\n", 9u);

        switch (menuNumber) {
            case 1: createListPerformer(); break;
            case 2: printLists(); break;
            case 3: if (auto passedList = selectList(); passedList) listMenu(*passedList); break;
            case 4: deleteListPerformer(); break;
            case 5: multiListOperationsMenu(); break;
            case 6: saveVaultPerformer(); break;
            case 7: loadVaultPerformer(); break;
            case 8: settingsMenu(); break;
            case 9: about(); break;
            case 0: default:
                if (fInput::getYesNo("Are you sure you want to exit Mega Linked List Manager?: (y/n)\n") == 'y') {
                    std::cout << "\n\tGoodbye. See you soon.\n";
                    return;
                }
        }
    }
}