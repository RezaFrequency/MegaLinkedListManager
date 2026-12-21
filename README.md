# Mega Linked List Manager

**Mega Linked List Manager (MLLM)** is a comprehensive C++20 console application designed for simultaneous management of multiple linked lists.

It demonstrates the implementation of a custom linked list data structure with deliberate design choices, while showcasing advanced software engineering principles such as explicit resource ownership and lifetime management, failure-atomic operations and strong exception safety, algorithmically optimized operations, and more.


## 🚀 Features

### General
- **List Management:** Create, view, rename, modify, and delete lists.
- **Persistence:** Save and load lists to preserve them across sessions.
- **Automation:** Adjust settings to automatically load lists at startup and save them at shutdown.
- **Safeguarding:** Sensitive and destructive operations request confirmation or provide a cancelation choice before proceeding.

### List Modification
- **Insert**
	- One or more nodes at the beginning
	- One or more nodes at the end
	- One or more nodes after a specific node
	- One node stably into a sorted list
- **Delete**
	- One node at a specific position
	- A range of nodes
	- Nodes with a specific value
	- All nodes
- **Update:** Change the value of a node.
- **Sort:** Sort nodes in acsending order.
- **Reverse:** Reverse the order of nodes in place.

### List Inspection and Analysis
- **Inspect**
	- List name and type
	- Sorted status
	- Node count
- **Visualize**
	- Node values with their link chain
	- Nodes with ordinals, addresses, and values
- **Evaluate**
	- Sum and average of all values
	- Highest and lowest values, with occurrence count and position reporting
- **Search:** Find every occurrence of a value with address and position reporting.

### Multi-List Operations
- **Merge**
	- Two lists into a new list, with either source order
	- Two lists into a new sorted list
	- A list into an existing list, deleting the other
- **Duplicate:** Create a deep copy of an existing list.
- **Copy Nodes Between Lists**
	- All nodes
	- Nodes with a specific value
	- A range of nodes
- **Delete All Lists:** Delete every list stored in the central vault.


## 🛠️ Technical Implementation

The implementation emphasizes modular design, modern C++ features and techniques, explicit resource ownership and lifetime management, failure-atomic operations and strong exception safety, performance and algorithmic optimizations, and more. The following sections describe the main design decisions and selected implementation techniques.

### 1. Architectural Design

MLLM utilizes a **modular architecture** to separate responsibilities:

- **`Signal` namespace:** Manages POSIX signals and Windows console control events, recording their delivery for detection during console input.
- **`fInput` namespace:** Manages console and file input, including acquisition, validation, and sanitization, and throws custom MLLM exceptions.
- **`List` class:** Implements the singly linked list and its operations, maintaining node count and sorted status as metadata.
- **`Vault` class:** Owns lists by name and manages their insertion, deletion, renaming, lookup, and visitation.
- **`ValueFormat` namespace:** Formats floating-point values for console output and persistence with shortest-round-trip decimal representations.
- **`Persistence` namespace:** Saves and retrieves vault data and application settings.
- **`Application` class:** Owns application state and serves as the access point for settings, `Vault`, and `Persistence` operations.
- **`Operator` class:** Manages the console UI, menu navigation, and interactive workflows. It holds a reference to the `Application` singleton and manages application startup and shutdown tasks.
	- **Singleton Pattern:** `Application` and `Operator` use Meyers' singleton pattern to provide controlled access and automatic lifetime management.

### 2. Memory Management

MLLM uses both manual memory management and smart-pointer-based ownership for different resources.

- **Manual Memory Management:** Linked list nodes are dynamically allocated and deallocated through raw pointers. Each list maintains `head` and `tail` pointers to manage its node chain.
- **RAII and Resource Lifetime:** Each `List` object owns its nodes and binds their lifetimes to its own. Destroying a list releases all its nodes automatically.
- **Ownership Through Smart Pointers:** `Vault` stores lists as `std::unique_ptr<List>` values in its underlying `std::map`. Each list is released automatically when the `std::unique_ptr` that owns it is destroyed, whether by deleting one list or by clearing the vault. `Application` also owns its `Vault` through a `std::unique_ptr<Vault>`, to preserve the abstraction boundary.
- **Owning and Non-Owning Pointers:** Ownership of stored lists remains with `Vault`. Pointers returned by lookup operations provide non-owning access, allowing other components to work with stored lists without taking ownership.

