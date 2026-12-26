#ifndef BANK_H
#define BANK_H

#include "DataStructures.h"   // also brings in <vector>

// Terminal color codes
#define RESET  "\033[0m"
#define RED    "\033[91m"
#define GREEN  "\033[92m"
#define YELLOW "\033[93m"
#define CYAN   "\033[96m"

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

#endif
