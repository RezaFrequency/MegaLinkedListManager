// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <utility>

class List;
class Application;

// Console UI.
// Manages startup and shutdown operations.
// Displays the interactive menus, translates user choices into List and Application operations, and outputs formatted results.
class Operator {

    Application& app;

    // Loads persisted application state.
    Operator();

    Operator(const Operator&) = delete;
    Operator& operator=(const Operator&) = delete;

    using NamedList     = std::pair<std::string, List*>;
    using NamedListView = std::pair<std::string_view, const List*>;

    bool isEmpty(NamedListView nl) const;

    // Prints a list's node values and their link chain.
    void printList(NamedListView nl) const;

    // Prints a list's node values and their ordinals and addresses.
    void printNodes(NamedListView nl) const;

    void printNodeCount(NamedListView nl) const;

    enum class Stat : bool {Sum, Average};
    void printSumOrAverage(NamedListView nl, Stat which) const;

    enum class Extreme : bool {Lowest, Highest};

    // Prints a list's highest or lowest value, its occurrence count, and the 1-based positions of the occurrences.
    void printExtremeValue(NamedListView nl, Extreme which) const;

    void printSortedStatus(NamedListView nl) const;

    // Searches for every occurrence of a value by repeatedly resuming search from the previous match.
    void searchListPerformer(NamedListView nl) const;

    void sortListPerformer(const NamedList& nl);

    void reverseListPerformer(const NamedList& nl);

    enum class InsertAt : unsigned char {Beginning, End, Location};
    void insertNodeAfterPerformer(const NamedList& nl, InsertAt which = InsertAt::Location);

    void insertNodeAtSortedListPerformer(const NamedList& nl);

    void insertNodeRangePerformer(const NamedList& nl);

    void updateNodePerformer(const NamedList& nl);

    void deleteNodeAtLocationPerformer(const NamedList& nl);

    void deleteNodesWithValuePerformer(const NamedList& nl);

    void deleteNodeRangePerformer(const NamedList& nl);

    void clearListPerformer(const NamedList& nl);

    void about() const;

    // Prints each list's name, node count, and sorted status in aligned columns.
    void printLists() const;

    // Prints settings with 1-based ordinals and returns the number of settings.
    unsigned int printSettings() const;

    // Selects a list to operate on.
    // 'selectTwoLists' requires two distinct lists; 'firstList' is excluded when provided.
    // Returns nullopt if there are too few lists or the parameter combination is invalid.
    std::optional<NamedList> selectList(bool selectTwoLists = false, const List* firstList = nullptr, std::string_view prompt = "Enter list name to select:\n") const;

    // Gets a cleaned list name that isn't already in the vault.
    std::string getNewListName() const;

    // Creates a list and optionally initializes it.
    // Non-atomic; a failed initialization leaves the newly created list.
    void createListPerformer();

    // Initializes an empty list with a user-selected number of nodes.
    // Failure-atomic; restores empty state if any allocation failure occurs.
    void initializeList(std::string_view name, List& list);

    void renameListPerformer(NamedList& nl);

    void deleteListPerformer();

    // Deletes all lists.
    void clearListsPerformer();

    void loadVaultPerformer();

    void saveVaultPerformer();

    // Copies all nodes, nodes with a specific value, or a range of nodes to another list, and optionally deletes the copied nodes from the source list.
    // Failure-atomic; if copying fails, the destination list is restored to its original state.
    void nodeCopier();

    // Merges two lists into a new list or an existing list.
    // Failure-atomic; if merging fails, the newly created merged list is deleted, or the target list is restored to its original state.
    void listMerger();

    // Creates a deep copy of a list with a new name.
    // Failure-atomic; deletes the new list if duplication fails. The source list is never modified.
    void listDuplicator();

    // Displays the list operations menu and calls the selected operation.
    void listMenu(NamedList& list);

    // Displays the multi-list operations menu and calls the selected operation.
    void multiListOperationsMenu();

    // Displays settings menu and changes settings.
    void settingsMenu();

    public:

    // Returns the single Operator instance.
    static Operator& getInstance();

    // Saves persisted state on shutdown.
    ~Operator();

    // Displays the main menu and calls the selected operation.
    void mainMenu();

};