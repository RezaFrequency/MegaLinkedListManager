/*
*   Mega Linked List Manager - Advanced Linked List Management System By M. Reza Saberi J.
*   Copyright (C) 2026 M. Reza Saberi J.
*
*   This program is free software: you can redistribute it and/or modify
*   it under the terms of the GNU General Public License version 3, as
*   published by the Free Software Foundation.
*
*   This program is distributed in the hope that it will be useful,
*   but WITHOUT ANY WARRANTY; without even the implied warranty of
*   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
*   GNU General Public License for more details.
*
*   You should have received a copy of the GNU General Public License
*   along with this program. If not, see <https://www.gnu.org/licenses/gpl-3.0.html>.
*/

/*
*   == README ==
*   This is Mega Linked List Manager, an advanced linked list management system.
*   It demonstrates the implementation of a custom linked list data structure from the ground up.
*   MLLM provides the ability to create linked lists and perform various operations on them.
*   And utilizes a modular architecture to separate concerns.
*   The codebase is written by me, with little help and little prior knowledge of common implementations, as a challenge.
*   Function and variable names, and output messages are self-explanatory, so no redundant comments are provided.
*   Also, duplicate comments on similar matters are kept to a minimum. All to reduce clutter.
*   Standard library functions (e.g. stoi) are used minimally, if at all. The functionality is replaced by fInput class.
*   Temporary containers are minimally used. Watch their flow.
*/

