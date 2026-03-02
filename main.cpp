/*
*   Mega Linked List Manager - Advanced Linked List Management System By M. Reza Saberi J.
*   Copyright (C) 2026 M. Reza Saberi J.

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License version 3, as
    published by the Free Software Foundation.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program. If not, see <https://www.gnu.org/licenses/gpl-3.0.html>.
*/

/*      == README ==
*
*   This is Mega Linked List Manager. An advanced linked list management system.
*   MLLM provides the ability of creating linked lists and performing various operations on them.
*   And utilizes a modular architecture to separate concerns.
*   All of this code is written by me, with little help and little idea about common implementations, as a challenge.
*   Functions and Variables names, and cout commands are self-explanatory, so I'm not providing further comments.
*   Also, I'm providing minimum duplicate comments on similar things. All to reduce clutter.
*   This code is on C++11 by choice.
*   Standard library functions usage (e.g. stoi) is minimal to none. It's replaced by fInput class, also for academic purposes.
*   Minimal use of temporary containers. Watch their flow.
*/

// v1.4.1

#include <iostream>
#include <string>
#include <map>
#include <utility>
#include <exception>
#include <stdexcept>
#include <climits>
#include <cmath>
#include <cctype>
#include <cfloat>
using namespace std;

class fatal_input_error : public exception {
    public:
    const char* what() const noexcept override {
        return "Fatal input error detected. Exiting program.\n";
    }
};

class fInput {
    
    public:

    // std::getline with failure management and prompt
    static void getline(string& s, const string& prompt = "") {
        if (!prompt.empty()) cout << prompt;
        if (!std::getline(cin, s)) throw fatal_input_error();
    }

    // Function to validate input (only integer or float)
    static bool isNumber(const string& s, double& result) {
        if (s.empty()) return false;
        string::size_type i = (s[0] == '+' || s[0] == '-') ? 1u : 0u;
        if (i == s.size() || s.back() == '.' || s[i] == '.') return false;
        if (s[i] == '0' && s.size() - i > 1u && s[i+1] != '.') return false;
        double whole = 0, frac = 0, factor = 0.1;
        bool dotSeen = false;
        for (; i < s.size(); i++) {
            if (isdigit(static_cast<unsigned char>(s[i]))) {
                int digit = s[i] - '0';
                if (!dotSeen) {
                    if (whole > DBL_MAX / 10.0) return false;
                    whole = whole * 10 + digit;
                } else {
                    if (factor < DBL_MIN * 10.0) break;
                    frac += digit * factor;
                    factor *= 0.1;
                }
            } else if (s[i] == '.') {
                if (dotSeen) return false;
                dotSeen = true;
            } else return false;
        }
        whole = (s[0] != '-') ? (whole + frac) : -(whole + frac);
        if (!isfinite(whole)) return false;
        result = whole;
        return true;
    }

    // Function to validate input (only integer)
    static bool isInteger(const string& s, int& result) {
        if (s.empty()) return false;
        string::size_type i = (s[0] == '+' || s[0] == '-') ? 1u : 0u;
        if (i == s.size()) return false;
        if (s.size() - i > 1u && s[i] == '0') return false;
        int temp = 0;
        for (; i < s.size(); i++) {
            if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
            int digit = s[i] - '0';
            if (s[0] != '-') {
                if (temp > INT_MAX / 10) return false;
                if (temp == INT_MAX / 10 && digit > 7) return false;
                temp = temp * 10 + digit;
            } else {
                if (temp < INT_MIN / 10) return false;
                if (temp == INT_MIN / 10 && digit > 8) return false;
                temp = temp * 10 - digit;
            }
        }
        result = temp;
        return true;
    }

    // Function to validate and clean input
    static bool cleanString(string& s) {
        if (s.empty()) return false;
        string::size_type i = 0;
        const string::size_type n = s.size();
        while (i < n && isspace(static_cast<unsigned char>(s[i]))) i++;
        if (i == n) return false;
        string temp;
        temp.reserve(n - i);
        bool inWhitespace = false;
        while (i < n) {
            unsigned char c = static_cast<unsigned char>(s[i]);
            if (!isprint(c) && !isspace(c)) return false;
            if (isspace(c)) {
                if (!inWhitespace) inWhitespace = true;
            } else {
                if (inWhitespace) temp.push_back(' ');
                inWhitespace = false;
                temp.push_back(c);
            }
            i++;
        }
        s = move(temp);
        return true;
    }

};

// class baseList {}; // FFVD: Abstract class for implementation of different types of linked lists

class List {
    // Data structure implementation
    // Performs single-list operations

    private:

