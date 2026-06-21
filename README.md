# Mega Linked List Manager

**Mega Linked List Manager** is a console-based C++ application designed for simultaneous management of multiple linked lists. It demonstrates the implementation of a custom linked list data structure from the ground up without reliance on the STL list container, showcasing advanced software engineering principles, proper memory management and more.


## 🚀 Features

### List Lifecycle
- **Create, select, rename, and delete** multiple lists stored in a central vault.
- **Save and load** the vault to/from a CSV file, enabling persistent storage across sessions.

### Single-List Operations
- **Insert:** Insert nodes at the beginning, end, at a specific index, or stably into sorted lists.
- **Delete:** Delete nodes by specific index or value, or delete all nodes.
- **Search:** Locate values with address and index reporting, optimized based on the list's sorted state.
- **Update:** Modify value of a specific node.
- **Evaluate:** Display sum, average, and highest/lowest values of nodes.
- **Sort:** Sort nodes using optimized Bubble Sort.
- **Reverse:** Reverse order of nodes.
- **Visualize:** Visualize list structure and node linkages, or nodes with details.

### Multi-List Operations
- **Merge:** Merge two lists using distinct modes.
- **Duplicate:** Create deep copies of existing lists.
- **Send nodes:** Transfer or copy values of all nodes or nodes with a specific value, from one list to another.


## 🛠️ Technical Implementation

This project was engineered with a focus on stability, modularity, and explicit resource management. The following design and implementation principles were applied:

### 1. Architectural Design
- This application utilizes a **modular architecture** to separate concerns:
	- **fInput Class:** Manages input acquisition, safety, validation, and sanitization.
	- **List Class:** Linked list data structure implementation. Performs single-list operations.
	- **System Class:** Owns List objects and manages their lifecycle and persistence.
	- **ListUtilities Class:** Performs multi-list operations.
	- **Operator Class:** Manages application lifetime, displays menus and calls corresponding System, List and ListUtilities operations.
- **Singleton Pattern:** System and Operator classes are implemented using Meyer’s Singleton, providing a controlled global access point and automatic lifetime management.

### 2. Memory Management
- **Resource Lifecycle:** Manual memory allocations and deallocations follow RAII principles. Memory allocated for nodes and lists is freed upon deletion.
- **Exception Safety:** System monitors for custom and std exceptions during node and list creation, and map insertions, and provides mechanisms to prevent memory leaks and failures.
- **Failure‑Driven Reversion:** Multi‑step operations (e.g., list creation, renaming, merging, duplication) are designed to either complete fully or revert completely. No partial modifications persist after failure.
- **Copy Control:** Copy constructors and assignment operators are explicitly deleted to prevent shallow copy and double-free issues.

### 3. Input Validation
This application implements a **custom input handling system, as fInput Class**:
- **Safe Input Reading:** Handles EOF conditions and stream failures for both console and file input.
- **Input Sanitization:** Removes excessive whitespace, validates printable characters, and normalizes input before processing.
- **Type Validation:** Directly parses strings to validate integer and floating-point numbers and reject invalid formats before processing.
- **Overflow Protection:** Includes boundary checks to prevent overflow during input.

### 4. Linked List Data Structure
The following points highlight a selection of **notable implementation details**:
- **Node Architecture:** Custom node structure with double data storage and pointer to next node.
- **Optimized Operations:** Various operations (including extended CRUD operations, at both node and list levels) are implemented, with precise pointer reassignment and attention to efficiency.
- **Single Node Constructor:** Controlled node creation via a central private method, with overflow and exception handling.
- **Tail Tracking:** Lists maintain tail (last node) pointer in addition to head (first node) pointer, to optimize operations (e.g., list creation and loading, node insertion and sending, lists merging and duplication).
- **Sorted Status Tracking:** Real-time tracking of sorted status, enabling algorithmic optimizations.

### 5. Algorithm Optimizations 
- This application implements **Bubble Sort** for linked lists, with specific optimizations:
	- **Early Termination:** Monitors for passes without swaps to finish early and achieve O(n) best-case complexity.
	- **Reduced Iterations:** Tracks the last swap position to ignore already-sorted segments in subsequent passes.
- As part of **sorted status tracking logic**, deletion methods check whether the list becomes sorted after deleting nodes, with specific optimizations:
	- **Conditional Execution:** Detection logic runs only when the list is not sorted.
	- **Early Termination:** Scanning stops at the first out‑of‑order pair and no subsequent nodes are examined.
	- **No Separate Traverse:** Tracking logic leverages existing deletion logic, achieving O(k) average-case complexity.
- **Search logic** is optimized based on whether a list is sorted or not.

### 6. Persistent Storage

- **CSV Format:** All lists are saved to a human‑readable CSV file (`MLLM_vault.csv`), with one list per line and values at full precision.
- **Atomic Saving:** Data is first saved to a temporary file, then renamed to the target file, keeping current save file untouched in case of mid‑save failures.
- **Atomic Loading:** Data is first loaded to a temporary container. The vault will be updated only after save file successful parsing and user confirmation, keeping the existing state untouched on failure or cancellation.
- **Fault‑Tolerant Loading:** As well as missing/empty/unreadable save file handling, the loader subsystem detects invalid formatting, duplicate list names and memory allocation errors, and reports encountered issues with exact counts for each category. Then offers the user the choice to load or discard the valid portion of the data.
- **Overwrite Protection:** User confirmation is required to overwrite existing save file when saving, and existing lists when loading.
- **System Settings:** User preferences (e.g., Auto Save, Auto Load) are stored in the settings file (`MLLM_settings.csv`) and applied automatically, enabling automatic save and load operations.

### 7. Other Applied Principles
- **Member Access Control:** Strict encapsulation through private data members and public interface methods.
- **Const-Correctness:** Methods are marked as const where appropriate to ensure they do not inadvertently modify list data during read operations.
- **Considered and Handled Edge Cases**


## 💻 Compilation & Usage

### Prerequisites
- A C++ compiler with support for C++17 or later (GCC, Clang, MSVC, MinGW, etc.)

### Compilation
After navigating to the source code directory, compile the application using one of the following commands:

macOS/Linux:
```bash
clang++ -std=c++17 -O3 main.cpp -o MLLM
```
Windows/Linux:
```bash
g++ -std=c++17 -O3 main.cpp -o MLLM.exe
```

### Execution
Run one of the following commands:

macOS/Linux:
```bash
./MLLM
```
Windows:
```bash
.\MLLM.exe
```

### Usage
Launch the application to access the main menu.
Create a list, then navigate through the menus using the numeric options displayed on the screen. All operations provide interactive messages.


## 🤝 Contributing
Contributions are welcome in all forms, including fixes, improvements, refactoring, documentation updates, new features and ideas for further development. Please submit changes via pull requests.
Some suggestions for further development are already noted in source code using FFVD tags.