// v1.9.0.1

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

    // Reads user input with failure management
    static void getline(string& s) {
        if (!std::getline(cin, s)) throw input_error();
    }

    // Reads save file content with failure management
    static bool getline(istream& is, string& s) {
        if (!std::getline(is, s)) {
            if (is.eof()) return false;
            else throw input_error();
        }
        return true;
    }

    // Validates input (integer or floating-point)
    static bool isNumber(const string& s, double& result) {
        if (s.empty()) return false;
        string::size_type i = s[0] == '+' || s[0] == '-' ? 1 : 0;
        if (i == s.size() || s.back() == '.' || s[i] == '.') return false;
        if (s[i] == '0' && s.size() - i > 1 && s[i+1] != '.') return false;
        double whole = 0, frac = 0, factor = 0.1;
        bool dotSeen = false;
        for (; i < s.size(); i++) {
            if (isdigit(static_cast<unsigned char>(s[i]))) {
                const unsigned int digit = s[i] - '0';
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
        whole = s[0] != '-' ? whole + frac : -(whole + frac);
        if (!isfinite(whole)) return false;
        result = whole;
        return true;
    }

    // Validates input (only unsigned integer)
    static bool isUInteger(const string& s, unsigned int& result) {
        if (s.empty() || (s.size() > 1 && s[0] == '0')) return false;
        unsigned int temp = 0;
        for (string::size_type i = 0; i < s.size(); i++) {
            if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
            const unsigned int digit = s[i] - '0';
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
    static unsigned int getUInt(const bool allowZero, const string& prompt = "", const unsigned int& max = numeric_limits<unsigned int>::max()) {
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

};

// FFVD: Abstract baseList class for implementation of different types of linked lists

// Linked list data structure implementation.
// Performs single-list operations.
class List {

    struct Node {
        double info;
        Node* link;
    };

    string name;
    Node* head = nullptr; // First node
    Node* tail = nullptr; // Last node
    Node* newNode = nullptr; // Temporary container of a new node
    unsigned int nodesCount = 0;
    bool isSorted = true;

    // Utilized by List constructor
    bool initializeList() {
        // Getting initial nodes count
        get_target: unsigned int targetNodesCount = fInput::getUInt(false, "How many nodes do you want this list to have?:\n");
        if (targetNodesCount > 22 && fInput::getYesNo("Are you sure you want to initialize " + to_string(targetNodesCount) + " nodes?: (y/n)\n") == "n") goto get_target;
        // Head node creation
        if (!createNode(true, fInput::getValue("Enter value for node 1:\n"))) return false;
        head = tail = newNode;
        newNode = nullptr;
        nodesCount++;
        // Remaining nodes creation
        for (unsigned int i = 2; i <= targetNodesCount; i++) {
            if (!createNode(true, fInput::getValue("Enter value for node " + to_string(i) + ":\n"))) return false;
            if (isSorted) isSorted = (tail->info <= newNode->info);
            tail = tail->link = newNode;
            newNode = nullptr;
            nodesCount++;
        }
        cout << "List \"" << name << "\" created.\n";
        return true;
    }

    // Single private node creator method
    bool createNode(const bool systemCall = false, const double& value = 0, const bool silent = false) {
        if (nodesCount == numeric_limits<unsigned int>::max()) {
            if (!silent) cout << "List can't have more nodes.\n";
            return false;
        }
        if (newNode) return false; // Defensive
        try {
            newNode = new Node{systemCall ? value : fInput::getValue("Enter value for new node:\n"), nullptr};
        } catch (const bad_alloc&) {
            if (!silent) cout << "Memory allocation failed. Can't create node.\n";
            return false;
        }
        return true;
    }

    // Copy through ListUtilities::[nodeSender(), listDuplicator()]
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    public:

    List(const string& nameInput, const bool systemCall = false) : name(nameInput) {
        if (systemCall) return;
        if (fInput::getYesNo("Do you want to initialize the list?: (y/n)\n") == "n") {
            cout << "Empty List \"" << name << "\" created.\n";
            return;
        }
        try {
            if (!initializeList()) throw initializer_error();
        } catch (const exception&) { // Also catches input_error
            resetList(true);
            throw;
        }
    }

    ~List() {
        resetList(true);
    }

    // Utilized by List constructor for initializer error recovery, List destructor and List::sendNodesTo()
    void resetList(const bool systemCall = false) {
        if (!systemCall && fInput::getYesNo("Are you sure you want to reset list \"" + name + "\"?: (y/n)\n") == "n") {
            cout << "Resetting canceled.\n";
            return;
        }
        while (head) {
            Node* const next = head->link;
            delete head;
            head = next;
        }
        delete newNode;
        newNode = tail = nullptr;
        nodesCount = 0;
        isSorted = true;
        if (!systemCall) cout << "List \"" << name << "\" got reset.\n";
    }

    string getName(const bool print = false) const {
        if (print) cout << "This list's name is \"" << name << "\".\n";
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
        for (const Node* ptr = head->link; ptr; ptr = ptr->link, i++) {
            cout << "[" << i << "]: " << ptr->info << " -->";
            i % 6 != 0 ? cout << " " << flush : cout << endl;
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
        for (const Node* ptr = head; ptr; ptr = ptr->link, i++)
            cout << "Node " << i << " --> Address: " << ptr << " --> Value: " << ptr->info << endl; // Shows address to demonstrate DS
        cout << endl;
    }

    // Utilized by System::vaultSaver()
    void printStream(ostream& out) const {
        out << fixed << setprecision(numeric_limits<double>::max_digits10);
        for (const Node* ptr = head; ptr; ptr = ptr->link) out << ',' << ptr->info;
    }

    unsigned int getNodesCount(const bool print = false) const {
        if (print) {
            switch (nodesCount) {
                case 0: cout << "List \"" << name << "\" is empty.\n"; break;
                case 1: cout << "List \"" << name << "\" has 1 node.\n"; break;
                default:cout << "List \"" << name << "\" has " << nodesCount << " nodes.\n";
            }
        }
        return nodesCount;
    }

    double getSum(const bool print = false) const {
        if (print && !head) {
            cout << "List \"" << name << "\" is empty.\n";
            return 0;
        }
        double sum = 0;
        for (const Node* ptr = head; ptr; ptr = ptr->link) {
            sum += ptr->info;
            if (!std::isfinite(sum)) {
                if (print) cout << "Couldn't calculate nodes sum.\n";
                return numeric_limits<double>::infinity();
            }
        }
        if (print) cout << setprecision(numeric_limits<double>::digits10) << (nodesCount == 1 ? "The sole node's value" : "Sum of nodes' values") << " is " << sum << ".\n";
        return sum;
    }

    void printAverage() const {
        if (!head) {
            cout << "List \"" << name << "\" is empty.\n";
            return;
        }
        const double sum = getSum();
        if (sum == numeric_limits<double>::infinity()) {
            cout << "Couldn't calculate nodes average.\n";
            return;
        }
        cout << setprecision(numeric_limits<double>::digits10) << (nodesCount == 1 ? "The sole node's value" : "Average of nodes' values") << " is " << sum / nodesCount << ".\n";
    }

    // Prints highest or lowest node value, the count of nodes with that value, and their positions
    void printExtremeValue(const bool highest) const {
        if (!head) {
            cout << "List \"" << name << "\" is empty.\n";
            return;
        }
        double extreme = head->info;
        unsigned int i = 0;
        for (const Node* ptr = head; ptr; ptr = ptr->link) {
            if (ptr->info == extreme)
                i++;
            else if (bool updateExtreme = highest ? ptr->info > extreme : ptr->info < extreme; updateExtreme) {
                extreme = ptr->info;
                i = 1;
            }
        }
        cout<< setprecision(numeric_limits<double>::digits10) << (highest ? "Highest" : "Lowest") << " value is " << extreme << ". Number"
            << (i == 1 ? " of the sole node" : "s of the " + to_string(i) + " nodes") << " containing this value: ";
        bool seen = false;
        i = 1;
        for (const Node* ptr = head; ptr; ptr = ptr->link, i++) {
            if (ptr->info == extreme) {
                cout << (seen ? ", " : "") << i;
                seen = true;
            }
        }
        cout << ".\n";
    }

    void printSortedStatus() const {
        cout << "List \"" << name << "\" is " << (isSorted ? "" : "not ") << "sorted.\n";
    }

    // Utilized by System::listRenamer()
    void renameList(const string& newName) {
        name = newName;
    }

    void searchList() const {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }
        const double value = fInput::getValue("Enter the value you're searching for:\n");
        const Node* ptr = head;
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
            for (; ptr; ptr = ptr->link, i++) if (ptr->info == value) printResult();
        }
        if (!found) cout << "Value not found.\n";
    }

    // Advanced Bubble Sort, optimized for improved best-case and average-case performance.
    // Also, utilized by ListUtilities::listMerger.
    // FFVD: Optimized bottom‑up Merge Sort or other O(nlogn) sort --- Intelligent sort
    void sortList(const bool systemCall = false) {
        if (isSorted) {
            if (!systemCall) cout << "List is already sorted.\n";
            return;
        }
        if (!systemCall) {
            if (fInput::getYesNo("Are you sure you want to sort list \"" + name + "\"?: (y/n)\n") == "n") {
                cout << "Sorting canceled.\n";
                return;
            }
            cout << "Starting sort..." << endl;
        }
        bool swappedInner;
        bool swapped; // Best and average-case optimizer
        unsigned int swapIndex = nodesCount - 1; // Average-case optimizer
        Node *temp, *prev; // Helper pointers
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
                prev = j != 0 ? prev->link : head;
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
        Node *prev = nullptr, *current = head, *next = head->link; // Helper pointers
        // anomaly: A logical value which indicates if any out-of-order value exists in the list.
        // Utilized as a part of optimized sorted status tracking code, in List::[reverseList(), updateNode(), deleteNodeAtLocation(), deleteNodesWithValue()]
        bool anomaly = false;
        for (; next; prev = current, current = next, next = next->link) {
            current->link = prev;
            if (!anomaly) anomaly = current->info < next->info;
        }
        current->link = prev;
        tail = head;
        head = current;
        isSorted = !anomaly;
        cout << "List got reversed.\n";
    }

    // Inserts a node at beginning, at end, and after an existing node, and reports back node creation failure.
    // Also, utilized by System::vaultLoader and List::sendNodesTo() of other lists to append nodes
    bool insertNode(const bool atBeginning = false, const bool atEnd = false, const bool systemAppend = false, const double& appendValue = 0) {
        if ((atBeginning && atEnd) || (!atEnd && systemAppend)) {
            cout << "Invalid passed parameters.\n";
            return false;
        }
        // New node creation + Setting index
        if (!createNode(systemAppend, appendValue, systemAppend)) return false;
        if (!atBeginning && !atEnd) printList();
        const unsigned int locIndex = atEnd ? nodesCount : (atBeginning ? 0 : fInput::getUInt(true, "Enter the node number, after which you wish to insert new node (0 for beginning or empty list):\n", nodesCount));
        // Insertion + Sorted status tracking
        Node* loc = head;
        if (head) {
            if (locIndex != 0 && locIndex != nodesCount) {
                for (unsigned int i = 1; i < locIndex; i++, loc = loc->link);
                newNode->link = loc->link;
                loc->link = newNode;
                if (isSorted) isSorted = loc->info <= loc->link->info && loc->link->info <= loc->link->link->info;
                cout << "Node inserted after node " << locIndex << ".\n";
            } else if (locIndex == nodesCount) {
                if (isSorted) isSorted = tail->info <= newNode->info;
                tail = tail->link = newNode;
                if (!systemAppend) cout << "Node inserted at end.\n";
            } else {
                newNode->link = head;
                head = newNode;
                if (isSorted) isSorted = head->info <= head->link->info;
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

    void insertNodeAtSortedList() {
        if (!isSorted) {
            cout << "List is not sorted. Sort the list first.\n";
            return;
        }
        if (!createNode()) return;
        if (head) {
            if (newNode->info >= head->info) { // Insertion at not beginning
                Node* ptr = head;
                for (; ptr->link && ptr->link->info <= newNode->info; ptr = ptr->link); // Stable insert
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
        const unsigned int locIndex = fInput::getUInt(false, "Enter the node number to change its value:\n", nodesCount);
        const double newValue = fInput::getValue("Enter new value:\n");
        // Updating + Sorted status tracking
        Node* loc = head;
        double prevValue;
        bool anomaly = false;
        for (unsigned int i = 1; i < locIndex; i++, loc = loc->link) {
            if (i == locIndex - 1)
                prevValue = loc->info;
            else
                if (!anomaly) anomaly = loc->info > loc->link->info;
        }
        loc->info = newValue;
        // Sorted status tracking
        if (isSorted)
            isSorted = locIndex == 1 ? nodesCount == 1 || loc->info <= loc->link->info : prevValue <= loc->info && (!loc->link || loc->info <= loc->link->info);
        else if (!anomaly) {
            if (locIndex != 1) anomaly = prevValue > loc->info;
            for (; loc->link; loc = loc->link) {
                if (!anomaly) anomaly = loc->info > loc->link->info;
                else break;
            }
            isSorted = !anomaly;
        }
        cout << "Value of node " << locIndex << " changed to " << newValue << ".\n";
    }

    // Also, utilized by List::sendNodesTo() to delete appended nodes in case of node creation failure
    void deleteNodeAtLocation(const bool systemCall = false, const unsigned int& deleteIndex = 0) {
        if (systemCall && (deleteIndex == 0 || deleteIndex > nodesCount)) return;
        if (!head) {
            if (!systemCall) cout << "No nodes to delete.\n";
            return;
        }
        // Setting index + Cancelling deletion
        if (!systemCall) printList();
        const unsigned int locIndex = systemCall ? deleteIndex : fInput::getUInt(true, "Enter node number to delete, or 0 to cancel deletion:\n", nodesCount);
        if (locIndex == 0) {
            cout << "Deletion canceled.\n";
            return;
        }
        // Deletion + Sorted status tracking
        Node* ptr = head; // Pointer to the node before to-be-deleted node. Also, to track sorted status
        bool anomaly = false;
        if (locIndex != 1) {
            if (!isSorted && locIndex != 2) anomaly = ptr->info > ptr->link->info;
            for (unsigned int i = 2; i < locIndex; i++) {
                ptr = ptr->link;
                if (!isSorted && !anomaly && i != locIndex - 1) anomaly = ptr->info > ptr->link->info;
            }
            Node* const doomed = ptr->link;
            ptr->link = ptr->link->link;
            delete doomed;
            if (!ptr->link) tail = ptr;
        } else {
            Node* const doomed = head;
            ptr = head = head->link;
            delete doomed;
            if (!head) tail = nullptr;
        }
        nodesCount--;
        // Sorted status tracking
        if (!isSorted && ptr) {
            for (; ptr->link; ptr = ptr->link) {
                if (!anomaly) anomaly = ptr->info > ptr->link->info;
                else break;
            }
        }
        if (!isSorted) isSorted = !anomaly; // Defensive check
        if (!systemCall) cout << "Node deleted.\n";
    }

    // Also, utilized by ListUtilities::nodeSender()
    void deleteNodesWithValue(const bool systemCall = false, const double& deleteValue = 0.0) {
        if (!head) {
            if (!systemCall) cout << "No nodes to delete.\n";
            return;
        }
        // Setting index + Cancelling deletion
        const double value = systemCall ? deleteValue : fInput::getValue("Enter value to delete (all nodes with this value will be deleted):\n");
        if (!systemCall && fInput::getYesNo("Are you sure you want to delete all nodes with value " + to_string(value) + "?: (y/n)\n") == "n") {
            cout << "Deletion canceled.\n";
            return;
        }
        // Deletion of head nodes
        unsigned int deleteCount = 0;
        Node* ptr = head;
        while (head && head->info == value) {
            Node* const doomed = head;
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
                Node* const doomed = ptr->link;
                ptr->link = ptr->link->link;
                delete doomed;
                if (!ptr->link) tail = ptr;
                nodesCount--;
                deleteCount++;
            } else {
                if (!isSorted && !anomaly) anomaly = ptr->info > ptr->link->info;
                ptr = ptr->link;
            }
        }
        if (!isSorted) isSorted = !anomaly;
        if (!systemCall) cout << deleteCount << " nodes with value " << value << " found and deleted.\n";
    }

    // Sends nodes to other lists. Utilized by ListUtilities::[nodeSender(), listMerger(), listDuplicator()]
    bool sendNodesTo(List& target, const bool sendAll = true, const double& sendValue = 0.0) const {
        unsigned int sentNodes = 0;
        for (const Node* ptr = head; ptr; ptr = ptr->link) {
            if (!sendAll && ptr->info != sendValue) continue;
            if (!target.insertNode(false, true, true, ptr->info)) { // Rollback in case of node creation failure 
                const unsigned int currentNodesCount = target.getNodesCount();
                for (unsigned int i = 0; i < sentNodes; i++) target.deleteNodeAtLocation(true, currentNodesCount - sentNodes + 1);
                return false;
            }
            sentNodes++;
        }
        return true;
    }

};

// Owns List objects and manages their lifecycle and persistence.
// Provides list selection for ListUtilities and Operator.
class System {

    // Database
    map<string, List*> vault;

    // Multi-state-ready Settings
    map<string, unsigned int> settings = {
        {"Auto Save", 0},
        {"Auto Load", 0}
    };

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
    // Rejects files that are empty, invalidly formatted, or contain unknown/duplicate/missing key or NaN/non-UInt/out-of-range value.
    // Utilized by System constructor
    bool settingsLoader() {
        const string settingscsv = "MLLM_settings.csv";
        error_code ec;
        if (!filesystem::exists(settingscsv, ec)) {
            if (ec) return false;
            return true;
        }
        if (filesystem::file_size(settingscsv, ec) == 0) return false;
        ifstream saveF(settingscsv);
        if (!saveF.is_open()) return false;
        map<string, unsigned int> tempSettings;
        string line;
        unsigned int settingValue, itemsCount = 0;
        while (true) {
            if (!fInput::getline(saveF, line)) break;
            const string::size_type commaP = line.find(',');
            if (commaP == string::npos) return false;
            const string setting = line.substr(0, commaP);
            if (settings.find(setting) == settings.end() || tempSettings.find(setting) != tempSettings.end()) return false;
            if (!fInput::isUInteger(line.substr(commaP + 1), settingValue) || settingValue > 1) return false;
            try {
                tempSettings.emplace(setting, settingValue);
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
            << "\t            Mega Linked List Manager v1.9.0\n"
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

    // Selects a list to operate on.
    // Utilized by ListUtilities::[nodeSender(), listMerger(), listDuplicator()] and Operator::listMenu()
    List* listSelector(const bool selectTwoLists = false, const string& prompt = "Enter list name to select:\n") const {
        if (vault.size() < (selectTwoLists ? 2 : 1)) {
            cout << (selectTwoLists ? "Less than 2 lists available. Create at least 2 lists" : "No lists available. Create a list") << " first.\n";
            return nullptr;
        }
        listsPrinter();
        map<string, List*>::const_iterator it;
        cout << prompt;
        get_name: it = vault.find(fInput::getCleanName());
        if (it == vault.end()) {
            cout << "Invalid input. Enter an existing list name:\n";
            goto get_name;
        }
        cout << "List \"" << it->first << "\" selected.\n";
        return it->second;
    }

    // Utilized by ListUtilities::[nodeSender(), listMerger()]
    List* listSelectorSecond(const List* const firstList, const string& prompt = "Enter another list name to select:\n") const {
        if (vault.size() < 2) {
            cout << "Less than 2 lists available. Create at least 2 lists first.\n";
            return nullptr;
        }
        listsPrinter();
        map<string, List*>::const_iterator it;
        cout << prompt;
        get_name: it = vault.find(fInput::getCleanName());
        if (it == vault.end()) {
            cout << "Invalid input. Enter an existing list name:\n";
            goto get_name;
        }
        if (firstList == it->second) {
            cout << "This list is already selected. Enter another list name:\n";
            goto get_name;
        }
        cout << "List \"" << it->first << "\" selected.\n";
        return it->second;
    }

    // Also, utilized by ListUtilities::[listMerger(), listDuplicator()]
    List* listCreator(const bool systemCall = false) {
        cout << "Enter name of new list:\n";
        get_name: string newName = fInput::getCleanName();
        if (vault.find(newName) != vault.end()) {
            cout << "A list with this name already exists. Enter another name:\n";
            goto get_name;
        }
        List* newList = nullptr;
        try {
            newList = new List(newName, systemCall);
            vault.emplace(newList->getName(), newList);
        } catch (const initializer_error&) {
            cout << "User initialization failed. Can't create list.\n";
            return nullptr;
        } catch (const bad_alloc&) {
            delete newList;
            cout << "Memory allocation failed. Can't create list.\n";
            return nullptr;
        }
        return newList;
    }

    // Also, utilized by ListUtilities::[listMerger(), listDuplicator()]
    void listDeleter(const bool systemCall = false, const string& listToDelete = "") {
        if (!systemCall) {
            if (vault.empty()) {
                cout << "No lists to delete.\n";
                return;
            }
            listsPrinter();
            const string input = fInput::getCleanName("Enter list name to delete:\n");
            auto it = vault.find(input);
            if (it == vault.end()) { // Not forcing an existing name
                cout << "List \"" << input << "\" not found.\n";
                return;
            }
            const string toDelete = it->first;
            if (fInput::getYesNo("Are you sure you want to delete list \"" + toDelete + "\"?: (y/n)\n") == "n") {
                cout << "List \"" << toDelete << "\" deletion discarded.\n";
                return;
            }
            delete it->second;
            vault.erase(it);
            cout << "List \"" << toDelete << "\" deleted.\n";
        } else {
            auto it = vault.find(listToDelete);
            if (it == vault.end()) return; // Defensive
            delete it->second;
            vault.erase(it);
        }
    }

    void listRenamer(List& list) {
        string oldName = list.getName();
        // Getting new name
        cout << "What name do you want to change the current name \"" << oldName << "\" to?:\n";
        get_name: string newName = fInput::getCleanName();
        if (vault.find(newName) != vault.end()) {
            cout << (newName == oldName ? "This is the current name" : "A list with this name already exists") << ". Enter another name:\n";
            goto get_name;
        }
        // Renaming + Updating vault
        list.renameList(newName);
        auto it = vault.find(oldName);
        try {
            vault.emplace(newName, it->second);
        } catch (const bad_alloc&) {
            list.renameList(oldName);
            cout << "Failed to change list name.\n";
            return;
        }
        vault.erase(it);
        cout << "Name changed to \"" << newName << "\".\n";
    }

    // Prints current settings to Operator::settingsMenu()
    unsigned int settingsPrinter() const {
        unsigned int i = 0;
        for (const auto& [settingName, settingValue] : settings)
            cout << '\t' << ++i << ". " << settingName << ": " << (settingValue == 1 ? "On" : "Off") << '\n';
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

    // Saves lists to CSV file.
    // Also, utilized by System destructor
    bool vaultSaver(const bool systemCall = false) const {
        const string savecsv = "MLLM_vault.csv", savetmp = "MLLM_vault.tmp";
        error_code ec;
        auto badSave = [&](bool fs = false) {
            filesystem::remove(savetmp, ec);
            if (!systemCall) cout << (fs ? ec.message() + ". " : "") << "Save failed.\n";
            return false;
        };
        // Previous save file protection
        if (!systemCall && filesystem::exists(savecsv, ec)) {
            if (ec) return badSave(true);
            if (fInput::getYesNo("Do you want to overwrite existing save file?: (y/n)\n") == "n") {
                cout << "Save canceled.\n";
                return true;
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
                if (systemCall || fInput::getYesNo("Write failed. Do you want to save partial data?: (y/n)\n") == "n") {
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
        if (!systemCall) cout << "Save to file \"" << savecsv << (saveError ? "\" with partial data " : "\" ") << "complete.\n";
        return !saveError;
    }

    // Fault-tolerant Load from CSV file.
    // Also, utilized by System constructor
    bool vaultLoader(const bool systemCall = false) {
        // Current lists protection
        if (!systemCall && !vault.empty() && fInput::getYesNo("Loading will overwrite current lists. Do you want to continue?: (y/n)\n") == "n") {
            cout << "Load canceled.\n";
            return true;
        }
        // Opening save file
        const string savecsv = "MLLM_vault.csv";
        error_code ec;
        auto badLoad = [&](bool fs = false) {
            if (!systemCall) cout << (fs ? ec.message() : "Can't open save file") << ". Load failed.\n";
            return false;
        };
        if (!filesystem::exists(savecsv, ec)) {
            if (ec) return badLoad(true);
            if (!systemCall) cout << "File \"" << savecsv << "\" not found.\n";
            return true;
        }
        ifstream saveF(savecsv);
        if (!saveF.is_open()) return badLoad();
        if (filesystem::file_size(savecsv, ec) == 0) {
            if (ec) return badLoad(true);
            if (!systemCall) cout << "Save file is empty. Load complete.\n";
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
                if (!fInput::getline(saveF, line)) break;
            } catch (const input_error&) {
                for (auto& pair : tempVault) delete pair.second;
                throw;
            }
            if (!fInput::cleanString(line)) { eIncrement(badLineE); continue; }
            // Empty list creation
            string::size_type commaP = line.find(',');
            string name = commaP == string::npos ? line : line.substr(0, commaP);
            if (!fInput::cleanString(name)) { eIncrement(badLineE); continue; }
            if (tempVault.find(name) != tempVault.end()) { eIncrement(duplicateE); continue; }
            List* newList = nullptr;
            try {
                newList = new List(name, true);
                tempVault.emplace(name, newList);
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
            if (!systemCall) cout << "Load " << (full ? "" : "with partial data ") << "complete.\n";
            return full;
        };
        if (badLineE == 0 && duplicateE == 0 && badAllocE == 0) return updateVault(true);
        if (systemCall) {
            for (auto& pair : tempVault) delete pair.second;
            return false;
        }
        cout << "\nEncountered issues during load:\n";
        if (badLineE != 0) cout << "\t" << (eOverflow && badLineE == numeric_limits<unsigned int>::max() ? "Over " : "") << badLineE << " line" << (badLineE != 1 ? "s" : "") << " in save file with invalid format (line" << (badLineE != 1 ? "s" : "") << " skipped)\n";
        if (duplicateE != 0) cout << "\t" << (eOverflow && duplicateE == numeric_limits<unsigned int>::max() ? "Over " : "") << duplicateE << " duplicate list name" << (duplicateE != 1 ? "s" : "") << " (first occurrence kept, later duplicates skipped)\n";
        if (badAllocE != 0) cout << "\t" << (eOverflow && badAllocE == numeric_limits<unsigned int>::max() ? "Over " : "") << badAllocE << " list/node memory allocation error" << (badAllocE != 1 ? "s (lists" : " (list") << " skipped)\n";
        if (fInput::getYesNo("\nDo you want to load partial data?: (y/n)\n") == "y") return updateVault(false);
        for (auto& pair : tempVault) delete pair.second;
        cout << "Load with partial data canceled.\n";
        return false;
    }

};

// Performs multi-list operations.
class ListUtilities {

    public:

    // Sends all nodes or all nodes with specific value from one list to another in two modes, and optionally deletes sent nodes
    static void nodeSender(System& system) {
        // Getting which nodes to send
        List* const firstList = system.listSelector(true, "Enter sender list name to select:\n");
        if (!firstList) return;
        List* const secondList = system.listSelectorSecond(firstList, "Enter taker list name to select:\n");
        cout<< "\nHow do you want to send nodes?\n\n"
            << "\t1. Send all nodes\n"
            << "\t2. Send all nodes with a value\n\n";
        const unsigned int menuNumber = fInput::getUInt(true, "Enter corresponding number, or 0 to cancel:\n", 2);
        if (menuNumber == 0) {
            cout << "Send canceled.\n";
            return;
        }
        const double sendValue = menuNumber == 1 ? 0 : fInput::getValue("Enter the value to send:\n");
        // Sending nodes
        if (!firstList->sendNodesTo(*secondList, menuNumber == 1, sendValue)) {
            cout << "Send failed.\n";
            return;
        }
        // Sent nodes deletion
        const bool deleteSent = fInput::getYesNo("Do you want to delete sent nodes from sender list?: (y/n)\n") == "y";
        if (deleteSent) menuNumber == 1 ? firstList->resetList(true) : firstList->deleteNodesWithValue(true, sendValue);
        cout << "Requested nodes sent" << (deleteSent ? ", and deleted from sender list.\n" : ".\n");
    }

    // Merges 2 lists in different styles
    static void listMerger(System& system) {
        List* const firstList = system.listSelector(true);
        if (!firstList) return;
        List* const secondList = system.listSelectorSecond(firstList);
        cout<< "\nHow do you want to merge?\n\n"
            << "\t1. Merge to new list (\"" << firstList->getName() << "\" nodes first)\n"
            << "\t2. Merge to new list (\"" << secondList->getName() << "\" nodes first)\n"
            << "\t3. Merge to new list and sort\n"
            << "\t4. Merge to \"" << firstList->getName() << "\" and delete \"" << secondList->getName() << "\"\n"
            << "\t5. Merge to \"" << secondList->getName() << "\" and delete \"" << firstList->getName() << "\"\n\n";
        const unsigned int menuNumber = fInput::getUInt(true, "Enter corresponding number, or 0 to cancel:\n", 5);
        if (menuNumber == 0) {
            cout << "Merge canceled.\n";
            return;
        }
        cout << "Starting merge..." << endl;
        if (menuNumber <= 3) {
            // New list creation
            List* const mergedList = system.listCreator(true);
            if (!mergedList) goto fail;
            // Merging to new list
            if (menuNumber == 1) {
                if (!firstList->sendNodesTo(*mergedList) || !secondList->sendNodesTo(*mergedList)) goto fail_dl;
            } else {
                if (!secondList->sendNodesTo(*mergedList) || !firstList->sendNodesTo(*mergedList)) goto fail_dl;
                if (menuNumber == 3) mergedList->sortList(true);
            }
            cout << "Merged list \"" << mergedList->getName() << "\" created from lists \"" << firstList->getName() << "\" and \"" << secondList->getName() << "\".\n";
            // Original lists deletion
            if (fInput::getYesNo("Do you want to delete original lists?: (y/n)\n") == "y") {
                system.listDeleter(true, firstList->getName());
                system.listDeleter(true, secondList->getName());
                cout << "Original lists deleted.\n";
            }
            return;
            fail_dl: system.listDeleter(true, mergedList->getName());
        } else {
            if (menuNumber == 4) {
                if (!secondList->sendNodesTo(*firstList)) goto fail;
                system.listDeleter(true, secondList->getName());
                cout << "Merged both lists to \"" << firstList->getName() << "\".\n";
            } else {
                if (!firstList->sendNodesTo(*secondList)) goto fail;
                system.listDeleter(true, firstList->getName());
                cout << "Merged both lists to \"" << secondList->getName() << "\".\n";
            }
            return;
        }
        fail: cout << "Merge failed.\n";
    }

    static void listDuplicator(System& system) {
        const List* const firstList = system.listSelector();
        if (!firstList) return;
        List* const dupList = system.listCreator(true);
        if (!dupList) goto fail;
        if (!firstList->sendNodesTo(*dupList)) goto fail_dl;
        cout << "List \"" << dupList->getName() << "\" created as duplicate of \"" << firstList->getName() << "\".\n";
        return;
        fail_dl: system.listDeleter(true, dupList->getName());
        fail: cout << "Duplication failed.\n";
    }

};

// Manages application lifetime.
// Displays menus and calls corresponding System, List and ListUtilities operations.
class Operator {

    System& system;

    Operator() : system(System::getInstance()) {}

    // Various List operations
    void listMenu(List& list) const {
        while (true) {
            cout<< "\n\t\t== List \"" << list.getName() << "\" Menu ==\n\n"
                << "What do you wish to do?\n\n"
                << "\t 1. View list name\n"
                << "\t 2. View list type\n"
                << "\t 3. View list\n"
                << "\t 4. View nodes\n"
                << "\t 5. View nodes count\n"
                << "\t 6. View nodes sum\n"
                << "\t 7. View nodes average\n"
                << "\t 8. View nodes with highest value\n"
                << "\t 9. View nodes with lowest value\n"
                << "\t10. View sorted status\n"
                << "\t11. Change list name\n"
                << "\t12. Search list\n"
                << "\t13. Sort list\n"
                << "\t14. Reverse list\n"
                << "\t15. Insert node at location\n"
                << "\t16. Insert node at beginning\n"
                << "\t17. Insert node at end\n"
                << "\t18. Insert node at sorted list\n"
                << "\t19. Update node value\n"
                << "\t20. Delete node at location\n"
                << "\t21. Delete nodes with value\n"
                << "\t22. Reset list\n"
                << "\t 0. Go back\n\n";
            const unsigned int menuNumber = fInput::getUInt(true, "Enter corresponding number:\n", 22);
            switch (menuNumber) {
                case 1: list.getName(true); break;
                case 2: list.printType(); break;
                case 3: list.printList(); break;
                case 4: list.printNodes(); break;
                case 5: list.getNodesCount(true); break;
                case 6: list.getSum(true); break;
                case 7: list.printAverage(); break;
                case 8: list.printExtremeValue(true); break;
                case 9: list.printExtremeValue(false); break;
                case 10: list.printSortedStatus(); break;
                case 11: system.listRenamer(list); break;
                case 12: list.searchList(); break;
                case 13: list.sortList(); break;
                case 14: list.reverseList(); break;
                case 15: list.insertNode(); break;
                case 16: list.insertNode(true); break;
                case 17: list.insertNode(false, true); break;
                case 18: list.insertNodeAtSortedList(); break;
                case 19: list.updateNode(); break;
                case 20: list.deleteNodeAtLocation(); break;
                case 21: list.deleteNodesWithValue(); break;
                case 22: list.resetList(); break;
                case 0: default: return;
            }
        }
    }

    // Multi-List operations
    void utilitiesMenu() const {
        while (true) {
            cout<< "\n\t\t== List Utilities Menu ==\n\n"
                << "What do you wish to do?\n\n"
                << "\t 1. Merge 2 lists\n"
                << "\t 2. Duplicate a list\n"
                << "\t 3. Send nodes from a list to another\n"
                << "\t 0. Go back\n\n";
            const unsigned int menuNumber = fInput::getUInt(true, "Enter corresponding number:\n", 3);
            switch (menuNumber) {
                case 1: ListUtilities::listMerger(system); break;
                case 2: ListUtilities::listDuplicator(system); break;
                case 3: ListUtilities::nodeSender(system); break;
                case 0: default: return;
            }
        }
    }

    // Operates System settings-change functionality
    void settingsMenu() const {
        while (true) {
            cout<< "\n\t\t== System Settings ==\n\n"
                << "Which setting do you wish to change?\n\n";
            const unsigned int menuNumber = fInput::getUInt(true, "\t0. Go back\n\nEnter corresponding number:\n", system.settingsPrinter());
            if (menuNumber == 0) break;
            if (system.settingsChanger(menuNumber))
                cout << "Setting changed.\n";
            else
                cout << "Setting change failed.\n";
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

    void mainMenu() const {
        while (true) {
            cout<< "\n\t\t== Main Menu ==\n\n"
                << "What do you wish to do?\n\n"
                << "\t 1. Create a list\n"
                << "\t 2. View current lists\n"
                << "\t 3. View and modify a list\n"
                << "\t 4. Delete a list\n"
                << "\t 5. Multi-list operations\n"
                << "\t 6. Save lists\n"
                << "\t 7. Load lists\n"
                << "\t 8. Settings\n"
                << "\t 9. About\n"
                << "\t 0. Exit application\n\n";
            const unsigned int menuNumber = fInput::getUInt(true, "Enter corresponding number:\n", 9);
            switch (menuNumber) {
                case 1: system.listCreator(); break;
                case 2: system.listsPrinter(); break;
                case 3: if (List* passedList = system.listSelector(); passedList) listMenu(*passedList); break;
                case 4: system.listDeleter(); break;
                case 5: utilitiesMenu(); break;
                case 6: system.vaultSaver(); break;
                case 7: system.vaultLoader(); break;
                case 8: settingsMenu(); break;
                case 9: system.about(); break;
                case 0: default:
                    if (fInput::getYesNo("Are you sure you want to exit Mega Linked List Manager?: (y/n)\n") == "y") {
                        cout << "\n\tGoodbye. See you soon.\n";
                        return;
                    }
            }
        }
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