
#include <iostream>
#include <string>
using namespace std;

// Passenger structure
struct Passenger {
    int id;
    string name;
    string flight;
    int priority;
};

// Node structure
struct Node {
    Passenger data;
    Node* next;

    Node(Passenger p) {
        data = p;
        next = nullptr;
    }
};

// Queue using Linked List
class PassengerQueue {
private:
    Node* first;
    Node* last;
    int count;

public:
    PassengerQueue() {
        first = nullptr;
        last = nullptr;
        count = 0;
    }

    // Insert passenger
    void enqueue(Passenger p) {
        Node* newNode = new Node(p);

        if (last == nullptr) {
            first = last = newNode;
        } else {
            last->next = newNode;
            last = newNode;
        }

        count++;
        cout << p.name << " added to queue.\n";
    }

    // Remove passenger
    void dequeue() {
        if (first == nullptr) {
            cout << "Queue is empty!\n";
            return;
        }

        Node* temp = first;

        cout << "Removed Passenger: "
             << temp->data.name << endl;

        first = first->next;

        if (first == nullptr) {
            last = nullptr;
        }

        delete temp;
        count--;
    }

    // Show front passenger
    void front() {
        if (first == nullptr) {
            cout << "Queue is empty!\n";
        } else {
            cout << "Front Passenger: "
                 << first->data.name << endl;
        }
    }

    // Show rear passenger
    void rear() {
        if (last == nullptr) {
            cout << "Queue is empty!\n";
        } else {
            cout << "Rear Passenger: "
                 << last->data.name << endl;
        }
    }

    // Show queue size
    int size() {
        return count;
    }

    // Display all passengers
    void display() {
        if (first == nullptr) {
            cout << "Queue is empty!\n";
            return;
        }

        Node* current = first;

        cout << "\nPassenger Queue:\n";

        while (current != nullptr) {
            cout << "ID: " << current->data.id
                 << " | Name: " << current->data.name
                 << " | Flight: " << current->data.flight
                 << " | Priority: " << current->data.priority
                 << endl;

            current = current->next;
        }
    }

    // Display front, rear and size
    void showFrontRearSize() {
        front();
        rear();
        cout << "Queue Size: " << size() << endl;
    }

    // Check whether queue is empty
    bool isEmpty() {
        return first == nullptr;
    }

    // Free memory
    ~PassengerQueue() {
        while (first != nullptr) {
            Node* temp = first;
            first = first->next;
            delete temp;
        }
    }
};

int main() {

    cout << "====================================\n";
    cout << "     AIRPORT CHECK-IN COUNTER\n";
    cout << "====================================\n\n";

    PassengerQueue q;

    // Passenger records
    Passenger passengers[8] = {
        {1, "Ali", "PK301", 65},
        {2, "Ahmed", "PK302", 70},
        {3, "Sara", "PK303", 75},
        {4, "Ayesha", "PK304", 60},
        {5, "Usman", "PK305", 80},
        {6, "Hassan", "PK306", 55},
        {7, "Fatima", "PK307", 85},
        {8, "Bilal", "PK308", 68}
    };

    // Add all passengers
    cout << "Adding Passengers:\n";

    for (int i = 0; i < 8; i++) {
        q.enqueue(passengers[i]);
    }

    // Display initial queue
    q.display();

    cout << "\nInitial Queue Information:\n";
    q.showFrontRearSize();

    // Remove first three passengers
    cout << "\nRemoving First Three Passengers:\n";

    for (int i = 0; i < 3; i++) {
        q.dequeue();
    }

    // Display updated queue
    cout << "\nUpdated Passenger Queue:\n";
    q.display();

    cout << "\nUpdated Queue Information:\n";
    q.showFrontRearSize();

    // Empty queue test
    cout << "\nEmpty Queue Test:\n";

    while (!q.isEmpty()) {
        q.dequeue();
    }

    q.display();

    cout << "\n====================================\n";
    cout << "          PROGRAM ENDED\n";
    cout << "====================================\n";

    return 0;
}