    struct node {
        double info; // FFVD: Generic templates
        node* link;
        // dnode* prevlink; // FFVD: For doubly list class
    };

    string name;
    int n; // Number of nodes

    // Head: Pointer to first node --- Tail: Pointer to last node
    node *head = nullptr, *tail = nullptr, *newNode = nullptr;
    bool isNewNodeActive = false, isSorted = true;

    // Temporary containers
    string input;
    double value;

    // Delete copy constructor and assignment
    // Copy through System::listDuplicator()
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    bool userInitialization() {
        // Gets called by List constructor
        int targetN;
        cout << "How many nodes do you want this list to have?:\n";
        while (true) {
            fInput::getline(input);
            if (fInput::isInteger(input, targetN) && targetN > 0) {
                if (targetN > 88) { // Adjust according to free time
                    cout << "Really?: (y/n)\n";
                    while (true) {
                        fInput::getline(input);
                        if (input == "y") {
                            cout << "Ok good luck.\n";
                            break;
                        } else if (input == "n") { // FFVD
                            cout << "No going back now.\n";
                            break;
                        }
                        cout << "Invalid input. Enter y or n:\n";
                    }
                    break;
                } else {
                    break;
                }
            }
            cout << "Invalid input. Enter a valid positive integer:\n";
        }

        // Creating initial node and tail node
        cout << "Enter value for node 1:\n";
        while (true) {
            fInput::getline(input);
            if (fInput::isNumber(input, value)) break;
            cout << "Invalid input. Enter a valid number:\n";
        }
        if (!createNode(false)) return false;
        head = tail = newNode;
        newNode = nullptr;
        isNewNodeActive = false;
        n++;

        // Creating remaining nodes
        for (int i = 1; i < targetN; i++) {
            cout << "Enter value for node " << i + 1 << ":\n";
            while (true) {
                fInput::getline(input);
                if (fInput::isNumber(input, value)) break;
                cout << "Invalid input. Enter a valid number:\n";
            }
            if (!createNode(false)) return false;
            if (isSorted) isSorted = (tail->info <= newNode->info);
            tail->link = newNode;
            tail = tail->link;
            newNode = nullptr;
            isNewNodeActive = false;
            n++;
        }
        if (n != targetN) return false; // Defensive
        cout << "List \"" << name << "\" created.\n";
        return true;
    }

    bool createNode(const bool& userCreation = true) {
        // Single private method for node creation
        if (n == INT_MAX) {
            cout << "List can't have more nodes.\n";
            return false;
        }
        if (userCreation) {
            cout << "Enter value for new node:\n";
            while (true) {
                fInput::getline(input);
                if (fInput::isNumber(input, value)) break;
                cout << "Invalid input. Enter a valid number:\n";
            }
        }
        if (newNode != nullptr) { // Defensive // if (isNewNodeActive)
            delete newNode;
            newNode = nullptr;
            isNewNodeActive = false;
            cout << "Pending node discarded.\n";
        }
        try {
            newNode = new node{value, nullptr};
        } catch (const fatal_input_error&) {
            throw;
        } catch (const bad_alloc& e) {
            cout << "Memory allocation failed. Can't create node.\n";
            return false;
        } catch (...) {
            cout << "Error. Can't create node.\n";
            return false;
        }
        isNewNodeActive = true;
        return true;
    }

    void deleteAllNodes() {
        // Also, to delete nodes in case of failures
        while (head != nullptr) { // while (head)
            node* next = head->link;
            delete head;
            head = next;
        }
        tail = nullptr;
        if (newNode != nullptr) {
            delete newNode;
            newNode = nullptr;
            isNewNodeActive = false;
        }
        n = 0;
        if (!isSorted) isSorted = true;
    }

    public:

    List(string nameInput, bool mergeOrDuplicate = false) : name(nameInput), n(0) {
        try {
            if (!mergeOrDuplicate) {
                cout << "Do you like to populate the list?: (y/n)\n"; // FFVD: Load from file
                while (true) {
                    fInput::getline(input);
                    if (input == "y" || input == "n") break;
                    cout << "Invalid input. Enter y or n:\n";
                }
                if (input == "y") {
                    if (!userInitialization()) throw runtime_error("User initialization failed.");
                } else if (input == "n") { // Defensive
                    cout << "Empty List \"" << name << "\" created.\n";
                }
            }
        } catch (...) { // Mainly fatal_input_error and runtime_error
            deleteAllNodes();
            throw;
        }
    }

    ~List() {
        deleteAllNodes();
    }

    string getName(const bool& showMessage = true) const {
        if (showMessage) cout << "This list's name is \"" << name << "\".\n";
        return name;
    }

