// Copyright (C) M. Reza Saberi J. This file is part of Mega Linked List Manager (MLLM), licensed under GPLv3; see LICENSE.

#include "../include/List.hpp"

#include <cmath>
#include <limits>
#include <new>
#include <optional>
#include <utility>

namespace {
    // Uses Neumaier compensation with long double arithmetic to reduce rounding error during accumulation.
    class Accumulator {

        long double sum = 0, correction = 0;

        public:

        // Adds 'value' to sum. Returns false if an intermediate result becomes non-finite.
        bool add(double value) noexcept {
            const long double x = static_cast<long double>(value);
            if (!std::isfinite(x)) return false;
            const long double nextSum = sum + x;
            if (!std::isfinite(nextSum)) return false;
            const long double nextCorrection = correction + (std::fabs(sum) >= std::fabs(x) ? (sum - nextSum) + x : (x - nextSum) + sum);
            if (!std::isfinite(nextCorrection)) return false;

            sum = nextSum;
            correction = nextCorrection;
            return true;
        }

        // Returns the corrected accumulated sum.
        long double total() const noexcept { return sum + correction; }

    };

    // Returns whether 'value' is finite and within the finite range of double.
    bool finiteDouble(long double value) noexcept {
        constexpr long double maxDouble = static_cast<long double>(std::numeric_limits<double>::max());
        return (std::isfinite(value) && value <= maxDouble && value >= -maxDouble);
    }
}

std::pair<List::CreateNodeResult, List::Node*> List::createNode(double value) const noexcept {
    using enum CreateNodeResult;
    if (!std::isfinite(value)) return {F_NonFinite, nullptr};
    if (nodeCount == maxSize()) return {F_Full, nullptr};
    try {
        return {Success, new Node{value}};
    } catch (const std::bad_alloc&) {
        return {F_BadAlloc, nullptr};
    }
}

bool List::moveNodesFrom(List&& other) noexcept {
    if (this == &other || other.empty()) return true;
    if (empty()) {
        head = other.head;
        nodeCount = other.nodeCount;
        sorted = other.sorted;
    } else {
        if (nodeCount > maxSize() - other.nodeCount) return false;
        tail->link = other.head;
        nodeCount += other.nodeCount;
        sorted = (!sorted || !other.sorted) ? false : tail->info <= other.head->info;
    }
    other.head = nullptr;
    other.nodeCount = 0;
    other.sorted = true;
    tail = std::exchange(other.tail, nullptr);
    return true;
}

List::List(const List& other) {
    if (!other.copyNodesTo(*this)) throw std::bad_alloc();
}

List::List(List&& other) noexcept :
    head(std::exchange(other.head, nullptr)),
    tail(std::exchange(other.tail, nullptr)),
    nodeCount(std::exchange(other.nodeCount, 0)),
    sorted(std::exchange(other.sorted, true)) {
}

List& List::operator=(const List& other) {
    if (this == &other) return *this;
    List temp(other);
    std::swap(head, temp.head);
    std::swap(tail, temp.tail);
    std::swap(nodeCount, temp.nodeCount);
    std::swap(sorted, temp.sorted);
    return *this;
}

List& List::operator=(List&& other) noexcept {
    if (this == &other) return *this;
    clearList();
    head = std::exchange(other.head, nullptr);
    tail = std::exchange(other.tail, nullptr);
    nodeCount = std::exchange(other.nodeCount, 0);
    sorted = std::exchange(other.sorted, true);
    return *this;
}

List::~List() noexcept {
    clearList();
}

List List::operator+(const List& other) const & {
    List temp;
    if (!copyNodesTo(temp) || !other.copyNodesTo(temp)) throw std::bad_alloc();
    return temp;
}

List List::operator+(List&& other) const & {
    List temp;
    if (!copyNodesTo(temp) || !temp.moveNodesFrom(std::move(other))) throw std::bad_alloc();
    return temp;
}

List List::operator+(const List& other) && {
    if (this == &other) return *this + std::move(*this);
    List temp;
    temp.moveNodesFrom(std::move(*this));
    if (!other.copyNodesTo(temp)) {
        moveNodesFrom(std::move(temp));
        throw std::bad_alloc();
    }
    return temp;
}

