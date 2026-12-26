// Event-Driven Bank Simulation
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

// ---------- Waiting line (linked list queue) ----------
// Simple FIFO queue using a linked list. Stores customer ids.
class Queue {
    struct Node {
        int data;
        Node* next;
    };
    Node* head;
    Node* tail;
    int count;

public:
    Queue() : head(nullptr), tail(nullptr), count(0) {}
    ~Queue() { while (!isEmpty()) dequeue(); }
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }

    void enqueue(int value) {
        Node* node = new Node{value, nullptr};
        if (tail) tail->next = node;
        else head = node;
        tail = node;
        count++;
    }

    // Call only when the queue is not empty.
    int dequeue() {
        Node* node = head;
        int value = node->data;
        head = node->next;
        if (!head) tail = nullptr;
        delete node;
        count--;
        return value;
    }
};

// ---------- Event queue (min-heap) ----------
enum EventType { DEPARTURE = 0, ARRIVAL = 1 };

struct Event {
    int time;
    EventType type;
    int customer;
    int teller;   // used only for departures
};

// Priority queue of events, implemented as a binary min-heap.
// Earlier time comes first. At the same time, departures come before
// arrivals so that a teller is freed before the next customer chooses.
class EventQueue {
    std::vector<Event> heap;

    static bool before(const Event& a, const Event& b) {
        if (a.time != b.time) return a.time < b.time;
        if (a.type != b.type) return a.type < b.type;
        return a.customer < b.customer;
    }

