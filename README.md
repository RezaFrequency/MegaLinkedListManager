# Mega Linked List Manager

**Mega Linked List Manager (MLLM)** is a comprehensive C++20 console application designed for simultaneous management of multiple linked lists.

It demonstrates the implementation of a custom linked list data structure with deliberate design choices, while showcasing advanced software engineering principles such as explicit resource ownership and lifetime management, failure-atomic operations and strong exception safety, algorithmically optimized operations, and more.


## 🚀 Features

### List Lifecycle
- **Create, select, rename, and delete** multiple lists stored in a central vault.
- **Save and load** the vault to and from a CSV file, preserving data across sessions.

### Single-List Operations
- **Insert:** Insert nodes at the beginning, end, after a specific node, or stably into an already sorted list.
- **Delete:** Delete nodes at a specific position or by value, or delete all or a range of nodes.
- **Search:** Find every occurrence of a value with address and position reporting, with optimized behavior for sorted lists.
- **Update:** Change the value of a specific node.
- **Evaluate:** Display the sum, average, and highest/lowest node values, with occurrence count and position reporting.
- **Sort:** Sort nodes using stable, iterative natural merge sort.
- **Reverse:** Reverse the order of nodes in place.
- **Visualize:** Display the linked structure, node ordinals, values, and node addresses.

### Multi-List Operations
- **Merge:** Merge two lists into a new list in either source order, or sorted order, or merge a source list into an existing list and delete the source list.
- **Duplicate:** Create a deep copy of an existing list.
- **Send nodes:** Copy all nodes or nodes with a specific value to another list, and optionally delete the copied nodes from the source.
- **Delete all lists:** Delete every list stored in the central vault.


## 🛠️ Technical Implementation

The implementation emphasizes modular design, modern C++ features and techniques, explicit resource ownership and lifetime management, failure-atomic operations and strong exception safety, performance and algorithmic optimizations, and more. The following sections describe the main design decisions and selected implementation techniques.

### 1. Architectural Design

- MLLM utilizes a **modular architecture** to separate responsibilities:
	- **`Signal` namespace:** Manages POSIX signals and Windows console control events, recording their delivery for detection during console input.
	- **`fInput` namespace:** Manages console and file input, including acquisition, validation, and sanitization, and throws custom MLLM exceptions.
	- **`List` class:** Implements the singly linked list and its operations, maintaining node count and sorted status as metadata.
	- **`Vault` class:** Owns lists by name and manages their insertion, deletion, renaming, lookup, and visitation.
	- **`Persistence` namespace:** Saves and retrieves vault data and application settings.
	- **`Application` class:** Owns application state and serves as the access point for settings, `Vault`, and `Persistence` operations.
	- **`Operator` class:** Manages the console UI, menu navigation, and interactive workflows. It holds a reference to the `Application` singleton and manages application startup and shutdown tasks.
- **Singleton Pattern:** `Application` and `Operator` use Meyers' singleton pattern to provide controlled access and automatic lifetime management.

### 2. Memory Management

MLLM uses both manual memory management and smart-pointer-based ownership for different resources.

- **Manual Memory Management:** Linked list nodes are dynamically allocated and deallocated through raw pointers. Each list maintains `head` and `tail` pointers to manage its node chain.
- **RAII and Resource Lifetime:** Each `List` object owns its nodes and binds their lifetimes to its own. Destroying a list releases all its nodes automatically.
- **Ownership Through Smart Pointers:** `Vault` stores lists as `std::unique_ptr<List>` values in its underlying `std::map`. Removing a list or clearing the vault releases the lists it owns automatically. `Application` also owns its `Vault` through a `std::unique_ptr<Vault>`, to preserve the application boundary.
- **Owning and Non-Owning Pointers:** Ownership of stored lists remains with `Vault`. Pointers returned by lookup operations provide non-owning access, allowing other components to work with stored lists without taking ownership.

### 3. Failure Atomicity and Exception Safety