### 3. Failure Atomicity and Exception Safety

Multi-step operations use temporary state and rollback techniques to preserve application state when a step fails.

- **Temporary State and Commit:** Operations that replace existing state prepare replacement data separately and commit it only after preparation succeeds. Copy assignment uses copy-and-swap, vault and settings loading build new state before applying it, and file saving writes to a temporary file before attempting to replace the existing one.
- **Failure-Driven Reversion:** Multi-step operations undo changes already made if a later step fails, preventing partially completed operations from leaving unintended changes behind. This applies to range insertion, node copying, list concatenation, duplication, merging, and settings changes.
- **Non-Throwing Operations:** `noexcept` is applied where the operation's contract permits it. Potential failures in these operations are handled internally or communicated through explicit result types, preventing exceptions from escaping non-throwing interfaces.
- **MLLM Exception Hierarchy:** `mllm_exception` provides a base for application-specific exceptions. `input_error` reports failed input operations, including failed console reads and non-EOF file-read failures. `output_error` reports output stream failures, including broken pipes on Windows. `signal_exception` represents delivered signals or console control events. These types allow each failure category to follow the appropriate handling path.

### 4. Linked List Data Structure

`List` implements a custom singly linked list. The following points highlight notable implementation details:

- **Node Architecture:** Each node stores a `double` value and a pointer to the next node.
- **List Metadata:** Each list maintains `head`, `tail`, node count, and sorted status. The `tail` pointer provides direct access to the last node, allowing appends in constant time. The maintained node count uses `std::size_t` as its `size_type` and allows `size()` to return the count in constant time.
- **Optimized Operations:** Various operations, including extended CRUD operations at both node and list levels, are implemented with precise pointer updates and attention to time complexity, space complexity, and operational efficiency.
- **Rule of Five:** The destructor and copy/move constructors and assignment operators implement the Rule of Five. Copying creates an independent node chain and preserves failure atomicity, while moving transfers node ownership and leaves the source in a valid empty state. Both move operations are explicitly declared `noexcept`. Self-assignment and self-move are handled explicitly.
- **Cross-List Operations:**
	- **`operator+`:** Failure-atomic concatenation is provided through ref-qualified overloads that support lvalue and rvalue operands, selecting deep copying or node ownership transfer according to the value categories of the operands, with explicit handling for self-concatenation.
	- **`operator+=`:** Failure-atomic copy-based and move-based append operations are provided, with explicit handling for self-append.
	- **Node Ownership Transfer:** All nodes belonging to a list are transferred to another list in constant time, through relinking. Combined capacity is checked before ownership changes, and the metadata of both lists is updated.
	- **Node Copying:** All nodes, nodes with a specific value, or a range of nodes can be copied to another list. The operation rejects self-copy, checks the destination capacity before copying all nodes or a range, reports the number of copied nodes, and rolls back the appended nodes if an insertion fails.
- **Forward Iterators:** Read-only forward iterators satisfy the standard forward iterator requirements and provide an additional address accessor for node visualization. They are used by iterator-aware interfaces for list traversal and operations such as searching and copying.
- **Optimized Sorted-Status Maintenance:** Sorted status is maintained as node operations modify the list, using the check appropriate to each operation. When a list is already sorted, insertion and update operations determine whether the status remains valid by comparing only the new or changed node with its neighbors, requiring only a constant number of comparisons. When an operation may restore ordering, such as deletion or reversal, its existing traversal checks adjacent values as it processes the list and stops the check at the first out-of-order pair. These optimizations keep the status valid without a separate traversal solely to recalculate sorted status. The status guides sorted insertion and search, allows sorting to return immediately when the list is already sorted, and is displayed to the user as the list's sorted status.

### 5. Algorithm Design and Optimization

The list algorithms are designed around the requirements of each operation, with attention to correct behavior, computational efficiency, and numerical accuracy. The implementation choices account for these considerations according to the task being performed.