    void changeName(const string& newName) {
        // Called by Operator::changeListName()
        name = newName;
    }

    bool isDoubly(const bool& showMessage = true) const {
        // FFVD: Change from bool for more list types
        if (showMessage) cout << "This is a one-way (singly) linked list.\n";
        return false;
    }

    bool getSortedStatus(const bool& showMessage = true) const {
        if (showMessage) {
            if (isSorted) {
                cout << "This list is sorted.\n";
            } else {
                cout << "This list is not sorted.\n";
            }
        }
        return isSorted;
    }

    void printList() const {
        // Traverse and print list
        cout << "\nVisualization of \"" << name << "\":\n" << endl;
        int enter = 1;
        for (const node* ptr = head; ptr != nullptr; ptr = ptr->link) {
            if (enter % 10 != 0) { // Change 10 according to monitor width
                cout << ptr->info << " -> " << flush;
            } else {
                cout << ptr->info << " ->" << endl;
            }
            enter++;
        }
        cout << "Null\n" << endl;
    }

    void printNodes() const {
        cout << "\nNodes' details of \"" << name << "\":\n\n";
        int i = 1;
        for (const node* ptr = head; ptr != nullptr; ptr = ptr->link) {
            cout << "Node " << i << " --> Address: " << ptr << " --> Value: " << ptr->info << endl;
            i++;
        }
        cout << "\n";
    }

    int countList(const bool& showMessage = true) const {
        if (showMessage) {
            if (n != 1) { // Grammar
                cout << "List \"" << name << "\" has " << n << " nodes.\n";
            } else {
                cout << "List \"" << name << "\" has 1 node.\n";
            }
        }
        return n;
    }

    int searchList() {
        // Searches list for a value and returns number of hits
        if (head == nullptr) {
            cout << "List is empty\n";
            return 0;
        }
        cout << "Enter the value you're searching for:\n";
        while (true) {
            fInput::getline(input);
            if (fInput::isNumber(input, value)) break;
            cout << "Invalid input. Enter a valid number:\n";
        }

        cout << "Starting search..." << endl;
        int found = 0, loc = 1;
        if (!isSorted) {
            for (const node* ptr = head; ptr != nullptr; ptr = ptr->link) {
                if (ptr->info == value) {
                    cout << "Found at address " << ptr << " as node " << loc << "." << endl;
                    found++;
                }
                loc++;
            }
        } else {
            const node* ptr = head;
            while (ptr->link != nullptr && ptr->info < value) {
                ptr = ptr->link;
                loc++;
            }
            while (ptr != nullptr && ptr->info == value) {
                cout << "Found at address " << ptr << " as node " << loc << "." << endl; // Shows address to demonstrate DS
                found++;
                ptr = ptr->link;
                loc++;
            }
        }

        if (found != 0) {
            return found;
        } else {
            cout << "Value not found.\n";
            return 0;
        }
    }

    void sortList(const bool& merge = false) {
        // Advanced Bubble Sort, optimized for improved best-case and average-case performance
        // Chose Bubble Sort also because of its simple linked list implementation, for academic purposes
        // FFVD: Implement Merge Sort in addition to Bubble Sort, with optional optimizations (iterative, natural, in-place, ...)
        // FFVD: Intelligent sort: Check for (nearly/completely) (reverse sorted/sorted) lists and act accordingly
        if (!isSorted) {
            if (!merge) cout << "Starting sort..." << endl;
            int swapIndex = n - 1;
            bool swapped, swappedInner;
            node *temp, *tempPrev;
            for (int i = 0; i < n - 1; i++) {
                if (n - 1 - i > swapIndex) continue;
                swapped = false;
                temp = tempPrev = head;
                for (int j = 0; j < n - 1 - i; j++) {
                    swappedInner = false;
                    if (temp->info > temp->link->info) {
                        if (j != 0) {
                            tempPrev->link = tempPrev->link->link;
                            temp->link = temp->link->link;
                            tempPrev->link->link = temp;
                        } else {
                            head = head->link;
                            temp->link = temp->link->link;
                            head->link = temp;
                        }
                        if (i == 0 && j == n - 2) tail = tail->link;
                        swapIndex = j;
                        swapped = swappedInner = true;
                    }
                    if (!swappedInner) temp = temp->link;
                    tempPrev = (j != 0) ? tempPrev->link : head;
                }
                if (!swapped) break;
            }
            isSorted = true;
            if (!merge) cout << "List got sorted.\n";
        } else {
            if (!merge) cout << "List is already sorted.\n";
        }
    }