List List::operator+(List&& other) && {
    if (this == &other) return *this + std::move(*this);
    List temp;
    temp.moveNodesFrom(std::move(*this));
    if (!temp.moveNodesFrom(std::move(other))) {
        moveNodesFrom(std::move(temp));
        throw std::bad_alloc();
    }
    return temp;
}

List& List::operator+=(const List& other) {
    if (this == &other) {
        List clone(*this);
        if (!clone.copyNodesTo(*this)) throw std::bad_alloc();
        return *this;
    }
    if (!other.copyNodesTo(*this)) throw std::bad_alloc();
    return *this;
}

List& List::operator+=(List&& other) {
    if (!moveNodesFrom(std::move(other))) throw std::bad_alloc();
    return *this;
}

std::optional<List::size_type> List::copyNodesTo(List& target, std::optional<double> copyValue) const noexcept {
    if (this == &target || (copyValue && !std::isfinite(*copyValue))) return std::nullopt;
    if (!copyValue && target.nodeCount > target.maxSize() - nodeCount) return std::nullopt;
    size_type copiedCount = 0;
    using enum InsertResult;
    for (const auto& value : *this) {
        if (copyValue && value != *copyValue) continue;
        if (auto r = target.insertNodeAfter(target.nodeCount, value); r != S_End && r != S_Empty) {
            target.deleteNodesAtLocation(target.nodeCount - copiedCount + 1, copiedCount);
            return std::nullopt;
        }
        ++copiedCount;
    }
    return copiedCount;
}

std::optional<List::size_type> List::copyRangeTo(List& target, size_type first, size_type last) const noexcept {
    if (this == &target || first == 0 || last > nodeCount || first > last) return std::nullopt;
    const size_type rangeCount = last - first + 1;
    if (target.nodeCount > target.maxSize() - rangeCount) return std::nullopt;
    const_iterator it = cbegin();
    for (size_type i = 1; i < first; ++i, ++it);
    size_type copiedCount = 0;
    using enum InsertResult;
    for (; copiedCount < rangeCount; ++it, ++copiedCount) {
        if (auto r = target.insertNodeAfter(target.nodeCount, *it); r != S_End && r != S_Empty) {
            target.deleteNodesAtLocation(target.nodeCount - copiedCount + 1, copiedCount);
            return std::nullopt;
        }
    }
    return copiedCount;
}

void List::clearList() noexcept {
    while (!empty()) {
        Node* const next = head->link;
        delete head;
        head = next;
    }
    tail = nullptr;
    nodeCount = 0;
    sorted = true;
}

std::optional<double> List::getSum() const noexcept {
    if (empty()) return std::nullopt;
    Accumulator accumulator;
    for (const auto& value : *this) if (!accumulator.add(value)) return std::nullopt;
    const long double result = accumulator.total();
    if (finiteDouble(result)) return static_cast<double>(result);
    return std::nullopt;
}

std::optional<double> List::getAverage() const noexcept {
    if (empty()) return std::nullopt;
    Accumulator accumulator;
    for (const auto& value : *this) if (!accumulator.add(value)) return std::nullopt;
    const long double result = accumulator.total() / static_cast<long double>(nodeCount);
    if (finiteDouble(result)) return static_cast<double>(result);
    return std::nullopt;
}

std::optional<std::pair<double, List::size_type>> List::getExtremeValue(Extreme which) const noexcept {
    if (empty()) return std::nullopt;
    double extreme = head->info;
    size_type i = 0;
    for (const auto& value : *this) {
        if (value == extreme)
            ++i;
        else if (bool newExtreme = (which == Extreme::Lowest) ? value < extreme : value > extreme; newExtreme) {
            extreme = value;
            i = 1;
        }
    }
    return std::pair{extreme, i};
}

std::optional<std::pair<List::const_iterator, List::size_type>> List::searchList(const_iterator from, double value) const noexcept {
    if (!std::isfinite(value)) return std::nullopt;
    auto it = from;
    size_type i = 0;
    if (sorted) {
        for (; it != end() && *it < value; ++it, ++i);
        if (it != end() && *it == value) return std::pair{it, i};
    } else {
        for (; it != end(); ++it, ++i) if (*it == value) return std::pair{it, i};
    }
    return std::nullopt;
}

