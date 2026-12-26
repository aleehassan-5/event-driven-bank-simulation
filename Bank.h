#ifndef BANK_H
#define BANK_H

#include <iomanip>
#include <iostream>
#include <vector>
#include "DataStructures.h"   // also brings in <vector>

// Terminal color codes
#define RESET  "\033[0m"
#define RED    "\033[91m"
#define GREEN  "\033[92m"
#define YELLOW "\033[93m"
#define CYAN   "\033[96m"
#define BLUE   "\033[94m"
#define MAGENTA "\033[95m"

// Base class (abstraction): anything in the bank that has an id and can be shown.
class Person {
protected:
    int id;

public:
    Person(int id = 0) : id(id) {}
    virtual ~Person() {}
    int getId() const { return id; }
    virtual void display() const = 0;   // each child shows itself its own way
};

class Customer : public Person {
    int arrival, service, start;

public:
    Customer(int id, int arrival, int service)
        : Person(id), arrival(arrival), service(service), start(0) {}
    int getArrival() const { return arrival; }
    int getService() const { return service; }
    int getWait() const { return start - arrival; }
    int getLeaveTime() const { return start + service; }
    void setStart(int time) { start = time; }
    void display() const override;
};

class Teller : public Person {
    Queue line;
    int current = -1;   // -1 means the teller is free
    int busyTime = 0;
    int served = 0;
    int longestLine = 0;
    int closing = 1;

public:
    void setId(int value) { id = value; }
    void setClosing(int time) { closing = time; }
    bool isFree() const { return current == -1; }
    bool hasWaiting() const { return !line.isEmpty(); }
    int load() const { return line.size() + (isFree() ? 0 : 1); }
    int nextCustomer() { return line.dequeue(); }
    void join(int customer);
    void serve(int customer, int duration);
    void finish();
    void display() const override;
};

// Input data for one customer.
struct Request {
    int arrival;
    int service;
};

class Bank {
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
    void printReport();
    void printCustomers() const;
    double averageWait() const;
};

// ---------- Function definitions ----------

using namespace std;

void Customer::display() const {
    cout << setw(8) << id << setw(9) << arrival << setw(9) << service
         << setw(7) << start << setw(6) << getWait() << setw(7) << getLeaveTime() << '\n';
}

void Teller::join(int customer) {
    line.enqueue(customer);
    if (line.size() > longestLine) longestLine = line.size();
}

void Teller::serve(int customer, int duration) {
    current = customer;
    busyTime += duration;
}

void Teller::finish() {
    served++;
    current = -1;
}

void Teller::display() const {
    cout << setw(6) << id << setw(8) << served << setw(11) << busyTime
         << setw(12) << fixed << setprecision(2) << 100.0 * busyTime / closing << '%'
         << setw(14) << longestLine << '\n';
}

Bank::Bank(int tellerCount, bool log) : tellers(tellerCount), showLog(log) {
    for (int i = 0; i < tellerCount; i++) tellers[i].setId(i + 1);
}

void Bank::addCustomer(int arrival, int service) {
    int id = static_cast<int>(customers.size());
    customers.push_back(Customer(id + 1, arrival, service));
    events.push({arrival, ARRIVAL, id, -1});
}

// A busy teller counts as one extra person in that line.
int Bank::shortestLine() const {
    int best = 0, bestLoad = -1;
    for (int i = 0; i < static_cast<int>(tellers.size()); i++) {
        int load = tellers[i].load();
        if (bestLoad == -1 || load < bestLoad) {
            best = i;
            bestLoad = load;
        }
    }
    return best;
}

void Bank::startService(int t, int c, int time) {
    tellers[t].serve(c, customers[c].getService());
    customers[c].setStart(time);
    events.push({time + customers[c].getService(), DEPARTURE, c, t});
    if (showLog)
        cout << GREEN << "[t=" << time << "] Teller " << t + 1 << " starts customer " << c + 1 << RESET << '\n';
}

void Bank::handleArrival(const Event& e) {
    int t = shortestLine();
    if (showLog)
        cout << YELLOW << "[t=" << e.time << "] Customer " << e.customer + 1
             << " arrives, goes to teller " << t + 1 << RESET << '\n';
    if (tellers[t].isFree()) startService(t, e.customer, e.time);
    else tellers[t].join(e.customer);
}

void Bank::handleDeparture(const Event& e) {
    Teller& teller = tellers[e.teller];
    teller.finish();
    if (showLog)
        cout << RED << "[t=" << e.time << "] Customer " << e.customer + 1 << " leaves" << RESET << '\n';
    if (teller.hasWaiting())
        startService(e.teller, teller.nextCustomer(), e.time);
}

void Bank::run() {
    while (!events.isEmpty()) {
        Event e = events.pop();
        if (e.type == ARRIVAL) handleArrival(e);
        else handleDeparture(e);
    }
}

void Bank::printReport() {
    if (customers.empty()) {
        cout << "No customers.\n";
        return;
    }
    long long totalWait = 0, totalService = 0;
    int maxWait = 0, waited = 0, closing = 0;
    for (const Customer& c : customers) {
        int wait = c.getWait();
        totalWait += wait;
        totalService += c.getService();
        if (wait > 0) waited++;
        if (wait > maxWait) maxWait = wait;
        if (c.getLeaveTime() > closing) closing = c.getLeaveTime();
    }
    double n = static_cast<double>(customers.size());

    cout << fixed << setprecision(2)
         << CYAN << "\n===== Simulation Report =====\n" << RESET
         << "Customers served      : " << GREEN << customers.size() << '\n' << RESET
         << "Last customer left at : " << GREEN << closing << " min\n" << RESET
         << "Average waiting time  : " << GREEN << totalWait / n << " min\n" << RESET
         << "Maximum waiting time  : " << GREEN << maxWait << " min\n" << RESET
         << "Customers who waited  : " << GREEN << waited << '\n' << RESET
         << "Average service time  : " << GREEN << totalService / n << " min\n\n" << RESET
         << CYAN << "Teller  Served  Busy(min)  Utilization  Longest line\n" << RESET;
    for (Teller& t : tellers) {
        t.setClosing(closing);
        const Person& person = t;   // polymorphism: calls Teller::display
        person.display();
    }
}

void Bank::printCustomers() const {
    cout << CYAN << "\nCustomer  Arrival  Service  Start  Wait  Leave\n" << RESET;
    for (const Customer& c : customers) {
        const Person& person = c;   // polymorphism: calls Customer::display
        person.display();
    }
}

double Bank::averageWait() const {
    long long total = 0;
    for (const Customer& c : customers) total += c.getWait();
    return customers.empty() ? 0 : static_cast<double>(total) / customers.size();
}

#endif
