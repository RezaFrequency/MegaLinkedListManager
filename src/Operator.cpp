// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#include "../include/Operator.hpp"

#include "../include/Exception.hpp"
#include "../include/fInput.hpp"
#include "../include/List.hpp"
#include "../include/Application.hpp"

#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <new>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

Operator::Operator() : app(Application::getInstance()) {
    std::cout << "\n\n"
        << "\t=== Mega Linked List Manager ===\n"
        << "\t  === By M. Reza Saberi J. ===\n\n"
        << "\t            Welcome\n"

    // Setting the output precision of double values
        << std::setprecision(std::numeric_limits<double>::digits10);

    // Loading settings
    if (!app.loadSettings()) {
        std::cout << "\nLoading settings failed.\n";
        return;
    }

    // Loading the vault when "Auto Load" is enabled.
    if (auto autoLoad = app.getSetting("Auto Load"); autoLoad && *autoLoad != 0) {
        using enum Application::LoadReport::Result;
        switch (app.loadVault(true).getResult()) {
            case S_EmptyFile:
            case S_Full:
                std::cout << "\nAuto load complete.\n";
                break;
            case F_NotFound:
                std::cout << "\nAuto load failed; save file \"" << app.saveFileName() << "\" not found.\n";
                break;
            default:
                std::cout << "\nAuto load failed.\n";
        }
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
    std::cout << "\nVisualization of list \"" << name << "\":\n\n" << "[Node 1]: " << *it << " --> ";
    ++it;
    List::size_type node = 2;
    constexpr unsigned int nodesPerLine = 6;
    for (; it != list->cend(); ++it, ++node) std::cout << '[' << node << "]: " << *it << " -->" << ((node % nodesPerLine != 0) ? ' ' : '\n');
    std::cout << "Null\n" << std::endl;
}

void Operator::printNodes(NamedListView nl) const {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    std::cout << "\nNodes' details of list \"" << name << "\":\n\n";
    List::size_type node = 1;
    for (auto it = list->cbegin(); it != list->cend(); ++it, ++node)
        std::cout << "Node " << node << " --> Address: " << it.address() << " --> Value: " << *it << '\n'; /* Show address to demonstrate DS */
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

    std::cout << ((list->size() == 1) ? "The sole node's value" : (printSum ? "Sum of nodes' values" : "Average of nodes' values"))
        << " of list \"" << name << "\" is " << *statValue << ".\n";
}

void Operator::printExtremeValue(NamedListView nl, Extreme which) const {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    List::Extreme listExtreme = (which == Extreme::Lowest) ? List::Extreme::Lowest : List::Extreme::Highest;
    const auto [extreme, count] = *list->getExtremeValue(listExtreme); /* getExtremeValue() always returns a value for a non-empty list */

    std::cout << ((which == Extreme::Lowest) ? "Low" : "High") << "est value is " << extreme << ". Number";
    if (count == 1)
        std::cout << " of the sole node containing this value: ";
    else
        std::cout << "s of the " << count << " nodes containing this value: ";

    List::size_type seen = 0, node = 1;

    for (const auto& value : *list) {
        if (value == extreme) {
            std::cout << (seen == 0 ? "" : ", ") << node;
            if (++seen == count) break;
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
    const auto& [name, list] = nl;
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
    const auto& [name, list] = nl;

    list->reverseList();

    std::cout << "List \"" << name << "\" got reversed.\n";
}

void Operator::insertNodeAfterPerformer(const NamedList& nl, InsertAt which) {
    const auto& [name, list] = nl;

    if (which == InsertAt::Location) printList(nl);
    List::size_type locIndex;
    switch (which) {
        case InsertAt::Beginning: locIndex = 0; break;
        case InsertAt::End:       locIndex = list->size(); break;
        case InsertAt::Location:  locIndex = fInput::getUnsigned(List::size_type{0}, "Enter the node number, after which you wish to insert new node (0 for beginning or empty list):\n", list->size());
    }

    using enum List::InsertResult;
    switch (list->insertNodeAfter(locIndex, fInput::getValue("Enter value for new node:\n"))) {
        case F_BadParam: break; /* Unreachable */
        case F_Full: std::cout << "List can't have more nodes.\n"; break;
        case F_BadAlloc: std::cout << "Memory allocation failed. Can't create node.\n"; break;
        case S_Empty: std::cout << "Node inserted at empty list.\n"; break;
        case S_Beginning: std::cout << "Node inserted at beginning.\n"; break;
        case S_Position: std::cout << "Node inserted after node " << locIndex << ".\n"; break;
        case S_End: std::cout << "Node inserted at end.\n";
    }
}

void Operator::insertNodeAtSortedListPerformer(const NamedList& nl) {
    auto& [name, list] = nl;
    if (!list->isSorted()) {
        std::cout << "List is not sorted. Sort the list first.\n";
        return;
    }

    using enum List::SortedInsertResult;
    switch (list->insertNodeAtSortedList(fInput::getValue("Enter value for new node:\n"))) {
        case F_NotSorted: break; /* Unreachable */
        case F_Full: std::cout << "List can't have more nodes.\n"; break;
        case F_BadAlloc: std::cout << "Memory allocation failed. Can't create node.\n"; break;
        case Success: std::cout << "Node inserted at sorted list.\n";
    }
}

void Operator::updateNodePerformer(const NamedList& nl) {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    printList(nl);
    const List::size_type locIndex = fInput::getUnsigned(List::size_type{1}, "Enter the node number to change its value:\n", list->size());
    const double newValue = fInput::getValue("Enter new value:\n");

    list->updateNode(locIndex, newValue);

    std::cout << "Value of node " << locIndex << " changed to " << newValue << ".\n";
}

void Operator::deleteNodeAtLocationPerformer(const NamedList& nl) {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    printList(nl);
    const List::size_type locIndex = fInput::getUnsigned(List::size_type{0}, "Enter node number to delete, or 0 to cancel deletion:\n", list->size());
    if (locIndex == 0) {
        std::cout << "Deletion canceled.\n";
        return;
    }

    list->deleteNodeAtLocation(locIndex, 1);

    std::cout << "Node deleted.\n";
}

void Operator::deleteNodesWithValuePerformer(const NamedList& nl) {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    const double deleteValue = fInput::getValue("Enter value to delete (all nodes with this value will be deleted):\n");
    std::cout << "Are you sure you want to delete all nodes with value " << deleteValue << "?: (y/n)\n";
    if (fInput::getYesNo() == 'n') {
        std::cout << "Deletion canceled.\n";
        return;
    }

    const List::size_type deleteCount = list->deleteNodesWithValue(deleteValue);

    std::cout << deleteCount << " node" << ((deleteCount == 1) ? "" : "s") << " with value " << deleteValue << " found and deleted.\n";
}

void Operator::deleteNodeRangePerformer(const NamedList& nl) {
    if (isEmpty(nl)) return;
    const auto& [name, list] = nl;

    printList(nl);
    const List::size_type firstNode = fInput::getUnsigned(List::size_type{0}, "Enter the number of first node to delete, or 0 to cancel deletion:\n", list->size());
    if (firstNode == 0) {
        std::cout << "Deletion canceled.\n";
        return;
    }
    List::size_type lastNode;
    std::cout << "Enter the number of last node to delete, or 0 to cancel deletion:\n";
    while (true) {
        lastNode = fInput::getUnsigned(List::size_type{0}, "", list->size());
        if (lastNode >= firstNode) break;
        if (lastNode == 0) {
            std::cout << "Deletion canceled.\n";
            return;
        }
        std::cout << "Invalid input. Enter a node number bigger than or equal to " << firstNode << ", or 0:\n";
    }

    const std::size_t deleteCount = lastNode - firstNode + 1;
    list->deleteNodeAtLocation(firstNode, deleteCount);

    std::cout << deleteCount << " node" << ((deleteCount == 1) ? "" : "s") << " deleted.\n";
}

void Operator::clearListPerformer(const NamedList& nl) {
    const auto& [name, list] = nl;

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
        << "\t            Mega Linked List Manager v2.0.0\n"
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

    std::cout << "\nAvailable Lists:\n";
    app.visitLists([](std::string_view name, const List*) { std::cout << "\t\"" << name << "\"\n"; return true; });
    std::cout << std::endl;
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

    printLists();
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
        case F_BadAlloc: std::cout << "Memory allocation failed. Can't create list.\n"; break;
        case F_AddList: std::cout << "Failed to save the new list. Can't create list.\n"; break;
        case Success:
            if (fInput::getYesNo("Do you want to initialize the list?: (y/n)\n") == 'y')
                initializeList(name, *list);
            else
                std::cout << "Empty list \"" << name << "\" created.\n";
    }
}

void Operator::initializeList(std::string_view name, List& list) {
    // Getting initial nodes count
    constexpr List::size_type largeListThreshold = 22;
    List::size_type targetNodeCount;
    while (true) {
        targetNodeCount = fInput::getUnsigned(List::size_type{1}, "How many nodes do you want this list to have?:\n");
        if (targetNodeCount <= largeListThreshold) break;
        std::cout << "Are you sure you want to initialize " << targetNodeCount << " nodes?: (y/n)\n";
        if (fInput::getYesNo() == 'y') break;
    }

    auto isSuccessful = [](List::InsertResult r) {
        using enum List::InsertResult;
        switch (r) {
            case S_Beginning: /* Unreachable */
            case S_Position:  /* Unreachable */
            case S_Empty:
            case S_End: return true;
            case F_BadParam:  /* Unreachable */
            case F_Full:      /* Unreachable */
            case F_BadAlloc:
            default: return false;
        }
    };

    // Nodes creation
    for (List::size_type i = 0; i < targetNodeCount; ++i) {
        std::cout << "Enter value for node " << i + 1 << ":\n";
        try {
            if (!isSuccessful(list.insertNodeAfter(i, fInput::getValue()))) {
                list.clearList();
                std::cout << "User initialization failed. Empty list \"" << name << "\" created.\n";
                return;
            }
        } catch (const mllm_exception&) {
            list.clearList();
            std::cout << "User initialization failed. Empty list \"" << name << "\" created.\n";
            throw;
        }
    }
    std::cout << "List \"" << name << "\" created.\n";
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
        std::cout << "List \"" << toDelete << "\" deletion discarded.\n";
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
        std::cout << "Lists deletion discarded.\n";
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
        case Fail: std::cout << "Load failed.\n"; break;
        case F_FS_Exist: std::cout << "Unable to check save file \"" << app.saveFileName() << "\" existence. Load failed.\n"; break;
        case F_FS_Size: std::cout << "Unable to check save file \"" << app.saveFileName() << "\" size. Load failed.\n"; break;
        case F_Open: std::cout << "Unable to open save file \"" << app.saveFileName() << "\". Load failed.\n"; break;
        case F_Partial: printLog(false); std::cout << "To ignore encountered issues and load anyway, enable \"Partial Load\" in Settings.\n"; break;
        case F_NotFound: std::cout << "Save file \"" << app.saveFileName() << "\" not found.\n"; break;
        case S_EmptyFile: std::cout << "Save file is empty. Load complete.\n"; break;
        case S_Partial: printLog(true); break;
        case S_Full: std::cout << "Load complete.\n";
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
        case Fail: std::cout << "Save failed.\n"; break;
        case F_Open: std::cout << "Unable to open save file. Save failed.\n"; break;
        case F_Write: std::cout << "Unable to write to save file. Save failed. To ignore this error and save anyway, enable \"Partial Save\" in Settings.\n"; break;
        case F_Close: std::cout << "Unable to close save file. Save failed. To ignore this error and save anyway, enable \"Partial Save\" in Settings.\n"; break;
        case F_Rename: std::cout << "Unable to rename save file. Save failed.\n"; break;
        case S_Partial: std::cout << "Save to file \"" << app.saveFileName() << "\" with partial data complete. Save file may be incomplete or corrupt.\n"; break;
        case S_Full: std::cout << "Save to file \"" << app.saveFileName() << "\" complete.\n";
    }
}

void Operator::nodeSender() {
    // Getting lists
    const auto sender = selectList(true, nullptr, "Enter sender list name to select:\n");
    if (!sender) return;
    auto& [senderName, senderList] = *sender;
    const auto [receiverName, receiverList] = *selectList(true, senderList, "Enter receiver list name to select:\n");

    // Getting which nodes to send and whether to delete sent nodes
    std::cout << "\nHow do you want to send nodes?\n\n"
        << "\t1. Send all nodes\n"
        << "\t2. Send all nodes with a value\n\n";
    const unsigned int menuNumber = fInput::getUnsigned(0u, "Enter corresponding number, or 0 to cancel:\n", 2u);
    if (menuNumber == 0) {
        std::cout << "Send canceled.\n";
        return;
    }
    const double sendValue = (menuNumber == 1) ? 0 : fInput::getValue("Enter the value to send:\n");
    const bool deleteSent = fInput::getYesNo("Do you want to delete sent nodes from sender list?: (y/n)\n") == 'y';

    // Sending nodes
    const auto result = senderList->copyNodesTo(*receiverList, ((menuNumber == 1) ? std::nullopt : std::optional{sendValue}));
    if (!result) {
        std::cout << "Send failed.\n";
        return;
    }

    // Sent nodes deletion
    if (deleteSent) {
        if (menuNumber == 1)
            senderList->clearList();
        else
            senderList->deleteNodesWithValue(sendValue);
    }

    std::cout << *result << " requested node" << ((*result == 1) ? "" : "s") << " sent to \"" << receiverName;
    if (deleteSent)
        std::cout << "\", and deleted from \"" << senderName << "\".\n";
    else
        std::cout << "\".\n";
}

void Operator::listMerger() {
    // Getting lists
    auto first = selectList(true);
    if (!first) return;
    auto& [firstName, firstList] = *first;
    auto [secondName, secondList] = *selectList(true, firstList);

    std::cout << "\nHow do you want to merge?\n\n"
        << "\t1. Merge to new list (\"" << firstName << "\" nodes first)\n"
        << "\t2. Merge to new list (\"" << secondName << "\" nodes first)\n"
        << "\t3. Merge to new list and sort\n"
        << "\t4. Merge to \"" << firstName << "\" and delete \"" << secondName << "\"\n"
        << "\t5. Merge to \"" << secondName << "\" and delete \"" << firstName << "\"\n\n";
    const unsigned int menuNumber = fInput::getUnsigned(0u, "Enter corresponding number, or 0 to cancel:\n", 5u);

    switch (menuNumber) {
        case 0:
            std::cout << "Merge canceled.\n";
            return;
        case 2:
        case 5:
            std::swap(firstList, secondList);
            std::swap(firstName, secondName);
        default: break;
    }

    if (menuNumber <= 3) {
        // New list creation
        const std::string mergedName = getNewListName();
        List* const mergedList = app.createList(mergedName).second;
        if (!mergedList) {
            std::cout << "Merge failed.\n";
            return;
        }

        bool deleteOriginals;
        try {
            deleteOriginals = (fInput::getYesNo("Do you want to delete original lists?: (y/n)\n") == 'y');
        } catch (const mllm_exception&) {
            app.deleteList(mergedName);
            throw;
        }

        // Merging to new list
        std::cout << "Starting merge..." << std::endl;
        try {
            *mergedList = *firstList + *secondList;
        } catch (const std::bad_alloc&) {
            app.deleteList(mergedName);
            std::cout << "Merge failed.\n";
            return;
        }

        if (menuNumber == 3) mergedList->sortList();

        // Original lists deletion
        if (deleteOriginals) {
            app.deleteList(firstName);
            app.deleteList(secondName);
        }

        std::cout << "Created merged list \"" << mergedName << "\" from lists \"" << firstName << "\" and \"" << secondName
            << (deleteOriginals ? "\", and deleted original lists.\n" : "\".\n");
    } else {
        // Merging to existing list
        std::cout << "Starting merge..." << std::endl;
        try {
            *firstList += *secondList;
        } catch (const std::bad_alloc&) {
            std::cout << "Merge failed.\n";
            return;
        }

        app.deleteList(secondName);

        std::cout << "Merged both lists to \"" << firstName << "\".\n";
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

    // Copying nodes
    try {
        *duplicateList = *sourceList;
    } catch (const std::bad_alloc&) {
        app.deleteList(duplicateName);
        std::cout << "Duplication failed.\n";
        return;
    }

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
            << "\t19. Update node value\n"
            << "\t20. Delete node at location\n"
            << "\t21. Delete nodes with value\n"
            << "\t22. Delete a range of nodes\n"
            << "\t23. Reset list\n"
            << "\t 0. Go back\n\n";
        const unsigned int menuNumber = fInput::getUnsigned(0u, "Enter corresponding number:\n", 23u);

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
            case 19: updateNodePerformer(list); break;
            case 20: deleteNodeAtLocationPerformer(list); break;
            case 21: deleteNodesWithValuePerformer(list); break;
            case 22: deleteNodeRangePerformer(list); break;
            case 23: clearListPerformer(list); break;
            case 0: default: return;
        }
    }
}

void Operator::MultiListOperationsMenu() {
    while (true) {
        std::cout
            << "\n\t\t== Multi-list Operations Menu ==\n\n"
            << "What do you wish to do?\n\n"
            << "\t 1. Merge 2 lists\n"
            << "\t 2. Duplicate a list\n"
            << "\t 3. Send nodes from a list to another\n"
            << "\t 4. Delete all lists\n"
            << "\t 0. Go back\n\n";
        const unsigned int menuNumber = fInput::getUnsigned(0u, "Enter corresponding number:\n", 4u);

        switch (menuNumber) {
            case 1: listMerger(); break;
            case 2: listDuplicator(); break;
            case 3: nodeSender(); break;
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
            case 5: MultiListOperationsMenu(); break;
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