    void swapAt(int i, int j) {
        Event temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

public:
    bool isEmpty() const { return heap.empty(); }

    void push(const Event& e) {
        heap.push_back(e);
        int i = static_cast<int>(heap.size()) - 1;
        while (i > 0 && before(heap[i], heap[(i - 1) / 2])) {
            swapAt(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    // Call only when the queue is not empty.
    Event pop() {
        Event top = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        int n = static_cast<int>(heap.size());
        int i = 0;
        while (true) {
            int left = 2 * i + 1, right = 2 * i + 2, best = i;
            if (left < n && before(heap[left], heap[best])) best = left;
            if (right < n && before(heap[right], heap[best])) best = right;
            if (best == i) break;
            swapAt(i, best);
            i = best;
        }
        return top;
    }
};

// ---------- Bank ----------
struct Customer {
    int arrival;
    int service;
    int start;
};

class Bank {
    struct Teller {
        Queue line;
        int current = -1;   // -1 means the teller is free
        int busyTime = 0;
        int served = 0;
        int longestLine = 0;
    };

    std::vector<Teller> tellers;
    std::vector<Customer> customers;
    EventQueue events;
    bool showLog;

    int shortestLine() const;
    void startService(int teller, int customer, int time);
    void handleArrival(const Event& e);
    void handleDeparture(const Event& e);

public:
    Bank(int tellerCount, bool log);
    void addCustomer(int arrival, int service);
    void run();
    void printReport() const;
    void printCustomers() const;
    double averageWait() const;
};

Bank::Bank(int tellerCount, bool log) : tellers(tellerCount), showLog(log) {}

void Bank::addCustomer(int arrival, int service) {
    int id = static_cast<int>(customers.size());
    customers.push_back({arrival, service, 0});
    events.push({arrival, ARRIVAL, id, -1});
}

// A busy teller counts as one extra person in that line.
int Bank::shortestLine() const {
    int best = 0, bestLoad = -1;
    for (int i = 0; i < static_cast<int>(tellers.size()); i++) {
        int load = tellers[i].line.size() + (tellers[i].current != -1 ? 1 : 0);
        if (bestLoad == -1 || load < bestLoad) {
            best = i;
            bestLoad = load;
        }
    }
    return best;
}

void Bank::startService(int t, int c, int time) {
    tellers[t].current = c;
    tellers[t].busyTime += customers[c].service;
    customers[c].start = time;
    events.push({time + customers[c].service, DEPARTURE, c, t});
    if (showLog)
        cout << "[t=" << time << "] Teller " << t + 1 << " starts customer " << c + 1 << '\n';
}

void Bank::handleArrival(const Event& e) {
    int t = shortestLine();
    if (showLog)
        cout << "[t=" << e.time << "] Customer " << e.customer + 1
             << " arrives, goes to teller " << t + 1 << '\n';
    if (tellers[t].current == -1) {
        startService(t, e.customer, e.time);
    } else {
        tellers[t].line.enqueue(e.customer);
        if (tellers[t].line.size() > tellers[t].longestLine)
            tellers[t].longestLine = tellers[t].line.size();
    }
}

void Bank::handleDeparture(const Event& e) {
    Teller& teller = tellers[e.teller];
    teller.served++;
    teller.current = -1;
    if (showLog)
        cout << "[t=" << e.time << "] Customer " << e.customer + 1 << " leaves\n";
    if (!teller.line.isEmpty())
        startService(e.teller, teller.line.dequeue(), e.time);
}

void Bank::run() {
    while (!events.isEmpty()) {
        Event e = events.pop();
        if (e.type == ARRIVAL) handleArrival(e);
        else handleDeparture(e);
    }
}

void Bank::printReport() const {
    if (customers.empty()) {
        cout << "No customers.\n";
        return;
    }
    long long totalWait = 0, totalService = 0;
    int maxWait = 0, waited = 0, closing = 0;
    for (const Customer& c : customers) {
        int wait = c.start - c.arrival;
        totalWait += wait;
        totalService += c.service;
        if (wait > 0) waited++;
        if (wait > maxWait) maxWait = wait;
        if (c.start + c.service > closing) closing = c.start + c.service;
    }
    double n = static_cast<double>(customers.size());

    cout << fixed << setprecision(2)
         << "\n===== Simulation Report =====\n"
         << "Customers served      : " << customers.size() << '\n'
         << "Last customer left at : " << closing << " min\n"
         << "Average waiting time  : " << totalWait / n << " min\n"
         << "Maximum waiting time  : " << maxWait << " min\n"
         << "Customers who waited  : " << waited << '\n'
         << "Average service time  : " << totalService / n << " min\n\n"
         << "Teller  Served  Busy(min)  Utilization  Longest line\n";
    for (size_t i = 0; i < tellers.size(); i++) {
        const Teller& t = tellers[i];
        cout << setw(6) << i + 1 << setw(8) << t.served << setw(11) << t.busyTime
             << setw(12) << 100.0 * t.busyTime / closing << '%'
             << setw(14) << t.longestLine << '\n';
    }
}

void Bank::printCustomers() const {
    cout << "\nCustomer  Arrival  Service  Start  Wait  Leave\n";
    for (size_t i = 0; i < customers.size(); i++) {
        const Customer& c = customers[i];
        cout << setw(8) << i + 1 << setw(9) << c.arrival << setw(9) << c.service
             << setw(7) << c.start << setw(6) << c.start - c.arrival
             << setw(7) << c.start + c.service << '\n';
    }
}

double Bank::averageWait() const {
    long long total = 0;
    for (const Customer& c : customers) total += c.start - c.arrival;
    return customers.empty() ? 0 : static_cast<double>(total) / customers.size();
}

// Runs the same customers with different teller counts.
void compareTellers(const vector<Customer>& list) {
    cout << "\nTellers  Average wait (min)\n";
    for (int t = 1; t <= 10; t++) {
        Bank bank(t, false);
        for (const Customer& c : list) bank.addCustomer(c.arrival, c.service);
        bank.run();
        cout << setw(7) << t << setw(20) << fixed << setprecision(2)
             << bank.averageWait() << '\n';
    }
}

// ---------- Main program ----------
// Keeps asking until the user enters a number in the given range.
int readInt(const char* prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) return value;
        if (cin.eof()) exit(0);
        cout << "Please enter a number from " << low << " to " << high << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    cout << "===== Event-Driven Bank Simulation =====\n"
         << "1. Random customers\n"
         << "2. Enter customers manually\n";
    int mode = readInt("Choice: ", 1, 2);
    int tellerCount = readInt("Number of tellers (1-20): ", 1, 20);
    int customerCount = readInt("Number of customers (1-1000): ", 1, 1000);
    bool log = readInt("Show event log? (1 = yes, 0 = no): ", 0, 1) == 1;

    Bank bank(tellerCount, log);
    vector<Customer> list;

    if (mode == 1) {
        int maxGap = readInt("Max minutes between arrivals (0-60): ", 0, 60);
        int maxService = readInt("Max service time in minutes (1-60): ", 1, 60);
        srand(static_cast<unsigned>(time(nullptr)));
        int arrival = 0;
        for (int i = 0; i < customerCount; i++) {
            arrival += rand() % (maxGap + 1);
            list.push_back({arrival, 1 + rand() % maxService, 0});
        }
    } else {
        for (int i = 0; i < customerCount; i++) {
            cout << "Customer " << i + 1 << '\n';
            int arrival = readInt("  Arrival time (minute): ", 0, 100000);
            int service = readInt("  Service time (minutes): ", 1, 1000);
            list.push_back({arrival, service, 0});
        }
    }

    for (const Customer& c : list) bank.addCustomer(c.arrival, c.service);
    bank.run();
    bank.printReport();

    if (readInt("\nShow customer table? (1 = yes, 0 = no): ", 0, 1) == 1)
        bank.printCustomers();
    if (readInt("Compare 1 to 10 tellers? (1 = yes, 0 = no): ", 0, 1) == 1)
        compareTellers(list);
    return 0;
}

