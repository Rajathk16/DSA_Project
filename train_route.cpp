#include <iostream>
#include <string>
using namespace std;

// Node structure for each station
struct Node {
    string station;
    Node* next;
};

// Class to manage the train route
class TrainRoute {
private:
    Node* head;

public:
    TrainRoute() {
        head = nullptr;
    }

    ~TrainRoute() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // --------------------- INSERT OPERATIONS ---------------------

    // 1. Insert at end
    void insertEnd(string name) {
        Node* newNode = new Node{name, nullptr};

        if (!head) {
            head = newNode;
            return;
        }

        Node* temp = head;
        while (temp->next)
            temp = temp->next;

        temp->next = newNode;
    }

    // 2. Insert at beginning
    void insertBeginning(string name) {
        Node* newNode = new Node{name, head};
        head = newNode;
    }

    // 3. Insert at specific position
    void insertAtPosition(string name, int pos) {
        Node* newNode = new Node{name, nullptr};

        if (pos == 1) {
            newNode->next = head;
            head = newNode;
            return;
        }

        Node* temp = head;
        for (int i = 1; i < pos - 1 && temp; i++)
            temp = temp->next;

        if (!temp) {
            cout << "Invalid position!" << endl;
            return;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }

    // --------------------- DELETE OPERATIONS ---------------------

    // 1. Delete first station
    void deleteBeginning() {
        if (!head) {
            cout << "Route is empty!" << endl;
            return;
        }

        Node* del = head;
        head = head->next;
        delete del;

        cout << "First station deleted.\n";
    }

    // 2. Delete last station
    void deleteEnd() {
        if (!head) {
            cout << "Route is empty!" << endl;
            return;
        }

        if (!head->next) {
            delete head;
            head = nullptr;
            cout << "Last station deleted.\n";
            return;
        }

        Node* temp = head;
        while (temp->next->next)
            temp = temp->next;

        delete temp->next;
        temp->next = nullptr;

        cout << "Last station deleted.\n";
    }

    // 3. Delete station by name
    void deleteByName(string name) {
        if (!head) {
            cout << "Route is empty!" << endl;
            return;
        }

        if (head->station == name) {
            Node* del = head;
            head = head->next;
            delete del;
            cout << "Station deleted.\n";
            return;
        }

        Node* temp = head;
        while (temp->next && temp->next->station != name)
            temp = temp->next;

        if (!temp->next) {
            cout << "Station not found!" << endl;
            return;
        }

        Node* del = temp->next;
        temp->next = temp->next->next;
        delete del;

        cout << "Station deleted.\n";
    }

    // --------------------- DISPLAY ROUTE ---------------------

    void displayRoute() {
        if (!head) {
            cout << "No stations in the route!" << endl;
            return;
        }

        Node* temp = head;
        cout << "\nTrain Route: ";
        while (temp) {
            cout << temp->station;
            if (temp->next) cout << " -> ";
            temp = temp->next;
        }
        cout << endl;
    }

    // --------------------- COUNT STATIONS ---------------------

    void countStations() {
        int count = 0;
        Node* temp = head;

        while (temp) {
            count++;
            temp = temp->next;
        }

        cout << "\nTotal Stations: " << count << endl;
    }
};

// --------------------- MAIN PROGRAM ---------------------

int main() {
    TrainRoute route;
    int choice, pos;
    string name;

    while (true) {
        cout << "\n--- Train Route System ---\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Insert at end\n";
        cout << "3. Insert at position\n";
        cout << "4. Delete beginning\n";
        cout << "5. Delete end\n";
        cout << "6. Delete by station name\n";
        cout << "7. Display route\n";
        cout << "8. Count stations\n";
        cout << "9. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;
        cin.ignore(); // Ignore the newline character left in the buffer

        switch (choice) {
            case 1:
                cout << "Enter station name: ";
                getline(cin, name);
                route.insertBeginning(name);
                break;

            case 2:
                cout << "Enter station name: ";
                getline(cin, name);
                route.insertEnd(name);
                break;

            case 3:
                cout << "Enter station name: ";
                getline(cin, name);
                cout << "Enter position: ";
                cin >> pos;
                route.insertAtPosition(name, pos);
                break;

            case 4:
                route.deleteBeginning();
                break;

            case 5:
                route.deleteEnd();
                break;

            case 6:
                cout << "Enter station name to delete: ";
                getline(cin, name);
                route.deleteByName(name);
                break;

            case 7:
                route.displayRoute();
                break;

            case 8:
                route.countStations();
                break;

            case 9:
                return 0;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }
}