void List::sortList() noexcept {
    if (sorted) return;
    // anomaly: A logical value indicating whether an out-of-order adjacent pair has been found.
    // Also used to maintain sorted status in reverse, update, and delete operations.
    bool anomaly;
    do {
        // Setting anomaly to false before each pass
        anomaly = false;
        Node preHead; /* Obviates the need for separate empty list handling */
        Node* newTail = &preHead; /* Tail of the newly built list */
        Node* ptr = head; /* The node currently being inspected during the sort */
        while (ptr) {
            // Finding the first sorted sequence
            Node* a = ptr;
            for (; ptr->link && ptr->info <= ptr->link->info; ptr = ptr->link);
            Node* aTail = ptr;
            // Checking if another sorted sequence exists
            Node* b = ptr->link;
            if (!b) {
                // Attaching the remaining sequence and ending the pass
                newTail->link = a;
                newTail = aTail;
                break;
            }
            anomaly = true;
            // Detaching the first sorted sequence
            ptr->link = nullptr;
            // Finding the second sorted sequence
            ptr = b;
            for (; ptr->link && ptr->info <= ptr->link->info; ptr = ptr->link);
            Node* bTail = ptr;
            // Preserving the unprocessed nodes of the pass
            Node* next = ptr->link;
            // Detaching the second sorted sequence
            ptr->link = nullptr;
            // Merging two sorted sequences
            while (a && b) {
                if (a->info <= b->info) {
                    newTail = newTail->link = a;
                    a = a->link;
                } else {
                    newTail = newTail->link = b;
                    b = b->link;
                }
            }
            // Attaching remaining nodes + Advancing newTail to merged sequence tail
            newTail->link = a ? a : b;
            newTail = a ? aTail : bTail;
            // Moving on to the next unprocessed sequence
            ptr = next;
        }
        // Setting the head and tail from the temporary boundary pointers
        head = preHead.link;
        tail = newTail;
    } while (anomaly);
    sorted = true;
}

void List::reverseList() noexcept {
    if (empty()) return;
    Node *prev = nullptr, *current = head, *next = head->link; /* Previous, current, and next nodes in the traversal */
    bool anomaly = false;
    for (; next; prev = current, current = next, next = next->link) {
        current->link = prev;
        if (!anomaly) anomaly = current->info < next->info;
    }
    current->link = prev;
    tail = head;
    head = current;
    sorted = !anomaly;
}

List::InsertResult List::insertNodeAfter(size_type locIndex, double value) noexcept {
    using enum InsertResult;
    if (locIndex > nodeCount) return F_BadParam;
    // New node creation
    const auto [result, newNode] = createNode(value);
    switch (result) {
        case CreateNodeResult::F_NonFinite: return F_NonFinite;
        case CreateNodeResult::F_Full:      return F_Full;
        case CreateNodeResult::F_BadAlloc:  return F_BadAlloc;
        case CreateNodeResult::Success:     break;
    }
    // Insertion into empty list
    if (empty()) {
        head = tail = newNode;
        ++nodeCount;
        return S_Empty;
    }
    // Insertion at the end
    if (locIndex == nodeCount) {
        if (sorted) sorted = tail->info <= newNode->info;
        tail = tail->link = newNode;
        ++nodeCount;
        return S_End;
    }
    // Insertion at the beginning
    if (locIndex == 0) {
        newNode->link = head;
        head = newNode;
        if (sorted) sorted = head->info <= head->link->info;
        ++nodeCount;
        return S_Beginning;
    }
    // Insertion at the middle
    Node* loc = head; /* Pointer to the node preceding the insertion location */
    for (size_type i = 1; i < locIndex; ++i, loc = loc->link);
    newNode->link = loc->link;
    loc->link = newNode;
    if (sorted) sorted = loc->info <= loc->link->info && loc->link->info <= loc->link->link->info;
    ++nodeCount;
    return S_Position;
}