- **Stable, Iterative Natural Merge Sort:** `List`'s sorting implementation uses natural merge sort, with the following characteristics:
	- **Merging Ordered Sequences:** Each pass identifies adjacent sequences already in non-decreasing order and merges neighboring ones. Further passes continue until the entire list is sorted.
	- **Stable In-Place Merging:** Nodes are relinked directly, and equal values preserve their original relative order.
	- **Complexity:** The algorithm achieves O(n log n) worst-case time complexity and O(1) auxiliary space complexity.
	- **Avoiding Redundant Sorts:** If a list is already sorted, the sorting operation returns immediately.
- **Stable Sorted Insertion:** Insertion into a sorted list places the new value after existing nodes with equal values, preserving their relative order.
- **Sorted-Status Maintenance During Deletion:** As an example of sorted-status maintenance techniques, `deleteNodesAtLocation()` checks whether deleting the specified nodes restores sorted order, with following optimizations:
	- **Conditional Execution:** Detection logic runs only when the list isn't already sorted.
	- **Early Termination:** Detection stops at the first out-of-order adjacent pair, avoiding unnecessary further comparisons.
	- **No Separate Traversal:** Detection logic is incorporated into the deletion operation, rather than requiring a separate full-list traversal only to recalculate the sorted status.
	- **Complexity:** The checks require O(k) adjacent-value comparisons, where k is the number of pairs examined, with O(n) worst-case complexity for a list of n nodes.
- **Sorted-Aware Search:** Search behavior depends on the list's sorted status:
	- For sorted lists, traversal advances past values smaller than the target and stops once a greater value is reached.
	- For unsorted lists, traversal continues until a match is found or the end is reached.
	- Repeated searches resume after each match, allowing every occurrence to be reported with its address and position.
- **Extreme Value Evaluation and Position Reporting:**
    - **Single-Pass Evaluation:** The requested lowest or highest value and its occurrence count are found in a single traversal.
    - **Position Reporting:** A second traversal identifies and reports the 1-based positions of the occurrences. It stops once all occurrences have been reported, avoiding unnecessary traversal of the remaining nodes.
- **Compensated Summation:**
    - **Accumulation:** `getSum()` and `getAverage()` use Neumaier compensation with `long double` arithmetic to reduce rounding error.
    - **Average Calculation:** The corrected accumulated sum is divided by the node count before conversion to `double`. This can produce a finite average even when the sum is outside the finite `double` range.
    - **Precision and Range:** The precision and range of `long double` are platform-dependent, and accumulation can still become non-finite.

### 6. List Storage and Management

`Vault` owns lists by name in an ordered `std::map<std::string, std::unique_ptr<List>, std::less<>>`. Its interface provides list insertion, deletion, renaming, lookup, state queries, clearing, and visitation. `Vault` is movable but non-copyable, reflecting its exclusive ownership of the stored lists.

- **Map-Based Storage and Heterogeneous Lookup:** The map keeps lists in name order and uses `find()` and `erase()` for name-based access and deletion. Its transparent `std::less<>` comparator enables heterogeneous lookup with compatible types such as `std::string_view`, eliminating the need for constructing a temporary `std::string`.
- **Insertion Optimization and Ownership Transfer:** List insertion uses `lower_bound()` to locate the insertion position and check for an existing name before constructing the `std::string` map key. The resulting position is reused by `emplace_hint()`, avoiding a second map search. Ownership is transferred to the vault only when insertion succeeds; on failure, the caller retains ownership of the list.
- **Failure-Atomic Renaming:** The new key is constructed before the existing map node is extracted, so a key allocation failure leaves the vault untouched. The existing node is then reused: its key is swapped with the new key and the node is reinserted. This preserves the associated `List` object and its ownership.
- **Visitor-Based Traversal:** Lists are visited in name order, and traversal stops early when the visitor returns `false`. `Vault` uses a constrained template for visitation, while `Application` accepts `std::function` to keep its interface independent of `Vault`'s templated implementation.

### 7. Persistent Storage