    void insertAtLocation() {
        // FFVD: Implement insert after a node using its memory address
        if (!createNode()) return;
        printList();
        int locIndex;
        cout << "Enter the node number, after which you wish to insert new node (0 for beginning or empty list):\n";
        while (true) {
            fInput::getline(input);
            if (fInput::isInteger(input, locIndex) && locIndex >= 0 && locIndex <= n) break;
            cout << "Invalid input. Enter a valid positive integer or 0:\n";
        }
        // Logic
        node* loc = head;
        if (head != nullptr) {
            if (locIndex != 0) { // Insert at middle or end
                for (int i = 1; i < locIndex; i++) loc = loc->link;
                newNode->link = loc->link;
                loc->link = newNode;
                if (locIndex == n) tail = tail->link;
                cout << "Node inserted after node " << locIndex << ".\n";
            } else {
                newNode->link = head;
                loc = head = newNode;
                cout << "Node inserted at beginning.\n";
            }
        } else {
            head = tail = newNode;
            cout << "Node inserted at empty list.\n";
        }
        newNode = nullptr;
        isNewNodeActive = false;
        n++;
        // Logic to maintain sorted status
        if (isSorted) {
            if (locIndex != 0) {
                isSorted = ((loc->info <= loc->link->info) && (loc->link->link == nullptr || loc->link->info <= loc->link->link->info));
            } else {
                isSorted = (n == 1 || loc->info <= loc->link->info);
            }
        }
    }

    void insertAtBeginning() {
        if (!createNode()) return;
        if (head != nullptr) {
            newNode->link = head;
            head = newNode;
        } else {
            head = tail = newNode;
        }
        newNode = nullptr;
        isNewNodeActive = false;
        n++;
        if (isSorted) isSorted = (n == 1 || head->info <= head->link->info);
        cout << "Node inserted at beginning.\n";
    }

    bool insertAtEnd(const bool& nodeAppend = false, const double& appendValue = 0.0) {
        // Also, receives nodes from List::nodeSender() of other lists
        if (!nodeAppend) {
            if (!createNode()) return false;
        } else {
            value = appendValue;
            if (!createNode(false)) return false;
        }
        double oldTailValue;
        if (head != nullptr) {
            oldTailValue = tail->info;
            tail->link = newNode;
            tail = newNode;
        } else {
            head = tail = newNode;
        }
        newNode = nullptr;
        isNewNodeActive = false;
        n++;
        if (isSorted) isSorted = (n == 1 || oldTailValue <= tail->info);
        if (!nodeAppend) cout << "Node inserted at end.\n";
        return true;
    }

    void insertAtSortedList() {
        // Stable insert
        if (isSorted) {
            if (!createNode()) return;
            if (head != nullptr) {
                if (newNode->info >= head->info) { // Middle or end insertion
                    node* ptr = head;
                    while (ptr->link != nullptr && ptr->link->info <= newNode->info) ptr = ptr->link;
                    newNode->link = ptr->link;
                    if (ptr->link == nullptr) tail = newNode;
                    ptr->link = newNode;
                } else { // Insert at beginning
                    newNode->link = head;
                    head = newNode;
                }
            } else { // Insert at empty list
                head = tail = newNode;
            }
            newNode = nullptr;
            isNewNodeActive = false;
            n++;
            cout << "Node inserted at sorted list.\n";
        } else {
            cout << "List is not sorted. Sort the list first.\n";
        }
    }

    void updateNode() {
        // Update node value
        if (head == nullptr) {
            cout << "List is empty. Populate it first\n";
            return;
        }
        printList();
        int locIndex;
        cout << "Enter the node number to change its value:\n";
        while (true) {
            fInput::getline(input);
            if (fInput::isInteger(input, locIndex) && locIndex >= 1 && locIndex <= n) break;
            cout << "Invalid input. Enter a valid positive integer:\n";
        }
        cout << "Enter new value:\n";
        while (true) {
            fInput::getline(input);
            if (fInput::isNumber(input, value)) break;
            cout << "Invalid input. Enter a valid number:\n";
        }
        // Logic
        node* loc = head;
        double prevValue;
        for (int i = 1; i < locIndex; i++) {
            if (i == locIndex - 1) prevValue = loc->info;
            loc = loc->link;
        }
        loc->info = value;
        if (isSorted) {
            if (locIndex != 1) {
                isSorted = ((prevValue <= loc->info) && (loc->link == nullptr || loc->info <= loc->link->info));
            } else {
                isSorted = (n == 1 || loc->info <= loc->link->info);
            }
        }
        cout << "Value of node " << locIndex << " changed to " << value << ".\n";
    }