List::SortedInsertResult List::insertNodeAtSortedList(double value) noexcept {
    using enum SortedInsertResult;
    if (!sorted) return F_NotSorted;
    // New node creation
    const auto [result, newNode] = createNode(value);
    switch (result) {
        case CreateNodeResult::F_NonFinite: return F_NonFinite;
        case CreateNodeResult::F_Full:      return F_Full;
        case CreateNodeResult::F_BadAlloc:  return F_BadAlloc;
        case CreateNodeResult::Success:     break;
    }
    // Insertion
    if (empty())
        head = tail = newNode;
    else {
        if (newNode->info < head->info) {
            newNode->link = head;
            head = newNode;
        } else {
            Node* ptr = head;
            for (; ptr->link && ptr->link->info <= newNode->info; ptr = ptr->link);
            newNode->link = ptr->link;
            if (!ptr->link) tail = newNode;
            ptr->link = newNode;
        }
    }
    ++nodeCount;
    return Success;
}

List::UpdateResult List::updateNode(size_type locIndex, double newValue) noexcept {
    using enum List::UpdateResult;
    if (!std::isfinite(newValue)) return F_NonFinite;
    if (locIndex == 0 || locIndex > nodeCount) return F_BadParam;
    // Updating + Sorted status tracking
    Node* loc = head;
    double prevValue;
    bool anomaly = false;
    for (size_type i = 1; i < locIndex; ++i, loc = loc->link) {
        if (i == locIndex - 1)
            prevValue = loc->info;
        else
            if (!anomaly) anomaly = loc->info > loc->link->info;
    }
    loc->info = newValue;
    // Sorted status tracking
    if (sorted)
        sorted = (locIndex == 1) ? (nodeCount == 1 || loc->info <= loc->link->info) : (prevValue <= loc->info && (!loc->link || loc->info <= loc->link->info));
    else if (!anomaly) {
        if (locIndex != 1) anomaly = prevValue > loc->info;
        for (; loc->link; loc = loc->link) {
            if (!anomaly) anomaly = loc->info > loc->link->info;
            else break;
        }
        sorted = !anomaly;
    }
    return Success;
}

void List::deleteNodesAtLocation(size_type locIndex, size_type deleteCount) noexcept {
    if (locIndex == 0 || locIndex > nodeCount || deleteCount == 0 || deleteCount > nodeCount - locIndex + 1) return;
    // Deletion + Sorted status tracking
    Node* ptr = head; /* Pointer to the node before the to-be-deleted nodes */
    bool anomaly = false;
    for (size_type i = 0; i < deleteCount; ++i, --nodeCount) {
        if (locIndex != 1) {
            // Finding the deletion location once
            if (i == 0) {
                if (!sorted && locIndex != 2) anomaly = ptr->info > ptr->link->info;
                for (size_type j = 3; j <= locIndex; ++j) {
                    ptr = ptr->link;
                    if (!sorted && !anomaly && j != locIndex) anomaly = ptr->info > ptr->link->info;
                }
            }
            // Deletion
            Node* const doomed = ptr->link;
            ptr->link = ptr->link->link;
            delete doomed;
            if (!ptr->link) tail = ptr;
        } else {
            // Deletion of the head node
            Node* const doomed = head;
            ptr = head = head->link;
            delete doomed;
            if (empty()) tail = nullptr;
        }
    }
    // Sorted status tracking
    if (!sorted && ptr) {
        for (; ptr->link; ptr = ptr->link) {
            if (!anomaly) anomaly = ptr->info > ptr->link->info;
            else break;
        }
    }
    sorted = !anomaly;
}

List::size_type List::deleteNodesWithValue(double value) noexcept {
    if (!std::isfinite(value) || empty()) return 0;
    // Deletion of head nodes
    size_type deleteCount = 0;
    Node* ptr = head;
    while (!empty() && head->info == value) {
        Node* const doomed = head;
        ptr = head = head->link;
        delete doomed;
        --nodeCount;
        ++deleteCount;
    }
    // Returning if list gets empty
    if (empty()) {
        tail = nullptr;
        sorted = true;
        return deleteCount;
    }
    // Deletion + Sorted status tracking
    bool anomaly = false;
    while (ptr->link) {
        if (ptr->link->info == value) {
            Node* const doomed = ptr->link;
            ptr->link = ptr->link->link;
            delete doomed;
            if (!ptr->link) tail = ptr;
            --nodeCount;
            ++deleteCount;
        } else {
            if (!sorted && !anomaly) anomaly = ptr->info > ptr->link->info;
            ptr = ptr->link;
        }
    }
    sorted = !anomaly;
    return deleteCount;
}