Multi-step operations use temporary state and rollback techniques to preserve application state when a step fails.

- **Temporary State and Commit:** Operations that replace existing state prepare replacement data separately and commit it only after preparation succeeds. Copy assignment uses copy-and-swap, vault and settings loading build new state before applying it, and file saving writes to a temporary file before attempting to replace the existing one.
- **Failure-Driven Reversion:** Multi-step operations undo changes already made if a later step fails, preventing partially completed operations from leaving unintended changes behind. This applies to node copying, list concatenation, duplication, and merging. A settings change is also reverted if persisting the new value fails.
- **Non-Throwing Operations:** `noexcept` is applied where the operation's contract permits it. Potential failures are handled internally or communicated through explicit result types, preventing exceptions from escaping non-throwing interfaces.
- **MLLM Exception Hierarchy:** `mllm_exception` provides a base for application-specific exceptions. `input_error` reports failed input operations, including failed console reads and non-EOF file-read failures. `output_error` reports output stream failures, including broken pipes on Windows. `signal_exception` represents delivered signals or console control events. These types allow each failure category to follow the appropriate handling path.

### 4. Input Validation

The `fInput` namespace provides a centralized input handling system for interactive input and save file parsing.

- **Safe Input Reading:** Console input checks the output stream and signal state at the common input boundary, detecting output failures, failed reads, and delivered signals in one central place. If a read fails, a delivered signal is distinguished from an input failure. File input treats EOF as normal completion and reports other read failures.
- **Shared Input Buffer:** Input getters reuse a shared `std::string` buffer, which retains its allocated capacity between reads to reduce repeated allocations.
- **In-Place Input Sanitization:** Input is checked for printable characters before any modification, then cleaned in place by removing leading and trailing whitespace and collapsing internal whitespace. Empty, all-whitespace, or invalid input is rejected without leaving a partially cleaned string.
- **Manual Numeric Parsing:** Input is acquired as text and parsed manually when a numeric value is required. Both parsers update their output parameters only after the entire input has passed validation.
	- **Signed Integer and Floating-Point Parsing:** The parser validates numeric format, sign and decimal-point placement, leading-zero rules, overflow, and finiteness. It continues checking fractional digits even after further digits can no longer affect the represented `double` value.
	- **Unsigned Integer Parsing:** A parser constrained to unsigned integer types checks digit format, leading-zero rules, and type-specific overflow. The corresponding input getter also enforces configurable minimum and maximum bounds, supporting menu choices, indices, and other non-negative numeric inputs.
- **Name Validation:** Names are sanitized before use, and commas are rejected to preserve the CSV field structure.

### 5. Linked List Data Structure

`List` implements a custom singly linked list. The following points highlight notable implementation details:

- **Node Architecture:** Each node stores a `double` value and a pointer to the next node.
- **List Metadata:** Each list maintains `head`, `tail`, node count, and sorted status. The `tail` pointer provides direct access to the last node, which allows appending in constant time. Node count uses `std::size_t` as its `size_type`.
- **Optimized Operations:** Various operations, including extended CRUD operations at both node and list levels, are implemented with precise pointer updates and attention to time complexity, space complexity, and operational efficiency.
- **Rule of Five:** The destructor and copy/move constructors and assignment operators implement the Rule of Five. Copying creates an independent node chain and preserves failure atomicity, while moving transfers node ownership and leaves the source in a valid empty state. Both move operations are explicitly declared `noexcept`. Self-assignment and self-move are handled explicitly.
- **Cross-List Operations:**
	- **`operator+`:** Failure-atomic concatenation is provided through ref-qualified overloads that support lvalue and rvalue operands, selecting deep copying or node ownership transfer according to the value categories of the operands.
	- **`operator+=`:** Failure-atomic copy-based and move-based append operations are provided, with explicit handling for self-append.
	- **Node Ownership Transfer:** All nodes belonging to a list are transferred to another list in constant time, through relinking. Combined capacity is checked before ownership changes, and the metadata of both lists is updated.
	- **Node Copying:** All nodes or only nodes with a specified value can be copied to another list. The operation rejects self-copy, checks the destination capacity before copying all nodes, reports the number of copied nodes, and rolls back the appended nodes if an insertion fails.