    void deleteNodeAtLocation(const bool& merge = false, const int& deleteIndex = 0) {
        // Also, gets called by List::nodeSender() to delete appended nodes in case of node creation failure in System::listMerger() and System::listDuplicator()
        if (head == nullptr) {
            if (!merge) cout << "No nodes to delete.\n";
            return;
        }
        int locIndex;
        if (!merge) {
            printList();
            cout << "Enter node number to delete:\n";
            while (true) {
                fInput::getline(input);
                if (fInput::isInteger(input, locIndex) && locIndex > 0 && locIndex <= n) break;
                cout << "Invalid input. Enter a valid positive integer:\n";
            }
        } else {
            locIndex = deleteIndex;
        }
        
        node* ptr = head; // Pointer to the node before to-be-deleted node
        node* deleter = nullptr; // To free up memory of deleted node
        bool anomaly = false; // To maintain sorted status
        if (locIndex == 1) {
            deleter = head;
            ptr = head = head->link;
            if (head == nullptr) tail = nullptr;
            if (!isSorted) {
                while (ptr != nullptr && ptr->link != nullptr) {
                    if (!anomaly) anomaly = (ptr->info > ptr->link->info);
                    else break;
                    ptr = ptr->link;
                }
            }
        } else {
            if (!isSorted && locIndex != 2) anomaly = (ptr->info > ptr->link->info);
            for (int i = 2; i < locIndex; i++) {
                ptr = ptr->link;
                if (!isSorted && !anomaly && i != locIndex - 1) anomaly = (ptr->info > ptr->link->info);
            }
            deleter = ptr->link;
            ptr->link = ptr->link->link;
            if (ptr->link == nullptr) tail = ptr;
            if (head == tail) anomaly = false; // Set for dalete at n == 2
            if (!isSorted) {
                while (ptr->link != nullptr) {
                    if (!anomaly) anomaly = (ptr->info > ptr->link->info);
                    else break;
                    ptr = ptr->link;
                }
            }
        }
        delete deleter;
        deleter = nullptr; // Good Practice (GP)
        n--;
        if (!isSorted) isSorted = (!anomaly);
        if (!merge) cout << "Node deleted.\n";
    }

    void deleteNodesWithValue() {
        if (head == nullptr) {
            cout << "No nodes to delete.\n";
            return;
        }
        cout << "Enter value to delete (all nodes with this value will be deleted):\n";
        while (true) {
            fInput::getline(input);
            if (fInput::isNumber(input, value)) break;
            cout << "Invalid input. Enter a valid number:\n";
        }

        int deleteCount = 0;
        node *ptr = head, *deleter = nullptr; // Same as in List::deleteNodeAtLocation()
        while (head != nullptr && head->info == value) {
            deleter = head;
            ptr = head = head->link;
            delete deleter;
            n--;
            deleteCount++;
        }
        if (head == nullptr) {
            tail = deleter = nullptr;
            if (!isSorted) isSorted = true;
            cout << deleteCount << " nodes with value " << value << " deleted.\n";
            return;
        }
        bool anomaly = false;
        while (ptr->link != nullptr) {
            if (ptr->link->info == value) {
                deleter = ptr->link;
                ptr->link = ptr->link->link;
                if (ptr->link == nullptr) tail = ptr;
                delete deleter;
                n--;
                deleteCount++;
            } else {
                if (!isSorted && !anomaly) anomaly = (ptr->info > ptr->link->info);
                ptr = ptr->link;
            }
        }
        deleter = nullptr;
        if (!isSorted) isSorted = (!anomaly);
        cout << deleteCount << " nodes with value " << value << " deleted.\n";
    }

    bool nodeSender(List& target) const {
        // Sends nodes to new lists, used by System::listMerger() and System::listDuplicator()
        int sentN = 0;
        for (const node* current = head; current != nullptr; current = current->link) {
            if (target.insertAtEnd(true, current->info)) {
                sentN++;
            } else { // Rollback in case of failure
                int targetN = target.countList(false);
                for (int i = 0; i < sentN; i++) target.deleteNodeAtLocation(true, targetN - sentN + 1);
                return false;
            }
        }
        return true;
    }

};

class System {
    // Manages List objects lifecycle (creation, deletion and storage)
    // Performs multi-list operations
    // Passes lists to Operator, one list at a time

    private:

    // Database
    map<string, List*> vault; // FFVD: Implement persistant storage

    List* currentList = nullptr;
    List* currentListSecond = nullptr;
    
    string input;

    System() {}

    System(const System&) = delete;
    System& operator=(const System&) = delete;

