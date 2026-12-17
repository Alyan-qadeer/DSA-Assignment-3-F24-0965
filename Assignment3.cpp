
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ==========================================
// ASSIGNMENT 3: AIRPORT CHECK-IN COUNTER
// Student: Alyan Qadeer
// Roll Number: F24-0965
// ==========================================

// Personalized Parameters
const int RR = 65;
const int T = 6;
const int U = 5;
const int N = 8;

const int EXISTING_ID = 6502;
const int MISSING_ID = 6500;
const int VIP_ID = 6599;

// ==========================================
// PASSENGER STRUCTURE
// ==========================================

struct Passenger {
    int id;
    string name;
    string flight;
    int priority;
};

// Display one passenger
void displayPassenger(Passenger p) {
    cout << "ID: " << p.id
         << " | Name: " << p.name
         << " | Flight: " << p.flight
         << " | Priority: " << p.priority << endl;
}

// ==========================================
// PART 1: QUEUE USING LINKED LIST
// ==========================================

struct QueueNode {
    Passenger data;
    QueueNode* next;

    QueueNode(Passenger p) {
        data = p;
        next = nullptr;
    }
};

class PassengerQueue {
private:
    QueueNode* first;
    QueueNode* last;
    int count;

public:
    PassengerQueue() {
        first = nullptr;
        last = nullptr;
        count = 0;
    }

    // Insert passenger at rear
    void enqueue(Passenger p) {
        QueueNode* newNode = new QueueNode(p);

        if (last == nullptr) {
            first = last = newNode;
        } else {
            last->next = newNode;
            last = newNode;
        }

        count++;
        cout << p.name << " added to queue.\n";
    }

    // Remove passenger from front
    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return;
        }

        QueueNode* temp = first;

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
        if (isEmpty()) {
            cout << "Queue is empty!\n";
        } else {
            cout << "Front Passenger: "
                 << first->data.name << endl;
        }
    }

    // Show rear passenger
    void rear() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
        } else {
            cout << "Rear Passenger: "
                 << last->data.name << endl;
        }
    }

    // Check empty queue
    bool isEmpty() {
        return first == nullptr;
    }

    // Return queue size
    int size() {
        return count;
    }

    // Display queue
    void display() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return;
        }

        QueueNode* current = first;

        while (current != nullptr) {
            displayPassenger(current->data);
            current = current->next;
        }
    }

    // Display front, rear and size
    void showInformation() {
        front();
        rear();
        cout << "Queue Size: " << size() << endl;
    }

    // Destructor
    ~PassengerQueue() {
        while (first != nullptr) {
            QueueNode* temp = first;
            first = first->next;
            delete temp;
        }
        last = nullptr;
    }
};

// ==========================================
// PART 2: PRIORITY QUEUE
// SORTED LINKED LIST
// ==========================================

struct PriorityNode {
    Passenger data;
    PriorityNode* next;

    PriorityNode(Passenger p) {
        data = p;
        next = nullptr;
    }
};

class PriorityQueue {
private:
    PriorityNode* head;

public:
    PriorityQueue() {
        head = nullptr;
    }

    // Insert in ascending priority order.
    // Equal priorities keep earlier arrival first.
    void insert(Passenger p) {
        PriorityNode* newNode = new PriorityNode(p);

        if (head == nullptr ||
            p.priority < head->data.priority) {

            newNode->next = head;
            head = newNode;
        } else {
            PriorityNode* current = head;

            while (current->next != nullptr &&
                   current->next->data.priority <= p.priority) {
                current = current->next;
            }

            newNode->next = current->next;
            current->next = newNode;
        }

        cout << "Inserted into Priority Queue: "
             << p.name << endl;
    }

    // Display priority queue
    void display() {
        if (head == nullptr) {
            cout << "Priority Queue is empty!\n";
            return;
        }

        PriorityNode* current = head;

        while (current != nullptr) {
            displayPassenger(current->data);
            current = current->next;
        }
    }

    // Serve highest priority passenger
    void serve() {
        if (head == nullptr) {
            cout << "Priority Queue is empty!\n";
            return;
        }

        PriorityNode* temp = head;

        cout << "Serving Passenger: "
             << temp->data.name
             << " | Priority: "
             << temp->data.priority << endl;

        head = head->next;
        delete temp;
    }

    bool isEmpty() {
        return head == nullptr;
    }

