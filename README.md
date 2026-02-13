# Mega Linked List Manager

**Mega Linked List Manager** is a console-based C++ application designed for simultaneous management of multiple linked lists. It demonstrates the implementation of a custom linked list data structure from the ground up without reliance on the STL std::list container, showcasing advanced software engineering principles, proper memory management and more.


## 🚀 Features

### List Operations
- **Insertion:** Insertion at the beginning, end, at a specific index, or stable insertion into sorted lists.
- **Deletion:** Removal of nodes by specific index or value.
- **Search:** Locating values with address and index reporting, optimized based on the list's sorted state.
- **Update:** Specific node value modification.
- **Sort:** Adaptive bubble sort with optimizations.
- **Visualization:** Visualization of list structure and node linkages, or nodes with details
- **Metadata Tracking:** Real-time tracking of nodes count and sorted status to optimize operations.

### List Management
- **List Lifecycle:** Create, select, rename, and delete multiple lists stored in a central vault.
- **Merging:** Merge two lists using distinct strategies.
- **Duplication:** Create deep copies of existing lists.


## 🛠️ Technical Implementation

This project was engineered with a focus on stability, modularity, and explicit resource management. The following design and implementation principles were applied:

### 1. Architectural Design
- This application utilizes a modular architecture to separate concerns:
	- **List Class:** Data structure implementation. Performs single-list operations.
	- **System Class:** Manages List objects lifecycle (creation, deletion and storage) and performs multi-list operations
	- **Operator Class:** Manages application lifetime, displays menus and calls corresponding System and List operations.
- Singleton Pattern: System and Operator classes are implemented using Meyer’s Singleton, providing a controlled global access point and automatic lifetime management.

### 2. Memory Management & RAII
- Resource Management: Manual allocation and deallocation follow RAII principles. Destructors ensure all heap-allocated nodes and lists are freed upon list deletion or application exit.
- Exception Safety: System monitors for std::bad_alloc during node and list creation and provide mechanisms to prevent memory leaks, and crashes during memory exhaustion.
- Failure‑Driven Reversion: Multi‑step operations (e.g., list creation, merging, duplication) are designed to either complete fully or revert completely. No partial modifications persist after failure.
- Copy Control: Copy constructors and assignment operators are explicitly deleted to prevent shallow copy and double-free issues.

### 3. Custom Input Validation
This application implements a manual input handling system, as **fInput Class**, to ensure the stability of the std::cin stream:
- Safe Input Reading: Handles std::cin stream corruption and EOF conditions.
- Input Sanitization: Removes excessive whitespace, validates printable characters, and normalizes input before processing.
- Type Validation: Directly parses strings to validate integers and floating-point numbers and reject invalid formats before processing.
- Overflow Protection: Includes boundary checks to prevent numerical overflow/underflow during input.

### 4. Linked List Data Structure
The following points highlight a selection of notable implementation details:
- Node Architecture: Custom node structure with double data storage and forward pointer.
- Lifecycle Operations: Various operations (including extended CRUD operations, at both node and list levels) with proper pointer reassignment and memory cleanup.
- Single Node Constructor: Controlled node creation via a central private method, with overflow, pending node, and exception handling.
- Tail Tracking: Lists maintain tail (last node) pointer in addition to head (first node) pointer, to optimize operations (e.g., node appending, duplication).
- Metadata Preservation: Real-time tracking of node count and sorted status, also to enable algorithmic optimizations.

### 5. Algorithm Optimizations 
- The application implements an adaptive Bubble Sort for linked lists, with specific optimizations:
	- Early Termination: Monitors for passes without swaps to finish early and achieve O(n) best-case complexity.
	- Reduced Iterations: Tracks the last swap position to ignore already-sorted segments in subsequent passes.
- As part of sorted status tracking, deletion methods check whether the list becomes sorted after deleting nodes, with specific optimizations:
	- Conditional Execution: Detection logic runs only when the list is not sorted.
	- Early Termination: Scanning stops at the first out‑of‑order pair and no subsequent nodes are examined.
	- No Extra Traverse: Instead of adding one full traverse after deletion, detection logic leverages existing deletion logic to achieve O(k) average-case complexity with no separate passes.
- Search logic is optimized based on whether a list is sorted or not.

### 6. Other Applied Principles
- Member Access Control: Strict encapsulation through private data members and public interface methods.
- State Awareness: Methods are marked as const where appropriate to ensure they do not inadvertently modify list data during read operations.
- Defensive programming and edge case handling throughout


## 💻 Compilation & Usage

### Prerequisites
- A C++ compiler with support for C++11 or later (GCC, Clang, MSVC, MinGW, etc.)

### Compilation
After navigating to the source code directory, compile the application using one of the following commands:

macOS/Linux:
```bash
clang++ -std=c++11 -O3 main.cpp -o Mega_Linked_List_Manager
```
Windows/Linux:
```bash
g++ -std=c++11 -O3 main.cpp -o Mega_Linked_List_Manager.exe
```

### Execution
Run one of the following commands:
macOS/Linux:
```bash
./Mega_Linked_List_Manager
```
Windows:
```bash
.\Mega_Linked_List_Manager.exe
```

### Usage
Launch the application to access the main menu.
Create a list, then navigate through the menus using the numeric options displayed on screen. All operations provide interactive prompts and input validation.


## 🤝 Contributing
Contributions are welcome in all forms, including fixes, improvements, refactoring, documentation updates, new features and ideas for further development. Please submit changes via pull requests.
Some suggestions for further development are already noted in source code comments using FFVD tags.