- **Forward Iterators:** Mutable and const forward iterators satisfy the standard forward iterator requirements and provide an additional address accessor for node visualization. They are used for list traversal and operations such as searching and copying.
- **Optimized Sorted-Status Maintenance:** Sorted status is maintained as node operations modify the list, using the check appropriate to each operation. When a list is already sorted, insertion and update operations determine whether the status remains valid by comparing only the new or changed node with its neighbors, providing constant time complexity. When an operation may restore ordering, such as deletion or reversal, its existing traversal checks adjacent values as it processes the list and stops the check at the first out-of-order pair. These optimizations keep the status valid without a separate traversal solely to recalculate sorted status. The status guides sorted insertion and search, allows sorting to return immediately when the list is already sorted, and is displayed to the user as the list's sorted status.

### 6. Algorithm Optimizations

- **Stable, Iterative Natural Merge Sort:** The sorting implementation uses natural merge sort, with the following characteristics:
	- **Merging Ordered Sequences:** Each pass identifies adjacent sequences already in non-decreasing order and merges neighboring ones. Further passes continue until the entire list is sorted.
	- **Stable In-Place Merging:** Nodes are relinked directly, and equal values preserve their original relative order.
	- **Complexity:** The algorithm achieves O(n log n) worst-case time complexity and O(1) auxiliary space complexity.
	- **Avoiding Redundant Sorts:** If a list is already sorted, the sorting operation returns immediately.
- **Sorted-Status Maintenance During Deletion:** Node deletion logic determines whether removing nodes restores sorted order, with specific optimizations:
	- **Conditional Execution:** Detection logic runs only when the list isn't already sorted.
	- **Early Termination:** Detection stops at the first out-of-order adjacent pair and no subsequent nodes are examined.
	- **No Separate Traversal:** Detection logic is integrated into the deletion logic, achieving O(k) average-case time complexity for the k nodes examined.
- **Sorted-Aware Search:** Search behavior depends on the list's sorted status:
	- For sorted lists, traversal advances past values smaller than the target and stops once a greater value is reached.
	- For unsorted lists, traversal continues until a match is found or the end is reached.
	- Repeated searches resume after each match, allowing every occurrence to be reported with its address and position.

### 7. Vault: List Storage and Management

`Vault` owns lists by name in an ordered `std::map<std::string, std::unique_ptr<List>, std::less<>>`. Its interface provides list insertion, deletion, renaming, lookup, state queries, clearing, and visitation. `Vault` is movable but non-copyable, reflecting its exclusive ownership of the stored lists.

- **Map-Based Storage and Heterogeneous Lookup:** The map keeps lists in name order and uses `find()` and `erase()` for name-based access and removal. Its transparent `std::less<>` comparator enables heterogeneous lookup with compatible types such as `std::string_view`, eliminating the need for constructing a temporary `std::string`.
- **Insertion Optimization and Ownership Transfer:** List insertion uses `lower_bound()` to locate the insertion position and check for an existing name before constructing the `std::string` map key. The resulting position is reused by `emplace_hint()`, avoiding a second map search. Ownership is transferred to the vault only when insertion succeeds; on failure, the caller retains ownership of the list.
- **Failure-Atomic Renaming:** The new key is constructed before the existing map node is extracted, so a key allocation failure leaves the vault untouched. The existing node is then reused: its key is swapped with the new key and the node is reinserted. This preserves the associated `List` object and its ownership.
- **Visitor-Based Traversal:** Lists are visited in name order, and traversal stops early when the visitor returns `false`. `Vault` uses a constrained template for visitation, while `Application` accepts `std::function` to keep its interface independent of `Vault`'s templated implementation.

### 8. Persistent Storage