    // Destructor
    ~PriorityQueue() {
        while (head != nullptr) {
            PriorityNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ==========================================
// PART 3: DEQUE USING DOUBLY LINKED LIST
// ==========================================

struct DequeNode {
    Passenger data;
    DequeNode* next;
    DequeNode* prev;

    DequeNode(Passenger p) {
        data = p;
        next = nullptr;
        prev = nullptr;
    }
};

class PassengerDeque {
private:
    DequeNode* frontNode;
    DequeNode* rearNode;
    int count;

public:
    PassengerDeque() {
        frontNode = nullptr;
        rearNode = nullptr;
        count = 0;
    }

    // Insert at front
    void insertFront(Passenger p) {
        DequeNode* newNode = new DequeNode(p);

        if (frontNode == nullptr) {
            frontNode = rearNode = newNode;
        } else {
            newNode->next = frontNode;
            frontNode->prev = newNode;
            frontNode = newNode;
        }

        count++;
        cout << p.name << " inserted at front.\n";
    }

    // Insert at rear
    void insertRear(Passenger p) {
        DequeNode* newNode = new DequeNode(p);

        if (rearNode == nullptr) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            newNode->prev = rearNode;
            rearNode = newNode;
        }

        count++;
        cout << p.name << " inserted at rear.\n";
    }

    // Delete from front
    void deleteFront() {
        if (frontNode == nullptr) {
            cout << "Deque is empty!\n";
            return;
        }

        DequeNode* temp = frontNode;

        cout << "Deleted from front: "
             << temp->data.name << endl;

        frontNode = frontNode->next;

        if (frontNode == nullptr) {
            rearNode = nullptr;
        } else {
            frontNode->prev = nullptr;
        }

        delete temp;
        count--;
    }

    // Delete from rear
    void deleteRear() {
        if (rearNode == nullptr) {
            cout << "Deque is empty!\n";
            return;
        }

        DequeNode* temp = rearNode;

        cout << "Deleted from rear: "
             << temp->data.name << endl;

        rearNode = rearNode->prev;

        if (rearNode == nullptr) {
            frontNode = nullptr;
        } else {
            rearNode->next = nullptr;
        }

        delete temp;
        count--;
    }

    // Display deque
    void display() {
        if (frontNode == nullptr) {
            cout << "Deque is empty!\n";
            return;
        }

        DequeNode* current = frontNode;

        while (current != nullptr) {
            displayPassenger(current->data);
            current = current->next;
        }
    }

    bool isEmpty() {
        return frontNode == nullptr;
    }

    int size() {
        return count;
    }

    // Destructor
    ~PassengerDeque() {
        while (frontNode != nullptr) {
            DequeNode* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }

        rearNode = nullptr;
    }
};

// ==========================================
// PART 4: LINEAR SEARCH
// AND BINARY SEARCH
// ==========================================

// Linear Search
int linearSearch(Passenger arr[], int n,
                 int target, int& comparisons) {

    comparisons = 0;

    for (int i = 0; i < n; i++) {
        comparisons++;

        if (arr[i].id == target) {
            return i;
        }
    }

    return -1;
}

// Manual Bubble Sort
void bubbleSort(Passenger arr[], int n) {

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (arr[j].id > arr[j + 1].id) {
                Passenger temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Binary Search
int binarySearch(Passenger arr[], int n,
                 int target, int& comparisons) {

    int low = 0;
    int high = n - 1;

    comparisons = 0;

    while (low <= high) {

        int mid = low + (high - low) / 2;

        cout << "Low: " << low
             << " | Mid: " << mid
             << " | High: " << high << endl;

        comparisons++;

        if (arr[mid].id == target) {
            return mid;
        }

        if (arr[mid].id < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    // System date and time
    time_t now = time(0);

    cout << "========================================\n";
    cout << "       DATA STRUCTURES ASSIGNMENT 3\n";
    cout << "        AIRPORT CHECK-IN COUNTER\n";
    cout << "========================================\n";

    cout << "Student: Alyan Qadeer\n";
    cout << "Roll Number: F24-0965\n";
    cout << "Current Date and Time: " << ctime(&now);

    cout << "\nPersonalized Parameters:\n";
    cout << "RR = " << RR << endl;
    cout << "T = " << T << endl;
    cout << "U = " << U << endl;
    cout << "N = 8 + (65 mod 5) = " << N << endl;

    // Generate passenger records
    Passenger passengers[N];

    string names[N] = {
        "Alyan Qadeer",
        "Ahmed",
        "Sara",
        "Ayesha",
        "Usman",
        "Hassan",
        "Fatima",
        "Bilal"
    };

    cout << "\nGenerated Passenger Records:\n";

    for (int i = 0; i < N; i++) {

        int k = i + 1;

        passengers[i].id = RR * 100 + k;
        passengers[i].name = names[i];

        passengers[i].flight = "PK30" + to_string(k);

        passengers[i].priority =
            ((k * (U + 2) + T) % 3) + 1;

        displayPassenger(passengers[i]);
    }

    // ======================================
    // PART 1: QUEUE USING LINKED LIST
    // ======================================

    cout << "\n\n========================================\n";
    cout << "PART 1: QUEUE USING LINKED LIST\n";
    cout << "========================================\n";

    PassengerQueue q;

    cout << "\nInserting all passengers:\n";

    for (int i = 0; i < N; i++) {
        q.enqueue(passengers[i]);
    }

    cout << "\nComplete Queue:\n";
    q.display();

    cout << "\nRemoving First Three Passengers:\n";

    for (int i = 0; i < 3; i++) {

        q.dequeue();

        cout << "\nUpdated Queue Information:\n";
        q.front();
        q.rear();
        cout << "Current Size: " << q.size() << endl;
    }

    cout << "\nRemaining Queue:\n";
    q.display();

    cout << "\nRemoving Remaining Passengers:\n";

    while (!q.isEmpty()) {
        q.dequeue();
    }

    cout << "\nTesting Empty Queue:\n";
    q.dequeue();

    // ======================================
    // PART 2: PRIORITY QUEUE
    // ======================================

    cout << "\n\n========================================\n";
    cout << "PART 2: PRIORITY QUEUE\n";
    cout << "========================================\n";

    PriorityQueue pq;

    cout << "\nInserting Passengers Individually:\n";

    for (int i = 0; i < N; i++) {

        pq.insert(passengers[i]);

        cout << "\nPriority Queue After Insertion:\n";
        pq.display();
    }

    cout << "\nServing All Passengers:\n";

    while (!pq.isEmpty()) {
        pq.serve();
    }

    // ======================================
    // PART 3: DEQUE
    // ======================================

    cout << "\n\n========================================\n";
    cout << "PART 3: DEQUE USING DOUBLY LINKED LIST\n";
    cout << "========================================\n";

    PassengerDeque dq;

    // Insert all original records at rear
    cout << "\nInserting Original Passengers at Rear:\n";

    for (int i = 0; i < N; i++) {
        dq.insertRear(passengers[i]);

        cout << "\nDeque After Insertion:\n";
        dq.display();
    }

    // Generate VIP passenger
    Passenger vip;

    vip.id = VIP_ID;
    vip.name = "VIP Passenger";
    vip.flight = "PK399";
    vip.priority = 1;

    // Insert VIP at front
    cout << "\nInserting VIP Passenger at Front:\n";

    dq.insertFront(vip);
    dq.display();

    // Remove most recently arrived original record
    cout << "\nRemoving Most Recently Arrived Original Passenger:\n";

    dq.deleteRear();
    dq.display();

    // Demonstrate insertion at both ends
    cout << "\nDemonstrating Insertion at Both Ends:\n";

    dq.insertFront(passengers[0]);
    dq.display();

    dq.insertRear(passengers[1]);
    dq.display();

    // Demonstrate deletion at both ends
    cout << "\nDemonstrating Deletion at Both Ends:\n";

    dq.deleteFront();
    dq.display();

    dq.deleteRear();
    dq.display();

    cout << "\nDeque Size: " << dq.size() << endl;

    // ======================================
    // PART 4A: LINEAR SEARCH
    // ======================================

    cout << "\n\n========================================\n";
    cout << "PART 4A: LINEAR SEARCH\n";
    cout << "========================================\n";

    Passenger searchArray[N];

    for (int i = 0; i < N; i++) {
        searchArray[i] = passengers[i];
    }

    int comparisons = 0;

    cout << "\nSearching Existing ID: "
         << EXISTING_ID << endl;

    int result = linearSearch(
        searchArray, N, EXISTING_ID, comparisons
    );

    if (result != -1) {
        cout << "Record Found:\n";
        displayPassenger(searchArray[result]);
    } else {
        cout << "Record Not Found!\n";
    }

    cout << "Comparisons: " << comparisons << endl;

    cout << "\nSearching Missing ID: "
         << MISSING_ID << endl;

    result = linearSearch(
        searchArray, N, MISSING_ID, comparisons
    );

    if (result != -1) {
        cout << "Record Found:\n";
        displayPassenger(searchArray[result]);
    } else {
        cout << "Record Not Found!\n";
    }

    cout << "Comparisons: " << comparisons << endl;

    // ======================================
    // PART 4B: BINARY SEARCH
    // ======================================

    cout << "\n\n========================================\n";
    cout << "PART 4B: BINARY SEARCH\n";
    cout << "========================================\n";

    // Sort array manually
    bubbleSort(searchArray, N);

    cout << "\nSorted Passenger Records:\n";

    for (int i = 0; i < N; i++) {
        displayPassenger(searchArray[i]);
    }

    cout << "\nSearching Existing ID: "
         << EXISTING_ID << endl;

    result = binarySearch(
        searchArray, N, EXISTING_ID, comparisons
    );

    if (result != -1) {
        cout << "Record Found:\n";
        displayPassenger(searchArray[result]);
    } else {
        cout << "Record Not Found!\n";
    }

    cout << "Comparisons: " << comparisons << endl;

    cout << "\nSearching Missing ID: "
         << MISSING_ID << endl;

    result = binarySearch(
        searchArray, N, MISSING_ID, comparisons
    );

    if (result != -1) {
        cout << "Record Found:\n";
        displayPassenger(searchArray[result]);
    } else {
        cout << "Record Not Found!\n";
    }

    cout << "Comparisons: " << comparisons << endl;

    // ======================================
    // PROGRAM END
    // ======================================

    cout << "\n\n========================================\n";
    cout << "       ASSIGNMENT 3 COMPLETED\n";
    cout << "========================================\n";

    return 0;
}
