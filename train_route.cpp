#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

struct Station {
    string name;
    Station* prev;
    Station* next;
};

Station* head = nullptr;
Station* tail = nullptr;

void addAtBeginning(const string& name) {
    Station* newNode = new Station{ name, nullptr, head };
    if (head == nullptr) {
        head = tail = newNode;
    } else {
        head->prev = newNode;
        head = newNode;
    }
}

void addAtEnd(const string& name) {
    Station* newNode = new Station{ name, tail, nullptr };
    if (head == nullptr) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

void insertAfter(const string& afterName, const string& newName) {
    Station* current = head;
    while (current != nullptr && current->name != afterName) current = current->next;
    if (current == nullptr) {
        cout << "[Warning] Station '" << afterName << "' not found.\n";
        return;
    }
    Station* newNode = new Station{ newName, current, current->next };
    if (current->next != nullptr) current->next->prev = newNode; else tail = newNode;
    current->next = newNode;
}

void removeStation(const string& name) {
    Station* current = head;
    while (current != nullptr && current->name != name) current = current->next;
    if (current == nullptr) {
        cout << "[Warning] Station '" << name << "' not found.\n";
        return;
    }
    if (current == head) {
        head = head->next;
        if (head) head->prev = nullptr; else tail = nullptr;
    } else if (current == tail) {
        tail = tail->prev;
        if (tail) tail->next = nullptr;
    } else {
        current->prev->next = current->next;
        current->next->prev = current->prev;
    }
    delete current;
}

void removeAtBeginning() {
    if (head == nullptr) {
        cout << "[Warning] No stations to remove at beginning.\n";
        return;
    }
    Station* tmp = head;
    head = head->next;
    if (head) head->prev = nullptr; else tail = nullptr;
    delete tmp;
}

void removeAtEnd() {
    if (tail == nullptr) {
        cout << "[Warning] No stations to remove at end.\n";
        return;
    }
    Station* tmp = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr; else head = nullptr;
    delete tmp;
}

void removeAtPosition(int pos) {
    if (pos < 0) {
        cout << "[Warning] Invalid position.\n";
        return;
    }
    Station* cur = head;
    int i = 0;
    while (cur != nullptr && i < pos) { cur = cur->next; ++i; }
    if (cur == nullptr) {
        cout << "[Warning] Position " << pos << " out of range.\n";
        return;
    }
    if (cur == head) { removeAtBeginning(); return; }
    if (cur == tail) { removeAtEnd(); return; }
    cur->prev->next = cur->next;
    cur->next->prev = cur->prev;
    delete cur;
}

int countStations() {
    int cnt = 0;
    for (Station* cur = head; cur != nullptr; cur = cur->next) ++cnt;
    return cnt;
}

void displayRouteForward() {
    cout << "Forward: ";
    for (Station* cur = head; cur != nullptr; cur = cur->next) {
        cout << cur->name;
        if (cur->next) cout << " -> ";
    }
    cout << "\n";
}

void displayRouteBackward() {
    cout << "Backward: ";
    for (Station* cur = tail; cur != nullptr; cur = cur->prev) {
        cout << cur->name;
        if (cur->prev) cout << " -> ";
    }
    cout << "\n";
}

void deleteAllStations() {
    Station* cur = head;
    while (cur != nullptr) {
        Station* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head = tail = nullptr;
}

void printHeader(const string& title) {
    cout << "========================================\n";
    cout << title << "\n";
    cout << "========================================\n";
}

int main() {
    printHeader("Train Route Interactive Demo");

    string line;

    // Require the user to create the very first station before other operations
    while (head == nullptr) {
        cout << "No stations exist. Please create the first station (required) or type 'exit' to quit: ";
        if (!getline(cin, line)) {
            cout << "Exiting. Goodbye!\n";
            return 0;
        }
        if (line == "exit" || line == "quit") {
            cout << "Exiting. Goodbye!\n";
            return 0;
        }
        if (!line.empty()) {
            addAtEnd(line);
            cout << "Created station '" << line << "' as the first station.\n";
            displayRouteForward();
            break;
        }
    }
    while (true) {
        cout << "\nChoose an action:\n";
        cout << " 1) Add station at end\n";
        cout << " 2) Add station at beginning\n";
        cout << " 3) Insert after station\n";
        cout << " 4) Remove station by name\n";
        cout << " 5) Remove at beginning\n";
        cout << " 6) Remove at end\n";
        cout << " 7) Remove at position (1-based)\n";
        cout << " 8) Display route (forward/backward)\n";
        cout << " 9) Show station count\n";
        cout << " 0) Exit\n";
        cout << "Choice: ";
        if (!getline(cin, line)) break;
        int choice = -1;
        try { choice = stoi(line); } catch (...) { cout << "Invalid choice.\n"; continue; }

        if (choice == 0) break;

        string name, afterName;
        int pos = -1;
        switch (choice) {
            case 1:
                cout << "Enter station name to add at end: ";
                getline(cin, name);
                if (!name.empty()) addAtEnd(name);
                displayRouteForward();
                break;
            case 2:
                cout << "Enter station name to add at beginning: ";
                getline(cin, name);
                if (!name.empty()) addAtBeginning(name);
                displayRouteForward();
                break;
            case 3:
                cout << "Insert after which station (name): ";
                getline(cin, afterName);
                cout << "Enter new station name: ";
                getline(cin, name);
                if (!afterName.empty() && !name.empty()) insertAfter(afterName, name);
                displayRouteForward();
                break;
            case 4:
                cout << "Enter station name to remove: ";
                getline(cin, name);
                if (!name.empty()) removeStation(name);
                displayRouteForward();
                break;
            case 5:
                removeAtBeginning();
                displayRouteForward();
                break;
            case 6:
                removeAtEnd();
                displayRouteForward();
                break;
            case 7:
                cout << "Enter position to remove (1-based): ";
                getline(cin, line);
                try { pos = stoi(line); } catch (...) { pos = -1; }
                if (pos > 0) removeAtPosition(pos - 1);
                else cout << "Invalid position.\n";
                displayRouteForward();
                break;
            case 8:
                displayRouteForward();
                displayRouteBackward();
                break;
            case 9:
                cout << "Stations: " << countStations() << "\n";
                break;
            default:
                cout << "Unknown choice.\n";
        }
    }

    deleteAllStations();
    cout << "Exiting. Goodbye!\n";
    return 0;
}