The `Persistence` namespace stores and retrieves vault data and application settings through human-readable CSV files.

- **CSV Format:** Lists are saved to `MLLM_vault.csv`, with one list per line and values written using shortest-round-trip decimal representations. Settings are stored in `MLLM_settings.csv`.
- **Failure-Atomic Saving:** Vault data is written to a temporary file before a rename attempts to replace the existing save file. Write or close errors prevent replacement unless `Partial Save` is enabled, in which case replacement is attempted despite these errors. A failed rename leaves the existing save file unchanged, and a scope guard removes the temporary file on unsuccessful exit paths.
- **Failure-Atomic Loading:** Loading builds a temporary `Vault` while recording malformed lines, invalid node data, duplicate list names, and allocation failures. The existing vault is replaced only after a complete successful load, or after a partial load accepted by `Partial Load`; a rejected partial load leaves the existing vault unchanged.
- **Fault-Tolerant Loading:** The loader continues processing valid entries when individual lines or lists contain errors. It skips malformed lines, later duplicate names, and lists with invalid node data, and reports counts for malformed lines, duplicate names, and allocation failures, with separate overflow indicators. The load result also distinguishes missing and empty files, filesystem query failures, file opening failures, rejected and accepted partial loads, and full success. An empty save file is treated as a successful empty load and clears the current vault.
- **Manual and Automatic Persistence:** Manual saving asks for confirmation before overwriting an existing save file and if the save file's existence can't be determined, the user is asked whether to continue. Manual loading asks for confirmation before replacing a non-empty vault. `Auto Load` and `Auto Save` control loading lists at startup and saving them at shutdown, respectively. A missing save file causes automatic loading to fail.
- **`Partial Load` and `Partial Save`:** These settings determine whether partial results are accepted during manual persistence operations. `Partial Load` allows successfully loaded lists to replace the current vault even when other entries are rejected because of invalid data or allocation failures. `Partial Save` permits the temporary file to replace the existing save file despite write or close errors, with a warning that the resulting file may be incomplete or corrupt. Automatic loading and saving always reject partial results.
- **Settings Persistence and Validation:** Settings are saved through a temporary file, which replaces the existing settings file only after writing and closing succeed. An existing settings file is accepted only if it contains every expected key exactly once, with valid values within their allowed ranges. A missing settings file leaves the default settings in effect. The defaults are `Auto Load` off, `Auto Save` on, `Partial Load` off, and `Partial Save` off.

### 8. Input Validation

The `fInput` namespace provides a centralized input handling system for interactive input and save file parsing.

- **Safe Input Reading:** Console input checks the output stream and signal state at the common input boundary, detecting output failures, failed reads, and delivered signals in one central place. File input treats EOF as normal completion and reports other read failures.
- **Shared Input Buffer:** Input getters reuse a shared `std::string` buffer, which retains its allocated capacity between reads to reduce repeated allocations.
- **In-Place Input Sanitization:** Input is checked for printable characters before modification, then cleaned in place by removing leading and trailing whitespace and collapsing internal whitespace. Empty, all-whitespace, or invalid input is rejected without leaving a partially cleaned string.
- **Numeric Parsing:** Numeric input is acquired as text, validated, and then parsed. Both parsers are failure-atomic and update their output parameters only after the entire input has passed validation.
	- **General Value Parsing:** Accepts decimal and scientific notation forms, allowing an optional sign, leading zeros, and leading decimal point. It accepts finite normal and subnormal values, including signed zero, and rejects malformed syntax, non-finite spellings, overflow, and nonzero values that underflow to zero.
	- **Unsigned Integer Parsing:** Only accepts an unsigned integer, rejects leading zeros, and detects type-specific overflow. The corresponding input getter enforces configurable minimum and maximum bounds, with an option to accept 0 even when the specified minimum is positive, supporting menu choices, indices, cancelations, and other non-negative blank.
- **Name Validation:** Names are sanitized before use, and commas are rejected to preserve the CSV field structure.
- **Yes/No Input:** Accepts uppercase or lowercase `Y` and `N`, returning the lowercase equivalent.

### 9. Signal Handling