The `Persistence` namespace stores and retrieves vault data and application settings through human-readable CSV files.

- **CSV Format:** All lists are saved to `MLLM_vault.csv`, with one list per line and values at full precision. Settings are stored in `MLLM_settings.csv`.
- **Failure Atomicity in Vault Saving:** Vault data is written to a temporary file before a rename attempts to replace the existing save file. When `Partial Save` is disabled, write or close failures cause the temporary file to be removed, leaving the existing save file untouched.
- **Failure Atomicity in Vault Loading:** Loading builds a temporary `Vault` while recording invalid lines, duplicate list names, and allocation failures. The existing vault is replaced only after a complete successful load, or after an accepted partial load when `Partial Load` is enabled; a rejected partial load leaves the existing vault unchanged.
- **Fault-Tolerant Loading:** The loader continues processing valid entries when individual lines or lists contain errors. It skips malformed lines, later duplicate names, and lists with invalid node data, and reports counts for malformed lines, duplicate names, and allocation failures, with separate overflow indicators. The load result also distinguishes missing and empty files, filesystem query failures, file opening failures, rejected and accepted partial loads, and full success.
- **Overwrite Protection:** Manual saving asks for confirmation before overwriting an existing save file, and manual loading asks for confirmation before replacing the current lists. If the save file's existence can't be determined, the user is asked whether to continue.
- **Settings Persistence and Validation:** Settings are persisted across sessions alongside the vault data. They are saved through a temporary file, which replaces the existing settings file only after writing and closing succeed. If a settings file exists, it is accepted only if it contains every expected key exactly once, with valid values within their allowed ranges. Settings are applied only after the entire file passes validation. If the settings file is missing, the default settings remain in effect.
- **Automatic Load/Save:** The `Auto Load` and `Auto Save` settings control loading lists during startup and saving them during shutdown. A missing save file is reported as an auto-load failure, while an empty save file is treated as a successful empty load.
- **`Partial Load` and `Partial Save`:** These settings determine whether partial results are accepted during manual operations. `Partial Load` allows successfully loaded lists to replace the current vault even when other entries are rejected because of invalid data or allocation failures. `Partial Save` permits the temporary file to replace the existing save file despite write or close errors, with a warning that the resulting file may be incomplete or corrupt. Automatic loading and saving always reject partial results.

### 9. Signal Handling

The `Signal` namespace installs platform-specific handlers and records delivered signals or console control events. Console input checks the recorded state and throws `signal_exception` through the application's normal exception handling flow.

- **POSIX:** Uses `sigaction()` for `SIGINT`, `SIGTERM`, `SIGHUP`, `SIGQUIT`, and `SIGPIPE`, recording signal delivery through a `volatile std::sig_atomic_t` variable. The handler only records the event, and the main thread handles it.
- **Windows:** Uses `SetConsoleCtrlHandler()` to handle `CTRL_C_EVENT` and `CTRL_BREAK_EVENT`, recording delivery through an atomic variable.
- **Signal Detection and Read Interruption:** On POSIX, the installed signal action doesn't set `SA_RESTART`, allowing a signal to interrupt a blocking read and cause it to return with `EINTR` rather than restarting it. When the read fails, the console input function detects the pending signal and throws `signal_exception` through the normal exception handling flow.
- **Normal Shutdown:** After `main` catches `signal_exception` and returns the corresponding exit code, normal application shutdown saves the settings and performs the configured auto-save.

### 10. Modern C++ and STL Usage

In addition to the modern C++ features, techniques, and STL types described in the preceding sections, such as `std::map` and `std::unique_ptr`, the implementation uses the following notable features and types:

- **Concepts and Constrained Templates:** Concepts such as `std::unsigned_integral`, `std::predicate`, and `std::invocable`, together with `requires` clauses, constrain generic interfaces to the intended types and callable requirements. They provide compile-time checks for unsigned numeric parsing, visitor functions, and constrained iterator conversions.
- **Type Traits and Iterator Support:** `std::conditional_t` selects the appropriate pointer and reference types for mutable and const iterators within a shared implementation. Iterator traits provide the associated types and category required by standard iterator-aware interfaces. A constrained conversion constructor permits mutable iterators to convert to const iterators.
- **Non-Owning Views:** `std::string_view` is used across input prompts, parsing, and any interface that reads a list name without taking ownership, avoiding unnecessary string construction and copying. In `Vault`, the transparent map comparator also permits heterogeneous lookup using compatible views.
- **Move Semantics and Utility Types:** `std::exchange` transfers node pointers and resets the source state in move operations. Ref-qualified operators distinguish lvalue and rvalue operands, allowing copying or ownership transfer according to the value category of each operand.
- **Type-Safe Results and Parameters:** `std::optional` represents operations that may have no result, while enum classes distinguish operation outcomes and parameter choices. `using enum` allows scoped enumerators to be used concisely within result-handling code.
- **Fixed-Size Settings Storage:** `std::array` stores the application's fixed set of settings in a compact, fixed-size container.
- **Type-Erased Visitation Interface:** `std::function` provides a non-templated visitation interface at the application boundary, while the lower-level `Vault` visitor uses a constrained template.

### 11. Performance Considerations

Performance is considered throughout the implementation. In addition to the data structure and algorithmic optimizations described in the preceding sections, such as tail-based appending in constant time, sorted-status-aware operations, in-place natural merge sort, and node ownership transfer, the implementation uses several cross-cutting performance choices that affect multiple components or workflows. Other notable design decisions include:

- **Allocation Reduction:** Non-owning `std::string_view` parameters avoid temporary strings, the shared input buffer retains allocated capacity between reads, and input sanitization compacts the input in place instead of allocating a separate cleaned string.
- **Move Semantics Across Components:** Move semantics are used across list operations, vault ownership transfer, state replacements, and UI named-list handling. For example, the temporary vault is moved into the application's vault after loading, a newly prepared state is moved into place during replacements, and a selected or renamed list name is moved into the menu's record for that list instead of being copied.
- **Single-Pass Extreme Value Evaluation:** The extreme value computation finds the requested value and counts its occurrences in one traversal.

### 12. Other Applied Principles

- **Encapsulation:** The internal node structure and pointer state are private to `List`, and other components interact with it through its public interface. `Vault` in turn owns the stored lists and manages access to them.
- **Const-Correctness:** Operations and interfaces are marked `const` where appropriate, ensuring read-only operations don't inadvertently modify list data. Const iterators provide read-only traversal.
- **Explicit Process Exit Codes:** The `ExitCode` namespace maps termination paths to distinct codes: success (`0`), handler installation failure (`1`), input error (`2`), output error (`3`), signal exception (`4`), MLLM exception (`7`), allocation error (`8`), and unknown exceptions (`9`).
- **Considered and Handled Edge Cases:** Operations account for empty lists, duplicate names, invalid indices and ranges, maximum node count, self-copy and self-move cases, allocation failures, malformed save data, and stream or filesystem errors.


## 💻 Compilation & Usage

### Prerequisites
- A C++ compiler with support for C++20 or later (GCC, Clang, MSVC, MinGW, etc.)

### Compilation
After navigating to the project directory, compile the application using one of the following commands:

macOS/Linux:
```bash
clang++ -std=c++20 -O3 src/*.cpp -o MLLM
```
Linux:
```bash
g++ -std=c++20 -O3 src/*.cpp -o MLLM
```
Windows (MinGW):
```bash
g++ -std=c++20 -O3 src/*.cpp -o MLLM.exe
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
Launch the application to access the main menu. Create a list, then navigate through the menus using the numeric options displayed on the screen. Operations provide interactive prompts, confirmations, and result messages. The vault and settings files are created in the application's working directory.


## 🤝 Contributing
Contributions are welcome in all forms, including fixes, improvements, refactoring, documentation updates, new features and ideas for further development. Please submit changes via pull requests.