    List* selectList() {
        // Selects a list to operate on
        if (vault.empty()) {
            cout << "No lists available. Create a list first.\n";
            return nullptr;
        }
        printLists();
        map<string, List*>::iterator it; // Iterator of map, for vault
        cout << "Enter list name to select:\n";
        while(true) {
            fInput::getline(input);
            if (!fInput::cleanString(input)) {
                cout << "Invalid input. Enter an existing list name:\n";
                continue;
            }
            it = vault.find(input); // Searches keys for input, returns .end() if not found
            if (it != vault.end()) break;
            cout << "Invalid input. Enter an existing list name:\n";
        }
        currentList = it->second; // first: key(string) --- second: value(List*)
        cout << "List \"" << it->first << "\" selected.\n";
        return currentList;
    }

    void selectListSecond() {
        // For System::listMerger()
        printLists();
        map<string, List*>::iterator it;
        cout << "Enter another list name to select:\n";
        while(true) {
            fInput::getline(input);
            if (!fInput::cleanString(input)) {
                cout << "Invalid input. Enter an existing list name:\n";
                continue;
            }
            it = vault.find(input);
            if (it != vault.end() && currentList != it->second) {
                break;
            } else if (it == vault.end()) {
                cout << "Invalid input. Enter an existing list name:\n";
            } else {
                cout << "This list is already selected as first list. Select another list:\n";
            }
        }
        currentListSecond = it->second;
        cout << "List \"" << it->first << "\" selected.\n";
    }

    void badAlloc(const bool& deleteList = false) {
        // Gets called in case of bad or no memory allocation by System::listMerger() and System::listDuplicator()
        if (deleteList) listCreator(0, true, input);
        cout << "Operation failed.\n";
    }

    public:

    static System& getInstance() { // Meyer's singleton
        static System instance;
        return instance;
    }

    ~System() {
        // The last object to get deleted
        cout << "\n\tSystem deletion initiated.\n\t==========================\n";
        // Clean up all lists in vault
        for (auto& pair : vault) delete pair.second; // List objects' destructors run
    }

    void about() {
        cout<< "\n"
            << "\t========================================================\n"
            << "\t\t    Mega Linked List Manager v1.4.1\n"
            << "\t\t  Copyright (C) 2026 M. Reza Saberi J.\n"
            << "\tThis application is free software, licensed under GPLv3.\n"
            << "\t       GitLab, Codeberg and GitHub: RezaFrequency\n"
            << "\t\t    Email: m.reza.saberi.j@gmail.com\n"
            << "\t========================================================\n";
    }

    bool nameAvailablity(const string& newName) {
        // Called by Operator::changeListName()
        return (vault.find(newName) == vault.end());
    }

    void updateListName(const string& oldName, const string& newName) {
        // Called by Operator::changeListName()
        auto it = vault.find(oldName);
        List* list = it->second;
        vault.erase(it);
        vault[newName] = list;
    }

    void printLists() {
        if (vault.empty()) {
            cout << "No lists available.\n";
            return;
        }
        cout << "\nAvailable Lists:\n";
        for (const auto& pair : vault) cout << "\t\"" << pair.first << "\"\n";
        cout << endl;
    }

    bool listCreator(const int& mode, const bool& mergeOrDuplicate = false, const string& list = "") {
        // Single method to create and delete lists and to manage vault

        // 1: Create list --- 0: Delete list
        if (mode == 1) {

            cout << "Enter name of new list:\n";
            while (true) {
                fInput::getline(input);
                if (fInput::cleanString(input) && vault.find(input) == vault.end()) break;
                if (vault.find(input) != vault.end()) {
                    cout << "List \"" << input << "\" already exists. Enter another name:\n";
                } else if (!fInput::cleanString(input)) {
                    cout << "Invalid input. Enter another name:\n";
                }
            }
            List* newList = nullptr;
            try {
                newList = new List(input, mergeOrDuplicate);
            } catch (const fatal_input_error&) {
                throw;
            } catch (const bad_alloc& e) {
                cout << "Memory allocation failed. Can't create list.\n";
                return false;
            } catch (const runtime_error& e) {
                cout << e.what() << " Can't create list.\n";
                return false;
            } catch (...) {
                cout << "Error. Can't create list.\n";
                return false;
            }
            vault[input] = newList;
            newList = nullptr;

        } else if (mode == 0 && !mergeOrDuplicate) {

            if (vault.empty()) {
                cout << "No lists to delete.\n";
                return true;
            }
            printLists();
            fInput::getline(input, "Enter list name to delete:\n"); // Not forcing an existing name
            fInput::cleanString(input);
            auto it = vault.find(input);
            if (it != vault.end()) {
                if (currentList == it->second) currentList = nullptr;
                if (currentListSecond == it->second) currentListSecond = nullptr;
                delete it->second;
                vault.erase(it);
                cout << "List \"" << input << "\" deleted.\n";
            } else {
                cout << "List \"" << input << "\" not found.\n";
            }

        } else if (mode == 0 && mergeOrDuplicate) {

            auto it = vault.find(list);
            if (currentList == it->second) currentList = nullptr;
            if (currentListSecond == it->second) currentListSecond = nullptr;
            delete it->second;
            vault.erase(it);
            
        }
        return true;
    }

