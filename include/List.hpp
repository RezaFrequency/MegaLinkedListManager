// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

#include <cstddef>
#include <iterator>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>

// Singly linked list implementation.
// Maintains node count and sorted status as metadata.
// Supports copy/move semantics, and provides mutable and const forward iterators.
class List {

    public:

    using size_type = std::size_t;

    private:

    struct Node {
        double info;
        Node* link = nullptr;
    };

    Node* head = nullptr; /* First node */
    Node* tail = nullptr; /* Last node */
    size_type nodeCount = 0;
    bool sorted = true;

    enum class CreateNodeResult : unsigned char {F_Full, F_BadAlloc, Success};

    // Creates a node with 'value'. Returns the creation result, and the new node's address if creation succeeds.
    std::pair<CreateNodeResult, Node*> createNode(double value) const noexcept;

    // Appends all nodes of 'other' into this list by transferring their ownership.
    // No-op for self-move or empty 'other'.
    // Failure-atomic; appends 'other' and leaves it empty only if the combined size doesn't exceed max size.
    bool moveNodesFrom(List&& other) noexcept;

    public:

    // Constructs an empty list.
    List() noexcept = default;

    // Failure-atomic copy constructor. Deep copies 'other'.
    List(const List& other);

    // Move constructor. Transfers nodes ownership from 'other' and leaves it empty.
    List(List&& other) noexcept;

    // Failure-atomic deep copy assignment.
    List& operator=(const List& other);

    // Move assignment.
    List& operator=(List&& other) noexcept;

    ~List() noexcept;

    // Failure-atomic concatenation of two lists (lvalue - lvalue).
    List operator+(const List& other) const &;

    // Failure-atomic concatenation of two lists (lvalue - rvalue).
    List operator+(List&& other) const &;

    // Failure-atomic concatenation of two lists (rvalue - lvalue).
    List operator+(const List& other) &&;

    // Failure-atomic concatenation of two lists (rvalue - rvalue).
    List operator+(List&& other) &&;

    // Failure-atomic append by deep copy.
    List& operator+=(const List& other);

    // Failure-atomic append by ownership transfer.
    List& operator+=(List&& other);

    // Appends nodes to 'target' by deep copying.
    // Appends all nodes, or nodes with 'sendValue' when specified. Returns the number of copied nodes.
    // Failure-atomic; rolls back appended nodes if an insertion fails.
    std::optional<size_type> copyNodesTo(List& target, std::optional<double> sendValue = std::nullopt) const noexcept;

    // Deletes all nodes and restores empty state.
    void clearList() noexcept;

    // Mutable and const forward iterator.
    template <bool isConst>
    class forwardIterator {

        template <bool> friend class forwardIterator;
        using nodePtr = std::conditional_t<isConst, const Node*, Node*>;
        nodePtr ptr;

        public:

        using iterator_category = std::forward_iterator_tag;
        using value_type = double;
        using difference_type = std::ptrdiff_t;
        using pointer = std::conditional_t<isConst, const double*, double*>;
        using reference = std::conditional_t<isConst, const double&, double&>;

        forwardIterator() noexcept : ptr(nullptr) {}
        forwardIterator(nodePtr p) noexcept : ptr(p) {}

        // Constructs a const iterator from a mutable iterator.
        forwardIterator(const forwardIterator<false>& other) noexcept requires isConst : ptr(other.ptr) {}

        reference operator*() const noexcept { return ptr->info; }
        pointer operator->() const noexcept { return &(ptr->info); }

        forwardIterator& operator++() noexcept { ptr = ptr->link; return *this; }
        forwardIterator operator++(int) noexcept { auto temp = *this; ++(*this); return temp; }

        bool operator==(const forwardIterator& other) const noexcept { return ptr == other.ptr; }
        bool operator!=(const forwardIterator& other) const noexcept { return !(*this == other); }

        // Returns the address of the current node for visualization.
        const void* address() const noexcept { return ptr; }

    };

    using iterator = forwardIterator<false>;
    using const_iterator = forwardIterator<true>;

    iterator begin() noexcept { return iterator(head); }
    iterator end() noexcept { return iterator(nullptr); }
    const_iterator begin() const noexcept { return const_iterator(head); }
    const_iterator end() const noexcept { return const_iterator(nullptr); }
    const_iterator cbegin() const noexcept { return const_iterator(head); }
    const_iterator cend() const noexcept { return const_iterator(nullptr); }

    // Returns the maximum representable node count.
    constexpr size_type maxSize() const noexcept { return std::numeric_limits<size_type>::max(); }

    // Return the number of nodes.
    size_type size() const noexcept { return nodeCount; }

    // Returns whether the list is empty.
    bool empty() const noexcept { return !head; }

    // Returns the sum of all nodes values, or nullopt if the list is empty or sum becomes non-finite.
    std::optional<double> getSum() const noexcept;

    // Returns the average of all nodes values, or nullopt if the list is empty or sum is non-finite.
    std::optional<double> getAverage() const noexcept;

    enum class Extreme : bool {Lowest, Highest};

    // Returns the lowest or highest node value and its occurrence count, or nullopt if the list is empty.
    std::optional<std::pair<double, size_type>> getExtremeValue(Extreme which) const noexcept;

    // Returns the sorted status.
    bool isSorted() const noexcept { return sorted; }

    // Searches for 'value', starting at iterator 'from'.
    // Returns an iterator to the first match and its distance from 'from', or nullopt if no match is found.
    // For a sorted list, traversal stops once 'value' can no longer occur.
    std::optional<std::pair<const_iterator, size_type>> searchList(const_iterator from, double value) const noexcept;

    // Sorts the list in place in ascending order.
    // Uses stable iterative natural merge sort, achieving O(n log n) time complexity and O(1) space complexity.
    void sortList() noexcept;

    // Reverses the list in place.
    void reverseList() noexcept;

    enum class InsertResult : unsigned char {F_BadParam, F_Full, F_BadAlloc, S_Empty, S_Beginning, S_Position, S_End};

    // Inserts a node after a given 1-based node index; 0 inserts at the beginning or into an empty list.
    // Returns the insertion result.
    InsertResult insertNodeAfter(size_type locIndex, double value) noexcept;

    enum class SortedInsertResult : unsigned char {F_NotSorted, F_Full, F_BadAlloc, Success};

    // Inserts a node into an already sorted list while preserving the order of equal values.
    // Returns the insertion result.
    SortedInsertResult insertNodeAtSortedList(double value) noexcept;

    // Updates the value of the node at the given 1-based index.
    // Returns early if 'locIndex' is invalid.
    void updateNode(size_type locIndex, double newValue) noexcept;

    // Deletes a range of nodes starting at a given 1-based index.
    // Returns early if either 'locIndex' or 'deleteCount' is invalid.
    void deleteNodeAtLocation(size_type locIndex, size_type deleteCount) noexcept;

    // Deletes all nodes with a given value.
    // Returns the number of deleted nodes.
    size_type deleteNodesWithValue(double value) noexcept;

};