The `Signal` namespace installs platform-specific handlers and records delivered signals or console control events. Console input checks the recorded state and throws `signal_exception` through the application's normal exception handling flow.

- **POSIX:** Uses `sigaction()` for `SIGINT`, `SIGTERM`, `SIGHUP`, `SIGQUIT`, and `SIGPIPE`, recording signal delivery through a `volatile std::sig_atomic_t` variable. The handler only records the event, and the main thread handles it.
- **Windows:** Uses `SetConsoleCtrlHandler()` to handle `CTRL_C_EVENT` and `CTRL_BREAK_EVENT`, recording delivery through an atomic variable.
- **Signal Detection and Read Interruption:** On POSIX, the installed signal action doesn't set `SA_RESTART`, allowing a signal to interrupt a blocking read and cause it to return with `EINTR` rather than restarting it. When the read fails, the console input function detects the pending signal and throws `signal_exception` through the normal exception handling flow.
- **Normal Shutdown:** After `main` catches `signal_exception` and returns the corresponding exit code, normal application shutdown saves the settings and performs the configured auto-save.

### 10. Modern C++ and STL Usage

In addition to the modern C++ features, techniques, and STL types described in the preceding sections, such as `std::map` and `std::unique_ptr`, the implementation uses the following notable features and types:

- **Concepts and Constrained Templates:** Concepts such as `std::unsigned_integral`, `std::predicate`, and `std::invocable` constrain generic interfaces to the intended argument types and callable requirements. They provide compile-time checks for unsigned numeric parsing and the list and settings visitor interfaces.
- **Non-Owning Views:** `std::string_view` is used across input prompts, parsing, and any interface that reads a list name without taking ownership, avoiding unnecessary string construction and copying. In `Vault`, the transparent map comparator also permits heterogeneous lookup using compatible views.
- **Move Semantics and Utility Types:** `std::exchange` transfers node pointers and resets the source state in move operations. Ref-qualified operators distinguish lvalue and rvalue operands, allowing copying or ownership transfer according to the value category of each operand.
- **Character Conversion:** `std::from_chars` converts validated floating-point input, and `std::to_chars` formats values using shortest-round-trip decimal representations for console output and persistence, without relying on locale-sensitive stream formatting.
- **Filesystem Operations:** `std::filesystem` provides file-existence and file-size queries, temporary-file cleanup, and file-renaming operations.
- **Type-Safe Results and Parameters:** `std::optional` represents operations that may have no result, while enum classes distinguish operation outcomes and parameter choices. `using enum` allows scoped enumerators to be used concisely within result-handling code.
- **Fixed-Size Settings Storage:** `std::array` stores the application's fixed set of settings in a compact, fixed-size container.
- **Type-Erased Visitation Interface:** `std::function` provides a non-templated visitation interface at the application boundary, while the lower-level `Vault` visitor uses a constrained template.

### 11. Performance Considerations

Performance is considered throughout the implementation. In addition to the data structure and algorithmic optimizations described in the preceding sections, such as tail-based appending in constant time, sorted-status-aware operations, in-place natural merge sort, and node ownership transfer, the implementation uses several cross-cutting performance choices that affect multiple components or workflows. Other notable design decisions include:

- **Allocation Reduction:** The shared input buffer retains its allocated capacity between input operations, `ValueFormat` reuses a caller-provided buffer when formatting successive values, non-owning `std::string_view` parameters avoid temporary string constructions, and in-place sanitization avoids allocating a separate cleaned string.
- **Move Semantics Across Components:** Move semantics are used across list operations, vault ownership transfer, state replacements, and UI named-list handling. For example, the temporary vault is moved into the application's vault after loading, a newly prepared state is moved into place during replacements, and a selected or renamed list name is moved into the menu's record for that list instead of being copied.

### 12. Other Applied Principles

- **Encapsulation:** The internal node structure and pointer state are private to `List`, and other components interact with it through its public interface. `Vault` in turn owns the stored lists and manages access to them.
- **Const-Correctness:** Operations and interfaces are marked `const` where appropriate, ensuring read-only operations don't inadvertently modify list data.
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