    List* listOperator() {
        // To encapsulate System::selectList() and seperate concerns
        // Sends a list to Operator::listMenu() to perform operations on a single List object
        return selectList();
    }

    void listMerger() {
        // Merges 2 lists in different styles
        if (vault.size() < 2) {
            cout << "Need at least 2 lists for merge operation.\n";
            return;
        }
        selectList();
        selectListSecond();
        cout<< "\nHow do you want to merge?\n\n"
            << "\t1. Merge to new list (\"" << currentList->getName(false) << "\" nodes first)\n"
            << "\t2. Merge to new list (\"" << currentListSecond->getName(false) << "\" nodes first)\n"
            << "\t3. Merge to new list and sort\n"
            << "\t4. Merge to \"" << currentList->getName(false) << "\" and delete \"" << currentListSecond->getName(false) << "\"\n"
            << "\t5. Merge to \"" << currentListSecond->getName(false) << "\" and delete \"" << currentList->getName(false) << "\"\n\n"
            << "Enter corresponding number:\n";
        int menuNumber;
        while (true) {
            fInput::getline(input);
            if (fInput::isInteger(input, menuNumber) && menuNumber >= 1 && menuNumber <= 5) break;
            cout << "Enter a valid number:\n";
        }

        cout << "Starting merge..." << endl;
        if (menuNumber >= 1 && menuNumber <= 3) { // Merge to new list
            if (!listCreator(1, true)) { badAlloc(); return; }
            auto it = vault.find(input);
            // Concatenation
            if (menuNumber != 2) {
                if (!currentList->nodeSender(*it->second)) { badAlloc(true); return; }
                if (!currentListSecond->nodeSender(*it->second)) { badAlloc(true); return; }
            } else {
                if (!currentListSecond->nodeSender(*it->second)) { badAlloc(true); return; }
                if (!currentList->nodeSender(*it->second)) { badAlloc(true); return; }
            }
            // Sort for mode 3
            if (menuNumber == 3) it->second->sortList(true);
            cout << "Merged list \"" << it->first << "\" created from lists \"" << currentList->getName(false) << "\" and \"" << currentListSecond->getName(false) << "\".\n";

            cout << "Delete original lists?: (y/n)\n";
            while (true) {
                fInput::getline(input);
                if (input == "y" || input == "n") break;
                cout << "Invalid input. Enter y or n:\n";
            }
            if (input == "y") {
                listCreator(0, true, currentList->getName(false));
                listCreator(0, true, currentListSecond->getName(false));
                cout << "Original lists deleted.\n";
            }
        } else { // Merge to existing list
            if (menuNumber == 4) {
                if (!currentListSecond->nodeSender(*currentList)) { badAlloc(); return; }
                listCreator(0, true, currentListSecond->getName(false));
                cout << "Merged both lists to \"" << currentList->getName(false) << "\".\n";
            } else {
                if (!currentList->nodeSender(*currentListSecond)) { badAlloc(); return; }
                listCreator(0, true, currentList->getName(false));
                cout << "Merged both lists to \"" << currentListSecond->getName(false) << "\".\n";
            }
        }
    }

    void listDuplicator() {
        if (vault.empty()) {
            cout << "No lists to duplicate.\n";
            return;
        }
        selectList();
        if (!listCreator(1, true)) { badAlloc(); return; }
        auto it = vault.find(input);
        if (!currentList->nodeSender(*it->second)) { badAlloc(true); return; }
        cout << "\"" << it->first << "\" created as duplicate of \"" << currentList->getName(false) << "\".\n";
    }
    
};

class Operator {
    // Manages application lifetime
    // Displays menus and calls corresponding System and List operations
    // Manages lists name changes

    private:

    System& system;

    string input;
    int menuNumber;

    Operator() : system(System::getInstance()) { // Creates System object while creating Operator object
        cout << "\n\n\t=== Mega Linked List Manager ===\n\t  === By M. Reza Saberi J. ===\n\n\t\t    Welcome\n";
    }

    Operator(const Operator&) = delete;
    Operator& operator=(const Operator&) = delete;

