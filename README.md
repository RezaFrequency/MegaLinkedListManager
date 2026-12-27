# Mega Linked List Manager

**Mega Linked List Manager (MLLM)** is a comprehensive C++20 console application designed for simultaneous management of multiple linked lists.

It demonstrates the implementation of a custom linked list data structure with deliberate design choices, while showcasing advanced software engineering principles such as explicit resource ownership and lifetime management, failure-atomic operations and strong exception safety, and algorithm design and optimization.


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
- **Sort:** Sort nodes in ascending order.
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
- **Overview:** View each stored list's name, node count, and sorted status in aligned columns.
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


## 🛠️ Engineering

For an in-depth look at MLLM's engineering, see the [Engineering Guide](Engineering.md).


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
Contributions are welcome in all forms, including fixes, improvements, refactoring, documentation updates, new features and ideas for further development. Please submit changes through pull requests, and use issues to report problems or discuss ideas.