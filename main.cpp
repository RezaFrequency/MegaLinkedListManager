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
*   Functions and variables names, and cout commands are self-explanatory, so I'm not providing further comments.
*   Also, I'm providing minimum duplicate comments on similar things. All to reduce clutter.
*   This code is on C++17.
*   Standard library functions usage (e.g. stoi) is minimal to none. It's replaced by fInput class, also for academic purposes.
*   Minimal use of temporary containers. Watch their flow.
*/

// v1.7.1

#include <iostream>
#include <iomanip>
#include <fstream>
#include <filesystem>
#include <string>
#include <map>
#include <limits>
#include <cmath>
#include <cctype>
#include <utility>
#include <exception>
using namespace std;

class input_error : public exception {};
class initializer_error : public exception {};

// Manages input acquisition, safety, validation, and sanitization.
class fInput {

    public:

    // std::getline with failure management
    static void getline(string& s) {
        if (!std::getline(cin, s)) throw input_error();
    }

    // Validates input (integer or floating-point)
    static bool isNumber(const string& s, double& result) {
        if (s.empty()) return false;
        string::size_type i = (s[0] == '+' || s[0] == '-') ? 1 : 0;
        if (i == s.size() || s.back() == '.' || s[i] == '.') return false;
        if (s[i] == '0' && s.size() - i > 1 && s[i+1] != '.') return false;
        double whole = 0, frac = 0, factor = 0.1;
        bool dotSeen = false;
        for (; i < s.size(); i++) {
            if (isdigit(static_cast<unsigned char>(s[i]))) {
                int digit = s[i] - '0';
                if (!dotSeen) {
                    if (whole > numeric_limits<double>::max() / 10) return false;
                    whole = whole * 10 + digit;
                } else {
                    if (factor < numeric_limits<double>::min() * 10) break;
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

    // Validates input (only unsigned integer)
    static bool isUInteger(const string& s, unsigned int& result) {
        if (s.empty()) return false;
        if (s.size() > 1 && s[0] == '0') return false;
        unsigned int temp = 0;
        for (string::size_type i = 0; i < s.size(); i++) {
            if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
            unsigned int digit = s[i] - '0';
            if (temp > (numeric_limits<unsigned int>::max() - digit) / 10) return false;
            temp = temp * 10 + digit;
        }
        result = temp;
        return true;
    }

    // Validates and cleans input
    static bool cleanString(string& s) {
        if (s.empty()) return false;
        const string::size_type n = s.size();
        string::size_type i = 0;
        while (i < n && isspace(static_cast<unsigned char>(s[i]))) i++;
        if (i == n) return false;
        string temp;
        temp.reserve(n - i);
        bool inWhitespace = false;
        for (; i < n; i++) {
            unsigned char c = static_cast<unsigned char>(s[i]);
            if (!isspace(c)) {
                if (!isprint(c)) return false;
                if (inWhitespace) temp.push_back(' ');
                inWhitespace = false;
                temp.push_back(c);
            } else inWhitespace = true;
        }
        s = move(temp);
        return true;
    }

    // Gets clean name from user
    static string getCleanName(const string& prompt = "") {
        if (!prompt.empty()) cout << prompt;
        string input;
        get_name:
        while (true) {
            getline(input);
            if (cleanString(input)) break;
            cout << "Invalid input. Enter another name:\n";
        }
        if (string::size_type commaP = input.find(','); commaP != string::npos) {
            cout << "List name can't contain comma. Enter another name:\n";
            goto get_name;
        }
        return input;
    }

    // Gets y or n from user
    static string getYesNo(const string& prompt = "") {
        if (!prompt.empty()) cout << prompt;
        string input;
        while (true) {
            getline(input);
            if (input == "y" || input == "n") break;
            cout << "Invalid input. Enter y or n:\n";
        }
        return input;
    }

    // Gets value from user
    static double getValue(const string& prompt = "") {
        if (!prompt.empty()) cout << prompt;
        string input;
        double number;
        while (true) {
            getline(input);
            if (isNumber(input, number)) break;
            cout << "Invalid input. Enter a valid number:\n";
        }
        return number;
    }

    // Gets unsigned integer from user
    static unsigned int getUInt(bool allowZero, const string& prompt = "", const unsigned int& max = numeric_limits<unsigned int>::max()) {
        if (!prompt.empty()) cout << prompt;
        string input;
        unsigned int UInteger;
        while (true) {
            getline(input);
            if (isUInteger(input, UInteger) && UInteger >= !allowZero && UInteger <= max) break;
            cout << "Invalid input. Enter a valid positive integer" << (allowZero ? " or 0:\n" : ":\n");
        }
        return UInteger;
    }

    // Reads save file contents
    static bool getFileLine(istream& is, string& s) {
        if (!std::getline(is, s)) {
            if (is.eof()) return false;
            else throw input_error();
        }
        return true;
    }

};

// FFVD: Abstract class [class baseList {};] for implementation of different types of linked lists

// Linked list data structure implementation.
// Performs single-list operations.
class List {

    struct node {
        double info; // FFVD: Templated info
        node* link;
    };

    string name;
    node* head = nullptr; // Pointer to first node
    node* tail = nullptr; // Pointer to last node
    unsigned int nodesCount = 0;
    bool isSorted = true;

    // Temporary containers
    node* newNode = nullptr;
    double value;
    
    // Utilized by List constructor
    bool initializeList() {
        // Getting initial nodes count
        unsigned int targetNodesCount;
        get_target: targetNodesCount = fInput::getUInt(false, "How many nodes do you want this list to have?:\n");
        if (targetNodesCount > 22 && fInput::getYesNo("Are you sure you want to initialize " + to_string(targetNodesCount) + " nodes?: (y/n)\n") == "n") goto get_target;
        // Head node creation
        value = fInput::getValue("Enter value for node 1:\n");
        if (!createNode(true)) return false;
        head = tail = newNode;
        newNode = nullptr;
        nodesCount++;
        // Remaining nodes creation
        for (unsigned int i = 2; i <= targetNodesCount; i++) {
            value = fInput::getValue("Enter value for node " + to_string(i) + ":\n");
            if (!createNode(true)) return false;
            if (isSorted) isSorted = (tail->info <= newNode->info);
            tail = tail->link = newNode;
            newNode = nullptr;
            nodesCount++;
        }
        cout << "List \"" << name << "\" created.\n";
        return true;
    }

    // Single private node creator method
    bool createNode(bool systemCall = false, bool silent = false) {
        if (nodesCount == numeric_limits<unsigned int>::max()) {
            if (!silent) cout << "List can't have more nodes.\n";
            return false;
        }
        if (!systemCall) value = fInput::getValue("Enter value for new node:\n");
        try {
            newNode = new node{value, nullptr};
        } catch (const bad_alloc&) {
            if (!silent) cout << "Memory allocation failed. Can't create node.\n";
            return false;
        }
        return true;
    }

    // Copy through System::[listDuplicator(), nodeSender()]
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    public:

    List(string nameInput, bool systemCall = false) : name(nameInput) {
        if (systemCall) return;
        try {
            if (fInput::getYesNo("Do you want to initialize the list?: (y/n)\n") == "y") {
                if (!initializeList()) throw initializer_error();
            } else {
                cout << "Empty List \"" << name << "\" created.\n";
            }
        } catch (const exception&) { // Catches input_error and initializer_error
            resetList(true);
            throw;
        }
    }

    ~List() {
        resetList(true);
    }

    // Utilized by List constructor for initializer error recovery, List destructor and List::sendNodes()
    void resetList(bool systemCall = false) {
        if (!systemCall && fInput::getYesNo("Are you sure you want to reset list \"" + name + "\"?: (y/n)\n") == "n") {
            cout << "Resetting cancelled.\n";
            return;
        }
        while (head) {
            node* next = head->link;
            delete head;
            head = next;
        }
        delete newNode;
        newNode = tail = nullptr;
        nodesCount = 0;
        isSorted = true;
        if (!systemCall) cout << "List \"" << name << "\" got reset.\n";
    }

    string getName(bool showMessage = false) const {
        if (showMessage) cout << "This list's name is \"" << name << "\".\n";
        return name;
    }

    void printType() const {
        cout << "\"" << name << "\" is a one-way (singly) linked list.\n";
    }

    void printList() const {
        if (!head) {
            cout << "\nList \"" << name << "\" is empty.\n\n";
            return;
        }
        cout<< "\nVisualization of list \"" << name << "\":\n\n"
            << setprecision(numeric_limits<double>::digits10)
            << "[Node 1]: " << head->info << " --> " << flush;
        unsigned int i = 2;
        for (const node* ptr = head->link; ptr; ptr = ptr->link, i++) {
            cout << "[" << i << "]: " << ptr->info << " -->";
            (i % 6 != 0) ? cout << " " << flush : cout << endl;
        }
        cout << "Null\n" << endl;
    }

    void printNodes() const {
        if (!head) {
            cout << "List \"" << name << "\" is empty.\n";
            return;
        }
        cout<< "\nNodes' details of list \"" << name << "\":\n\n"
            << setprecision(numeric_limits<double>::digits10);
        unsigned int i = 1;
        for (const node* ptr = head; ptr; ptr = ptr->link, i++) {
            cout << "Node " << i << " --> Address: " << ptr << " --> Value: " << ptr->info << endl; // Shows address to demonstrate DS
        }
        cout << endl;
    }

    // Utilized by System::vaultSaver()
    void printStream(ostream& out) const {
        out << fixed << setprecision(numeric_limits<double>::max_digits10);
        for (const node* ptr = head; ptr; ptr = ptr->link) out << ',' << ptr->info;
    }

    unsigned int getNodesCount(bool showMessage = false) const {
        if (showMessage) {
            switch (nodesCount) {
                case 0: cout << "List \"" << name << "\" is empty.\n"; break;
                case 1: cout << "List \"" << name << "\" has 1 node.\n"; break;
                default:cout << "List \"" << name << "\" has " << nodesCount << " nodes.\n";
            }
        }
        return nodesCount;
    }

    double getSum(bool showMessage = false) const {
        if (showMessage && !head) {
            cout << "List \"" << name << "\" is empty.\n";
            return 0;
        }
        double sum = 0;
        for (const node* ptr = head; ptr; ptr = ptr->link) {
            sum += ptr->info;
            if (!std::isfinite(sum)) {
                if (showMessage) cout << "Couldn't calculate nodes sum.\n";
                return numeric_limits<double>::infinity();
            }
        }
        if (showMessage) cout << setprecision(numeric_limits<double>::digits10) << (nodesCount == 1 ? "The sole node's value" : "Sum of nodes' values") << " is " << sum << ".\n";
        return sum;
    }

    void printAverage() const {
        if (!head) {
            cout << "List \"" << name << "\" is empty.\n";
            return;
        }
        double sum = getSum();
        if (sum == numeric_limits<double>::infinity()) {
            cout << "Couldn't calculate nodes average.\n";
            return;
        }
        cout << setprecision(numeric_limits<double>::digits10) << (nodesCount == 1 ? "The sole node's value" : "Average of nodes' values") << " is " << sum / nodesCount << ".\n";
    }

    void printSortedStatus() const {
        cout << "List \"" << name << "\" is " << (isSorted ? "" : "not ") << "sorted.\n";
    }

    // Utilized by System::listNameChanger()
    void changeName(const string& newName) {
        name = newName;
    }

    void searchList() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        value = fInput::getValue("Enter the value you're searching for:\n");
        cout << "Starting search..." << endl;
        const node* ptr = head;
        unsigned int i = 1;
        bool found = false;
        auto printResult = [&]() {
            cout << "Value found at address " << ptr << " as node " << i << "." << endl;
            found = true;
        };
        if (isSorted) { // Leverages sorted status to optimize search
            for (; ptr->link && ptr->info < value; ptr = ptr->link, i++);
            for (; ptr && ptr->info == value; ptr = ptr->link, i++) printResult();
        } else {
            for (; ptr; ptr = ptr->link, i++) {
                if (ptr->info == value) printResult();
            }
        }
        if (!found) cout << "Value not found.\n";
    }

    // Advanced Bubble Sort, optimized for improved best-case and average-case performance.
    // Also, utilized by System::listMerger.
    // FFVD: Optimized bottom‑up Merge Sort or other O(nlogn) sort --- Intelligent sort
    void sortList(bool systemCall = false) {
        if (isSorted) {
            if (!systemCall) cout << "List is already sorted.\n";
            return;
        }
        if (!systemCall) {
            if (fInput::getYesNo("Are you sure you want to sort list \"" + name + "\"?: (y/n)\n") == "n") {
                cout << "Sorting cancelled.\n";
                return;
            }
            cout << "Starting sort..." << endl;
        }
        bool swappedInner;
        bool swapped; // Best and average-case optimizer
        unsigned int swapIndex = nodesCount - 1; // Average-case optimizer
        node *temp, *prev; // Helper pointers
        for (unsigned int i = 0; i < nodesCount - 1; i++) {
            if (nodesCount - 1 - i > swapIndex) continue;
            swapped = false;
            temp = prev = head;
            for (unsigned int j = 0; j < nodesCount - 1 - i; j++) {
                swappedInner = false;
                if (temp->info > temp->link->info) {
                    if (j != 0) {
                        prev->link = prev->link->link;
                        temp->link = temp->link->link;
                        prev->link->link = temp;
                    } else {
                        head = head->link;
                        temp->link = temp->link->link;
                        head->link = temp;
                    }
                    if (i == 0 && j == nodesCount - 2) tail = tail->link;
                    swapIndex = j;
                    swapped = swappedInner = true;
                }
                if (!swappedInner) temp = temp->link;
                prev = (j != 0) ? prev->link : head;
            }
            if (!swapped) break;
        }
        isSorted = true;
        if (!systemCall) cout << "List got sorted.\n";
    }

    void reverseList() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        if (!head->link) {
            cout << "List got reversed.\n";
            return;
        }
        node *prev = nullptr, *current = head, *next = head->link; // Helper pointers
        // anomaly: A logical value which indicates if any out-of-order value exists in the list.
        // Utilized as a part of optimized sorted status tracking code, in List::[reverseList(), updateNode(), deleteNodeAtLocation(), deleteNodesWithValue()]
        bool anomaly = false;
        for (; next; prev = current, current = next, next = next->link) {
            current->link = prev;
            if (!anomaly) anomaly = (current->info < next->info);
        }
        current->link = prev;
        tail = head;
        head = current;
        isSorted = (!anomaly);
        cout << "List got reversed.\n";
    }

    // Inserts a node at beginning, at end, and after an existing node, and reports back node creation failure.
    // Also, utilized by System::vaultLoader and List::sendNodes() of other lists to append nodes
    bool insertNode(bool atBeginning = false, bool atEnd = false, bool systemAppend = false, const double& appendValue = 0.0) {
        if ((atBeginning && atEnd) || (!atEnd && systemAppend)) {
            cout << "Invalid passed parameters.\n";
            return false;
        }
        // New node creation
        value = appendValue;
        if (!createNode(systemAppend, systemAppend)) return false;
        // Setting index
        unsigned int locIndex = (atEnd) ? nodesCount : 0;
        if (!atBeginning && !atEnd) {
            printList();
            locIndex = fInput::getUInt(true, "Enter the node number, after which you wish to insert new node (0 for beginning or empty list):\n", nodesCount);
        }
        // Insertion + Sorted status tracking
        node* loc = head;
        if (head) {
            if (locIndex != 0 && locIndex != nodesCount) {
                for (unsigned int i = 1; i < locIndex; i++, loc = loc->link);
                newNode->link = loc->link;
                loc->link = newNode;
                if (isSorted) isSorted = (loc->info <= loc->link->info && loc->link->info <= loc->link->link->info);
                cout << "Node inserted after node " << locIndex << ".\n";
            } else if (locIndex == nodesCount) {
                if (isSorted) isSorted = (tail->info <= newNode->info);
                tail = tail->link = newNode;
                if (!systemAppend) cout << "Node inserted at end.\n";
            } else {
                newNode->link = head;
                head = newNode;
                if (isSorted) isSorted = (head->info <= head->link->info);
                cout << "Node inserted at beginning.\n";
            }
        } else {
            head = tail = newNode;
            if (!systemAppend) cout << "Node inserted at empty list.\n";
        }
        newNode = nullptr;
        nodesCount++;
        return true;
    }

    // Stable insert
    void insertAtSortedList() {
        if (!isSorted) {
            cout << "List is not sorted. Sort the list first.\n";
            return;
        }
        if (!createNode()) return;
        if (head) {
            if (newNode->info >= head->info) { // Insertion at not beginning
                node* ptr = head;
                for (; ptr->link && ptr->link->info <= newNode->info; ptr = ptr->link);
                newNode->link = ptr->link;
                if (!ptr->link) tail = newNode;
                ptr->link = newNode;
            } else { // Insertion at beginning
                newNode->link = head;
                head = newNode;
            }
        } else { // Insertion at empty list
            head = tail = newNode;
        }
        newNode = nullptr;
        nodesCount++;
        cout << "Node inserted at sorted list.\n";
    }

    void updateNode() {
        if (!head) {
            cout << "List is empty. Populate it first.\n";
            return;
        }
        // Setting index and new value
        printList();
        unsigned int locIndex = fInput::getUInt(false, "Enter the node number to change its value:\n", nodesCount);
        value = fInput::getValue("Enter new value:\n");
        // Updating + Sorted status tracking
        node* loc = head;
        double prevValue;
        bool anomaly = false;
        for (unsigned int i = 1; i < locIndex; i++, loc = loc->link) {
            if (i != locIndex - 1) {
                if (!anomaly) anomaly = (loc->info > loc->link->info);
            } else {
                prevValue = loc->info;
            }
        }
        loc->info = value;
        // Sorted status tracking
        if (isSorted) {
            if (locIndex != 1) {
                isSorted = ((prevValue <= loc->info) && (!loc->link || loc->info <= loc->link->info));
            } else {
                isSorted = (nodesCount == 1 || loc->info <= loc->link->info);
            }
        } else if (!anomaly) {
            if (locIndex != 1) anomaly = (prevValue > loc->info);
            for (; loc->link; loc = loc->link) {
                if (!anomaly) anomaly = (loc->info > loc->link->info);
                else break;
            }
            isSorted = (!anomaly);
        }
        cout << "Value of node " << locIndex << " changed to " << value << ".\n";
    }

    // Also, utilized by List::sendNodes() to delete appended nodes in case of node creation failure
    void deleteNodeAtLocation(bool systemCall = false, const unsigned int& deleteIndex = 0) {
        if (systemCall && (deleteIndex == 0 || deleteIndex > nodesCount)) return;
        if (!head) {
            if (!systemCall) cout << "No nodes to delete.\n";
            return;
        }
        // Setting index + Cancelling deletion
        unsigned int locIndex;
        if (!systemCall) {
            printList();
            locIndex = fInput::getUInt(true, "Enter node number to delete, or 0 to cancel deletion:\n", nodesCount);
            if (locIndex == 0) {
                cout << "Deletion cancelled.\n";
                return;
            }
        } else {
            locIndex = deleteIndex;
        }
        // Deletion + Sorted status tracking
        node* ptr = head; // Pointer to the node before to-be-deleted node. Also, to track sorted status
        bool anomaly = false;
        if (locIndex != 1) {
            if (!isSorted && locIndex != 2) anomaly = (ptr->info > ptr->link->info);
            for (unsigned int i = 2; i < locIndex; i++) {
                ptr = ptr->link;
                if (!isSorted && !anomaly && i != locIndex - 1) anomaly = (ptr->info > ptr->link->info);
            }
            node* doomed = ptr->link;
            ptr->link = ptr->link->link;
            delete doomed;
            if (!ptr->link) tail = ptr;
        } else {
            node* doomed = head;
            ptr = head = head->link;
            delete doomed;
            if (!head) tail = nullptr;
        }
        nodesCount--;
        // Sorted status tracking
        if (!isSorted && ptr) {
            for (; ptr->link; ptr = ptr->link) {
                if (!anomaly) anomaly = (ptr->info > ptr->link->info);
                else break;
            }
        }
        if (!isSorted) isSorted = (!anomaly); // Defensive check
        if (!systemCall) cout << "Node deleted.\n";
    }

    // Also, utilized by System::nodeSender()
    void deleteNodesWithValue(bool systemCall = false, const double& deleteValue = 0.0) {
        if (!head) {
            if (!systemCall) cout << "No nodes to delete.\n";
            return;
        }
        // Setting index + Cancelling deletion
        if (!systemCall) {
            value = fInput::getValue("Enter value to delete (all nodes with this value will be deleted):\n");
            if (fInput::getYesNo("Are you sure you want to delete all nodes with value " + to_string(value) + "?: (y/n)\n") == "n") {
                cout << "Deletion cancelled.\n";
                return;
            }
        } else {
            value = deleteValue;
        }
        // Deletion of head nodes
        unsigned int deleteCount = 0;
        node* ptr = head;
        while (head && head->info == value) {
            node* doomed = head;
            ptr = head = head->link;
            delete doomed;
            nodesCount--;
            deleteCount++;
        }
        // Return if list gets empty
        if (!head) {
            tail = nullptr;
            isSorted = true;
            if (!systemCall) cout << deleteCount << " nodes with value " << value << " deleted.\n";
            return;
        }
        // Deletion + Sorted status tracking
        bool anomaly = false;
        while (ptr->link) {
            if (ptr->link->info == value) {
                node* doomed = ptr->link;
                ptr->link = ptr->link->link;
                delete doomed;
                if (!ptr->link) tail = ptr;
                nodesCount--;
                deleteCount++;
            } else {
                if (!isSorted && !anomaly) anomaly = (ptr->info > ptr->link->info);
                ptr = ptr->link;
            }
        }
        if (!isSorted) isSorted = (!anomaly);
        if (!systemCall) cout << deleteCount << " nodes with value " << value << " found and deleted.\n";
    }

    // Sends nodes to other lists. Utilized by System::[nodeSender(), listMerger(), listDuplicator()]
    bool sendNodes(List& target, bool sendAll = true, const double& sendValue = 0.0) {
        unsigned int sentNodes = 0;
        for (const node* ptr = head; ptr; ptr = ptr->link) {
            if (!sendAll && ptr->info != sendValue) continue;
            if (!target.insertNode(false, true, true, ptr->info)) { // Rollback in case of node creation failure 
                unsigned int currentNodesCount = target.getNodesCount();
                for (unsigned int i = 0; i < sentNodes; i++) target.deleteNodeAtLocation(true, currentNodesCount - sentNodes + 1);
                return false;
            }
            sentNodes++;
        }
        return true;
    }

};

// Manages List objects lifecycle (creation, deletion, saving, loading and storage).
// Performs lists name change and multi-list operations.
// Passes lists to Operator.
class System {

    // Database
    map<string, List*> vault;

    // Multi-state Settings
    map<string, unsigned int> settings = {
        {"Auto Save", 0},
        {"Auto Load", 0}
    };

    List *currentList = nullptr, *currentListSecond = nullptr;
    string input;

    System() {
        cout<< "\n\n\t=== Mega Linked List Manager ===\n"
            << "\t  === By M. Reza Saberi J. ===\n\n"
            << "\t            Welcome\n";
        // Loading settings and vault
        if (!settingsLoader()) {
            cout << "\nLoading settings failed.\n";
            return;
        }
        if (settings["Auto Load"] != 0) cout << "\nAuto load " << (vaultLoader(true) ? "complete" : "failed") << ".\n";
    }

    // Selects a list to operate on
    List* selectList(const string& prompt = "Enter list name to select:\n") {
        if (vault.empty()) {
            cout << "No lists available. Create a list first.\n";
            return nullptr;
        }
        listsPrinter();
        map<string, List*>::iterator it;
        cout << prompt;
        get_name: it = vault.find(fInput::getCleanName());
        if (it == vault.end()) {
            cout << "Invalid input. Enter an existing list name:\n";
            goto get_name;
        }
        currentList = it->second; // first: key(string) --- second: value(List*)
        cout << "List \"" << it->first << "\" selected.\n";
        return currentList;
    }

    // Utilized by System::[nodeSender(), listMerger()]
    void selectListSecond(const string& prompt = "Enter another list name to select:\n") {
        listsPrinter();
        map<string, List*>::iterator it;
        cout << prompt;
        get_name: it = vault.find(fInput::getCleanName());
        if (it == vault.end()) {
            cout << "Invalid input. Enter an existing list name:\n";
            goto get_name;
        }
        if (currentList == it->second) {
            cout << "This list is already selected. Enter another list name:\n";
            goto get_name;
        }
        currentListSecond = it->second;
        cout << "List \"" << it->first << "\" selected.\n";
    }

    // Utilized by System::settingsChanger() and System destructor
    bool settingsSaver() const {
        const string settingscsv = "MLLM_settings.csv", settingstmp = "MLLM_settings.tmp";
        error_code ec;
        auto badSave = [&]() {
            filesystem::remove(settingstmp, ec);
            return false;
        };
        ofstream tempF(settingstmp);
        if (!tempF.is_open()) return badSave();
        for (const auto& [settingName, settingValue] : settings) {
            tempF << settingName << ',' << settingValue << endl;
            if (tempF.fail()) {
                tempF.close();
                return badSave();
            }
        }
        tempF.close();
        if (tempF.fail()) return badSave();
        filesystem::rename(settingstmp, settingscsv, ec);
        if (ec) return badSave();
        return true;
    }

    // Loads genuine settings CSV.
    // Utilized by System constructor
    bool settingsLoader() {
        const string settingscsv = "MLLM_settings.csv";
        error_code ec;
        if (!filesystem::exists(settingscsv, ec)) {
            if (ec) return false;
            return true;
        }
        ifstream saveF(settingscsv);
        if (!saveF.is_open()) return false;
        if (filesystem::file_size(settingscsv, ec) == 0) {
            if (ec) return false;
            return true;
        }
        map<string, unsigned int> tempSettings;
        string line;
        unsigned int settingValue, itemsCount = 0;
        while (true) {
            if (!fInput::getFileLine(saveF, line)) break;
            string::size_type commaP = line.find(',');
            if (commaP == string::npos) return false;
            string setting = line.substr(0, commaP);
            if (settings.find(setting) == settings.end()) return false;
            if (tempSettings.find(setting) != tempSettings.end()) return false;
            if (!fInput::isUInteger(line.substr(commaP + 1), settingValue) || settingValue > 1) return false;
            try {
                tempSettings[setting] = settingValue;
            } catch (const bad_alloc&) {
                return false;
            }
            itemsCount++;
        }
        if (settings.size() != itemsCount) return false;
        settings = move(tempSettings);
        return true;
    }

    System(const System&) = delete;
    System& operator=(const System&) = delete;

    public:

    // Meyer's singleton
    static System& getInstance() {
        static System instance;
        return instance;
    }

    // The last object to get deleted
    ~System() {
        cout<< "\n\tSystem deletion initiated."
            << "\n\t==========================\n";
        // Saving settings and vault + Deleting lists
        if (!settingsSaver()) cout << "\tSaving settings failed.\n"; // Overwrites settings file to repair tampering or corruption
        if (settings["Auto Save"] != 0) cout << "\tAuto save " << (vaultSaver(true) ? "complete" : "failed") << ".\n\n";
        for (auto& pair : vault) delete pair.second;
    }

    void about() const {
        cout<< "\n"
            << "\t========================================================\n"
            << "\t            Mega Linked List Manager v1.7.1\n"
            << "\t          Copyright (C) 2026 M. Reza Saberi J.\n"
            << "\tThis application is free software, licensed under GPLv3.\n"
            << "\t       GitLab, Codeberg and GitHub: RezaFrequency\n"
            << "\t            Email: m.reza.saberi.j@gmail.com\n"
            << "\t========================================================\n";
    }

    void listsPrinter() const {
        if (vault.empty()) {
            cout << "No lists available.\n";
            return;
        }
        cout << "\nAvailable Lists:\n";
        for (const auto& pair : vault) cout << "\t\"" << pair.first << "\"\n";
        cout << endl;
    }

    bool listCreator(bool systemCall = false) {
        cout << "Enter name of new list:\n";
        get_name: input = fInput::getCleanName();
        if (vault.find(input) != vault.end()) {
            cout << "A list with this name already exists. Enter another name:\n";
            goto get_name;
        }
        List* newList = nullptr;
        try {
            newList = new List(input, systemCall);
            vault.emplace(newList->getName(), newList);
        } catch (const initializer_error&) {
            cout << "User initialization failed. Can't create list.\n";
            return false;
        } catch (const bad_alloc&) {
            delete newList;
            cout << "Memory allocation failed. Can't create list.\n";
            return false;
        }
        return true;
    }

    void listDeleter(bool systemCall = false, const string& listToDelete = "") {
        map<string, List*>::iterator it;
        auto deleteList = [&]() {
            if (currentList == it->second) currentList = nullptr;
            if (currentListSecond == it->second) currentListSecond = nullptr;
            delete it->second;
            vault.erase(it);
        };
        if (!systemCall) {
            if (vault.empty()) {
                cout << "No lists to delete.\n";
                return;
            }
            listsPrinter();
            input = fInput::getCleanName("Enter list name to delete:\n");
            it = vault.find(input);
            if (it == vault.end()) { // Not forcing an existing name
                cout << "List \"" << input << "\" not found.\n";
                return;
            }
            string toDelete = it->first;
            if (fInput::getYesNo("Are you sure you want to delete list \"" + toDelete + "\"?: (y/n)\n") == "n") {
                cout << "List \"" << toDelete << "\" deletion discarded.\n";
                return;
            }
            deleteList();
            cout << "List \"" << toDelete << "\" deleted.\n";
        } else {
            it = vault.find(listToDelete);
            deleteList();
        }
    }

    // Passes a list to Operator::listMenu().
    // To encapsulate System::selectList() and seperate concerns
    List* listPasser() {
        return selectList();
    }

    void listNameChanger(List& list) {
        string oldName = list.getName();
        // Getting new name
        cout << "What name do you want to change the current name \"" << oldName << "\" to?:\n";
        get_name: input = fInput::getCleanName();
        if (vault.find(input) != vault.end()) {
            cout << ((oldName != input) ? "A list with this name already exists" : "This is the current name") << ". Enter another name:\n";
            goto get_name;
        }
        // Changing name
        list.changeName(input);
        // Updating vault
        auto it = vault.find(oldName);
        try {
            vault[input] = it->second;
        } catch (const bad_alloc&) {
            list.changeName(oldName);
            cout << "Failed to change list name.\n";
            return;
        }
        vault.erase(it);
        cout << "Name changed to \"" << input << "\".\n";
    }

    // Sends all nodes or all nodes with specific value from one list to another in two modes, and optionally deletes sent nodes
    void nodeSender() {
        if (vault.size() < 2) {
            cout << "Need at least 2 lists for send operation.\n";
            return;
        }
        // Getting which nodes to send
        selectList("Enter sender list name to select:\n");
        selectListSecond("Enter taker list name to select:\n");
        cout<< "\nHow do you want to send nodes?\n\n"
            << "\t1. Send all nodes\n"
            << "\t2. Send all nodes with a value\n\n";
        unsigned int menuNumber = fInput::getUInt(false, "Enter corresponding number:\n", 2);
        double sendValue = 0;
        if (menuNumber == 2) sendValue = fInput::getValue("Enter the value to send:\n");
        // Sending nodes
        if (!currentList->sendNodes(*currentListSecond, menuNumber == 1, sendValue)) {
            cout << "Send operation failed.\n";
            return;
        }
        // Sent nodes deletion
        bool deleteSent = (fInput::getYesNo("Do you want to delete sent nodes from sender list?: (y/n)\n") == "y");
        if (deleteSent) (menuNumber == 1) ? currentList->resetList(true) : currentList->deleteNodesWithValue(true, sendValue);
        cout << "Requested nodes sent" << (deleteSent ? ", and deleted from sender list.\n" : ".\n");
    }

    // Merges 2 lists in different styles
    void listMerger() {
        if (vault.size() < 2) {
            cout << "Need at least 2 lists for merge operation.\n";
            return;
        }
        selectList();
        selectListSecond();
        cout<< "\nHow do you want to merge?\n\n"
            << "\t1. Merge to new list (\"" << currentList->getName() << "\" nodes first)\n"
            << "\t2. Merge to new list (\"" << currentListSecond->getName() << "\" nodes first)\n"
            << "\t3. Merge to new list and sort\n"
            << "\t4. Merge to \"" << currentList->getName() << "\" and delete \"" << currentListSecond->getName() << "\"\n"
            << "\t5. Merge to \"" << currentListSecond->getName() << "\" and delete \"" << currentList->getName() << "\"\n\n";
        unsigned int menuNumber = fInput::getUInt(false, "Enter corresponding number:\n", 5);
        cout << "Starting merge..." << endl;
        if (menuNumber <= 3) {
            // New list creation
            if (!listCreator(true)) goto fail;
            auto it = vault.find(input);
            // Merging to new list
            if (menuNumber != 2) {
                if (!currentList->sendNodes(*it->second)) goto fail_dl;
                if (!currentListSecond->sendNodes(*it->second)) goto fail_dl;
                if (menuNumber == 3) it->second->sortList(true);
            } else {
                if (!currentListSecond->sendNodes(*it->second)) goto fail_dl;
                if (!currentList->sendNodes(*it->second)) goto fail_dl;
            }
            cout << "Merged list \"" << it->first << "\" created from lists \"" << currentList->getName() << "\" and \"" << currentListSecond->getName() << "\".\n";
            // Original lists deletion
            if (fInput::getYesNo("Do you want to delete original lists?: (y/n)\n") == "y") {
                listDeleter(true, currentList->getName());
                listDeleter(true, currentListSecond->getName());
                cout << "Original lists deleted.\n";
            }
        } else {
            if (menuNumber == 4) {
                if (!currentListSecond->sendNodes(*currentList)) goto fail;
                listDeleter(true, currentListSecond->getName());
                cout << "Merged both lists to \"" << currentList->getName() << "\".\n";
            } else {
                if (!currentList->sendNodes(*currentListSecond)) goto fail;
                listDeleter(true, currentList->getName());
                cout << "Merged both lists to \"" << currentListSecond->getName() << "\".\n";
            }
        }
        return;
        fail_dl: listDeleter(true, input);
        fail: cout << "Merge operation failed.\n";
    }

    void listDuplicator() {
        if (vault.empty()) {
            cout << "No lists to duplicate.\n";
            return;
        }
        selectList();
        map<string, List*>::iterator it;
        if (!listCreator(true)) goto fail;
        it = vault.find(input);
        if (!currentList->sendNodes(*it->second)) goto fail_dl;
        cout << "List \"" << it->first << "\" created as duplicate of \"" << currentList->getName() << "\".\n";
        return;
        fail_dl: listDeleter(true, input);
        fail: cout << "Duplicate operation failed.\n";
    }

    // Saves lists to CSV file
    bool vaultSaver(bool systemCall = false) const {
        const string savecsv = "MLLM_vault.csv", savetmp = "MLLM_vault.tmp";
        error_code ec;
        auto badSave = [&](bool fs = false) {
            filesystem::remove(savetmp, ec);
            if (!systemCall) cout << (fs ? ec.message() + ". " : "") << "Save operation failed.\n";
            return false;
        };
        // Previous save file protection
        if (!systemCall && filesystem::exists(savecsv, ec)) {
            if (ec) return badSave(true);
            ifstream saveF(savecsv);
            if (saveF.is_open()) {
                if (fInput::getYesNo("Saving will overwrite existing save file. Do you want to continue?: (y/n)\n") == "n") {
                    cout << "Save operation cancelled.\n";
                    return true;
                }
            } else {
                if (fInput::getYesNo("Opening existing save file failed. Do you want to continue overwriting existing save file?: (y/n)\n") == "n") {
                    return badSave();
                }
            }
        }
        // Saving to temporary file
        ofstream tempF(savetmp);
        if (!tempF.is_open()) return badSave();
        bool saveError = false;
        for (const auto& [name, list] : vault) {
            tempF << name;
            list->printStream(tempF);
            tempF << endl;
            if (tempF.fail()) {
                if (systemCall || fInput::getYesNo("Write operation failed. Do you want to save partial data?: (y/n)\n") == "n") {
                    tempF.close();
                    return badSave();
                }
                cout << "Partial data will be saved. Save file may be incomplete or corrupt.\n";
                saveError = true;
                break;
            }
        }
        tempF.close();
        if (tempF.fail() && !saveError) {
            if (systemCall || fInput::getYesNo("Closing temporary save file failed. Do you want to save partial data?: (y/n)\n") == "n") return badSave();
            cout << "Partial data will be saved. Save file may be incomplete or corrupt.\n";
            saveError = true;
        }
        // Setting temporary file as save file
        filesystem::rename(savetmp, savecsv, ec);
        if (ec) return badSave(true);
        if (!systemCall) cout << "Save operation " << (saveError ? "with partial data " : "") << "complete.\n";
        return !saveError;
    }

    // Loads lists from CSV file
    bool vaultLoader(bool systemCall = false) {
        // Current lists protection
        if (!systemCall && !vault.empty() && fInput::getYesNo("Loading will overwrite current lists. Do you want to continue?: (y/n)\n") == "n") {
            cout << "Load operation cancelled.\n";
            return true;
        }
        // Opening save file
        const string savecsv = "MLLM_vault.csv";
        error_code ec;
        auto badLoad = [&](bool fs = false) {
            if (!systemCall) cout << (fs ? ec.message() : "Can't open save file") << ". Load operation failed.\n";
            return false;
        };
        if (!filesystem::exists(savecsv, ec)) {
            if (ec) return badLoad(true);
            if (!systemCall) cout << "No save file found. Load operation complete.\n";
            return true;
        }
        ifstream saveF(savecsv);
        if (!saveF.is_open()) return badLoad();
        if (filesystem::file_size(savecsv, ec) == 0) {
            if (ec) return badLoad(true);
            if (!systemCall) cout << "Save file is empty. Load operation complete.\n";
            return true;
        }
        // Loading to temporary vault with error logging
        map<string, List*> tempVault;
        string line;
        unsigned int badLineE = 0, duplicateE = 0, badAllocE = 0;
        bool eOverflow = false;
        auto eIncrement = [&eOverflow](unsigned int& e) {
            if (e < numeric_limits<unsigned int>::max()) e++;
            else eOverflow = true;
        };
        while (true) {
            // Getting line
            try {
                if (!fInput::getFileLine(saveF, line)) break;
            } catch (const input_error&) {
                for (auto& pair : tempVault) delete pair.second;
                throw;
            }
            if (!fInput::cleanString(line)) { eIncrement(badLineE); continue; }
            // Empty list creation
            string::size_type commaP = line.find(',');
            string name = (commaP == string::npos) ? line : line.substr(0, commaP);
            if (!fInput::cleanString(name)) { eIncrement(badLineE); continue; }
            if (tempVault.find(name) != tempVault.end()) { eIncrement(duplicateE); continue; }
            List* newList = nullptr;
            try {
                newList = new List(name, true);
                tempVault[name] = newList;
            } catch (const bad_alloc&) {
                delete newList;
                eIncrement(badAllocE); continue;
            }
            if (commaP == string::npos) continue;
            // Loading list nodes
            line.erase(0, commaP + 1);
            line += ',';
            for (string::size_type valueP = 0; (commaP = line.find(',', valueP)) != string::npos; valueP = commaP + 1) {
                string token = line.substr(valueP, commaP - valueP);
                double value;
                if (!fInput::cleanString(token) || !fInput::isNumber(token, value)) { eIncrement(badLineE); goto e; }
                if (!newList->insertNode(false, true, true, value)) { eIncrement(badAllocE); goto e; }
                continue; e:
                delete newList;
                tempVault.erase(name);
                break;
            }
        }
        // Setting temporary vault as vault
        auto updateVault = [&](bool full) {
            for (auto& pair : vault) delete pair.second;
            vault.clear();
            vault = move(tempVault);
            if (!systemCall) cout << "Load operation " << (full ? "" : "with partial data ") << "complete.\n";
            return full;
        };
        if (badLineE != 0 || duplicateE != 0 || badAllocE != 0) {
            if (systemCall) {
                for (auto& pair : tempVault) delete pair.second;
                return false;
            }
            cout << "\nEncountered issues during load operation:\n";
            if (badLineE != 0) cout << "\t" << (eOverflow && badLineE == numeric_limits<unsigned int>::max() ? "Over " : "") << badLineE << " line" << (badLineE != 1 ? "s" : "") << " in save file with invalid format (line" << (badLineE != 1 ? "s" : "") << " skipped)\n";
            if (duplicateE != 0) cout << "\t" << (eOverflow && duplicateE == numeric_limits<unsigned int>::max() ? "Over " : "") << duplicateE << " duplicate list name" << (duplicateE != 1 ? "s" : "") << " (first occurrence kept, later duplicates skipped)\n";
            if (badAllocE != 0) cout << "\t" << (eOverflow && badAllocE == numeric_limits<unsigned int>::max() ? "Over " : "") << badAllocE << " list/node memory allocation error" << (badAllocE != 1 ? "s (lists" : " (list") << " skipped)\n";
            if (fInput::getYesNo("\nDo you want to load partial data?: (y/n)\n") == "y") return updateVault(false);
            for (auto& pair : tempVault) delete pair.second;
            cout << "Load operation with partial data cancelled.\n";
            return false;
        }
        return updateVault(true);
    }

    // Prints current settings to Operator::settingsMenu()
    unsigned int settingsPrinter() const {
        unsigned int i = 0;
        for (const auto& [settingName, settingValue] : settings) {
            cout << '\t' << ++i << ". " << settingName << ": " << (settingValue == 1 ? "On" : "Off") << '\n';
        }
        return i;
    }

    // Utilized by Operator::settingsMenu()
    bool settingsChanger(const unsigned int& ordinal) {
        unsigned int i = 0;
        for (auto& [settingName, settingValue] : settings) {
            if (++i != ordinal) continue;
            settingValue = 1 - settingValue;
            if (settingsSaver()) return true;
            settingValue = 1 - settingValue;
            return false;
        }
        return false;
    }

};

// Manages application lifetime.
// Displays menus and calls corresponding System and List operations.
class Operator {

    System& system;
    unsigned int menuNumber;
    bool op = true;

    Operator() : system(System::getInstance()) {}

    // Calls various operations of lists
    void listMenu(List& list) {
        while (op) {
            cout<< "\n\t\t== View and Modify \"" << list.getName() << "\" ==\n\n"
                << "What do you wish to do?\n\n"
                << "\t 1. View list name\n"
                << "\t 2. View list type\n"
                << "\t 3. View list\n"
                << "\t 4. View nodes\n"
                << "\t 5. View nodes count\n"
                << "\t 6. View nodes sum\n"
                << "\t 7. View nodes average\n"
                << "\t 8. View sorted status\n"
                << "\t 9. Change list name\n"
                << "\t10. Search list\n"
                << "\t11. Sort list\n"
                << "\t12. Reverse list\n"
                << "\t13. Insert node at location\n"
                << "\t14. Insert node at beginning\n"
                << "\t15. Insert node at end\n"
                << "\t16. Insert node at sorted list\n"
                << "\t17. Update node value\n"
                << "\t18. Delete node at location\n"
                << "\t19. Delete nodes with value\n"
                << "\t20. Reset list\n"
                << "\t 0. Go back\n\n";
            menuNumber = fInput::getUInt(true, "Enter corresponding number:\n", 20);
            switch (menuNumber) {
                case 1: list.getName(true); break;
                case 2: list.printType(); break;
                case 3: list.printList(); break;
                case 4: list.printNodes(); break;
                case 5: list.getNodesCount(true); break;
                case 6: list.getSum(true); break;
                case 7: list.printAverage(); break;
                case 8: list.printSortedStatus(); break;
                case 9: system.listNameChanger(list); break;
                case 10: list.searchList(); break;
                case 11: list.sortList(); break;
                case 12: list.reverseList(); break;
                case 13: list.insertNode(); break;
                case 14: list.insertNode(true); break;
                case 15: list.insertNode(false, true); break;
                case 16: list.insertAtSortedList(); break;
                case 17: list.updateNode(); break;
                case 18: list.deleteNodeAtLocation(); break;
                case 19: list.deleteNodesWithValue(); break;
                case 20: list.resetList(); break;
                case 0:
                default: op = false;
            }
        }
        op = true;
    }

    // Operates System settings-change functionality
    void settingsMenu() {
        while (true) {
            cout<< "\n\t\t== System Settings ==\n\n"
                << "Which setting do you wish to change?\n\n";
            menuNumber = fInput::getUInt(true, "\t0. Go back\n\nEnter corresponding number:\n", system.settingsPrinter());
            if (menuNumber == 0) break;
            if (system.settingsChanger(menuNumber)) {
                cout << "Setting changed.\n";
            } else {
                cout << "Setting change failed.\n";
            }
        }
    }

    Operator(const Operator&) = delete;
    Operator& operator=(const Operator&) = delete;
    
    public:
    
    static Operator& getInstance() {
        static Operator instance;
        return instance;
    }
    
    ~Operator() {}

    void mainMenu() {
        while (op) {
            cout<< "\n\t\t== Main Menu ==\n\n"
                << "What do you wish to do?\n\n"
                << "\t 1. Create a List\n"
                << "\t 2. View current lists\n"
                << "\t 3. View and modify a list\n"
                << "\t 4. Delete a list\n"
                << "\t 5. Merge 2 lists\n"
                << "\t 6. Duplicate a list\n"
                << "\t 7. Send nodes from a list to another\n"
                << "\t 8. Save lists to save file\n"
                << "\t 9. Load lists from save file\n"
                << "\t10. Settings\n"
                << "\t11. About\n"
                << "\t 0. Exit application\n\n";
            menuNumber = fInput::getUInt(true, "Enter corresponding number:\n", 11);
            switch (menuNumber) {
                case 1: system.listCreator(); break;
                case 2: system.listsPrinter(); break;
                case 3: if (List* passedList = system.listPasser(); passedList) listMenu(*passedList); break;
                case 4: system.listDeleter(); break;
                case 5: system.listMerger(); break;
                case 6: system.listDuplicator(); break;
                case 7: system.nodeSender(); break;
                case 8: system.vaultSaver(); break;
                case 9: system.vaultLoader(); break;
                case 10: settingsMenu(); break;
                case 11: system.about(); break;
                case 0:
                default: if (fInput::getYesNo("Are you sure you want to exit Mega Linked List Manager?: (y/n)\n") == "y") op = false;
            }
        }
        cout << "\n\tGoodbye. See you soon.\n";
    }
    
};

int main() {
    try {
        Operator::getInstance().mainMenu();
    } catch (const input_error&) {
        cout << "Input error detected. Exiting application." << endl;
        return -1;
    } catch (const exception& e) {
        cout << e.what() << " error detected. Exiting application." << endl;
        return -1;
    }
    return 0;
}