    void listMenu(List& list) {
        // Operates actions on objects of List
        bool op = true;
        while (op) {
            cout<< "\n\t\t== Modify and View \"" << list.getName(false) << "\" ==\n\nWhat do you wish to do?\n\n"
                << "\t 1. View list name\n"
                << "\t 2. View list type\n"
                << "\t 3. View sorted status\n"
                << "\t 4. View list\n"
                << "\t 5. View nodes\n"
                << "\t 6. View node count\n"
                << "\t 7. Change list name\n"
                << "\t 8. Search list\n"
                << "\t 9. Sort list\n"
                << "\t10. Insert node at location\n"
                << "\t11. Insert node at beginning\n"
                << "\t12. Insert node at end\n"
                << "\t13. Insert node at sorted list\n"
                << "\t14. Update node value\n"
                << "\t15. Delete node at location\n"
                << "\t16. Delete nodes with value\n"
                << "\t 0. Go Back\n\n"
                << "Enter corresponding number:\n";
            while (true) {
                fInput::getline(input);
                if (fInput::isInteger(input, menuNumber) && menuNumber >= 0 && menuNumber <= 16) break;
                cout << "Enter a valid number:\n";
            }
            switch (menuNumber) {
                // Varius operations on lists // Self-explanatory names
                case 1: list.getName(); break;
                case 2: list.isDoubly(); break;
                case 3: list.getSortedStatus(); break;
                case 4: list.printList(); break;
                case 5: list.printNodes(); break;
                case 6: list.countList(); break;
                case 7: changeListName(list); break;
                case 8: list.searchList(); break;
                case 9: list.sortList(); break;
                case 10: list.insertAtLocation(); break;
                case 11: list.insertAtBeginning(); break;
                case 12: list.insertAtEnd(); break;
                case 13: list.insertAtSortedList(); break;
                case 14: list.updateNode(); break;
                case 15: list.deleteNodeAtLocation(); break;
                case 16: list.deleteNodesWithValue(); break;
                case 0: // Fallthrough
                default: op = false; break; // GP
            }
        }
    }

    void changeListName(List& list) {
        // Changes a list name and updates vault
        // FFVD Overkill: Implement Observer pattern
        string oldName = list.getName(false);
        cout << "What name do you want to change the current name to?:\n";
        while (true) {
            fInput::getline(input);
            if (fInput::cleanString(input) && system.nameAvailablity(input)) break;
            if (fInput::cleanString(input)) {
                if (oldName != input) {
                    cout << "Name already exists. ";
                } else {
                    cout << "This is the current name. ";
                }
            } else {
                cout << "Invalid input. ";
            }
            cout << "Enter another name:\n";
        }
        list.changeName(input);
        system.updateListName(oldName, input);
        cout << "Name changed to \"" << input << "\".\n";
    }
    
    public:
    
    static Operator& getInstance() {
        static Operator instance;
        return instance;
    }
    
    ~Operator() {}

    void mainMenu() {
        bool op = true;
        while (op) {
            cout<< "\n\t\t== Main Menu ==\n\nWhat do you wish to do?\n\n"
                << "\t1. Create a List\n"
                << "\t2. View current lists\n"
                << "\t3. Modify and view a list\n"
                << "\t4. Merge 2 lists\n"
                << "\t5. Duplicate a list\n"
                << "\t6. Delete a list\n"
                << "\t9. About\n"
                << "\t0. Exit application\n\n"
                << "Enter corresponding number:\n";
            while (true) {
                fInput::getline(input);
                if (fInput::isInteger(input, menuNumber) && ((menuNumber >= 0 && menuNumber <= 6) || menuNumber == 9)) break;
                cout << "Enter a valid number:\n";
            }
            switch (menuNumber) {
                case 1: system.listCreator(1); break;
                case 2: system.printLists(); break;
                case 3: {
                    List* selectedList = system.listOperator(); // Not as if condition because C++11
                    if (selectedList) listMenu(*selectedList);
                    break;
                }
                case 4: system.listMerger(); break;
                case 5: system.listDuplicator(); break;
                case 6: system.listCreator(0); break;
                case 9: system.about(); break;
                case 0: // Avoiding [[fallthrough]];, codebase is on C++11 // Fallthrough
                default: op = false; break;
            }
        }
        cout << "\n\tGoodbye. See you soon.\n";
    }
    
};

int main() {

    // FFVD Hardcore: Multithreading

    try {
        // Start program using Meyer's singleton
        Operator::getInstance().mainMenu();
    } catch (const fatal_input_error& e) {
        cout << e.what() << endl;
        return -1;
    } catch (const exception& e) {
        cout << "Couldn't start program due to error: " << e.what() << "\n";
        return -1;
    }

    return 0;
}