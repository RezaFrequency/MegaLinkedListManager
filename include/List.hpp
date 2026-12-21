// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#pragma once

#include <cstddef>
#include <iterator>
#include <limits>
#include <optional>
#include <utility>

// Singly linked list implementation.
// Maintains node count and sorted status as metadata.
// Supports copy/move semantics, and provides read-only forward iterators.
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

    enum class CreateNodeResult : unsigned char {F_NonFinite, F_Full, F_BadAlloc, Success};

    // Creates a node with finite 'value'. Returns the creation result, and the new node's address if creation succeeds.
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

    // Move constructor. Transfers ownership of 'other' nodes and leaves it empty.
    List(List&& other) noexcept;

    // Failure-atomic copy/move assignment.
    List& operator=(const List& other);
    List& operator=(List&& other) noexcept;

    ~List() noexcept;

    // Failure-atomic concatenation.
    List operator+(const List& other) const &; /* lvalue - lvalue */
    List operator+(List&& other) const &;      /* lvalue - rvalue */
    List operator+(const List& other) &&;      /* rvalue - lvalue */
    List operator+(List&& other) &&;           /* rvalue - rvalue */

    // Failure-atomic append.
    List& operator+=(const List& other); /* By deep copy */
    List& operator+=(List&& other);      /* By ownership transfer */

    // Appends nodes to 'target' by deep copying.
    // Appends all nodes, or nodes equal to 'copyValue' when specified.
    // Returns the number of copied nodes, or nullopt if 'target' is the same list or lacks capacity, 'copyValue' is non-finite, or an insertion fails.
    // Failure-atomic; rolls back appended nodes if an insertion fails.
    std::optional<size_type> copyNodesTo(List& target, std::optional<double> copyValue = std::nullopt) const noexcept;

    // Appends the [first, last] range of nodes with 1-based node indices to 'target' by deep copying.
    // Returns the number of copied nodes, or nullopt if the range is invalid, 'target' is the same list or lacks capacity, or an insertion fails.
    // Failure-atomic; rolls back appended nodes if an insertion fails.
    std::optional<size_type> copyRangeTo(List& target, size_type first, size_type last) const noexcept;

    // Deletes all nodes and restores empty state.
    void clearList() noexcept;

    // Read-only forward iterator.
    class forwardIterator {

        const Node* ptr;

        public:

        using iterator_category = std::forward_iterator_tag;
        using value_type = double;
        using difference_type = std::ptrdiff_t;
        using pointer = const double*;
        using reference = const double&;

        forwardIterator() noexcept : ptr(nullptr) {}
        forwardIterator(const Node* p) noexcept : ptr(p) {}

        reference operator*() const noexcept { return ptr->info; }
        pointer operator->() const noexcept { return &(ptr->info); }

        forwardIterator& operator++() noexcept { ptr = ptr->link; return *this; }
        forwardIterator operator++(int) noexcept { auto temp = *this; ++(*this); return temp; }

        bool operator==(const forwardIterator& other) const noexcept { return ptr == other.ptr; }
        bool operator!=(const forwardIterator& other) const noexcept { return !(*this == other); }

        // Returns the address of the current node for visualization.
        const void* address() const noexcept { return ptr; }

    };

    using iterator = forwardIterator;
    using const_iterator = forwardIterator;

    iterator begin() noexcept { return iterator(head); }
    iterator end()   noexcept { return iterator(nullptr); }
    const_iterator begin()  const noexcept { return const_iterator(head); }
    const_iterator cbegin() const noexcept { return const_iterator(head); }
    const_iterator end()    const noexcept { return const_iterator(nullptr); }
    const_iterator cend()   const noexcept { return const_iterator(nullptr); }

    // Returns the maximum representable node count.
    constexpr size_type maxSize() const noexcept { return std::numeric_limits<size_type>::max(); }

    // Returns the number of nodes.
    size_type size() const noexcept { return nodeCount; }

    // Returns whether the list is empty.
    bool empty() const noexcept { return !head; }

    // Returns the sum of all node values, or nullopt if the list is empty, accumulation becomes non-finite, or the sum is outside the finite double range.
    std::optional<double> getSum() const noexcept;

    // Returns the average of all node values, or nullopt if the list is empty, accumulation becomes non-finite, or the average is outside the finite double range.
    std::optional<double> getAverage() const noexcept;

    enum class Extreme : bool {Lowest, Highest};

    // Returns the lowest or highest node value and its occurrence count, or nullopt if the list is empty.
    std::optional<std::pair<double, size_type>> getExtremeValue(Extreme which) const noexcept;

    // Returns the sorted status.
    bool isSorted() const noexcept { return sorted; }

    // Searches for finite 'value', starting at iterator 'from'.
    // Returns an iterator to the first match and its distance from 'from', or nullopt if no match is found.
    // For a sorted list, traversal stops once 'value' can no longer occur.
    std::optional<std::pair<const_iterator, size_type>> searchList(const_iterator from, double value) const noexcept;

    // Sorts the list in place in ascending order.
    // Uses stable iterative natural merge sort, achieving O(n log n) time complexity and O(1) space complexity.
    void sortList() noexcept;

    // Reverses the list in place.
    void reverseList() noexcept;

    enum class InsertResult : unsigned char {F_NonFinite, F_BadParam, F_Full, F_BadAlloc, S_Empty, S_Beginning, S_Position, S_End};

    // Inserts finite 'value' after the given 1-based node index; 0 inserts at the beginning or into an empty list.
    // Returns the insertion result.
    InsertResult insertNodeAfter(size_type locIndex, double value) noexcept;

    enum class SortedInsertResult : unsigned char {F_NonFinite, F_NotSorted, F_Full, F_BadAlloc, Success};

    // Inserts finite 'value' into a sorted list while preserving the order of equal values.
    // Returns the insertion result.
    SortedInsertResult insertNodeAtSortedList(double value) noexcept;

    enum class UpdateResult : unsigned char {F_NonFinite, F_BadParam, Success};

    // Updates the value at the given 1-based node index to finite 'newValue'.
    // Returns the update result.
    UpdateResult updateNode(size_type locIndex, double newValue) noexcept;

    // Deletes 'deleteCount' nodes starting at the given 1-based node index.
    // Returns early if either 'locIndex' or 'deleteCount' is invalid.
    void deleteNodesAtLocation(size_type locIndex, size_type deleteCount) noexcept;

    // Deletes all nodes equal to the given finite 'value'.
    // Returns the number of deleted nodes, or 0 for an empty list or a non-finite 'value'.
    size_type deleteNodesWithValue(double value) noexcept;

};