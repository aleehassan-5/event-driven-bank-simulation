#ifndef BANK_H
#define BANK_H

#include <vector>
#include "DataStructures.h"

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

#endif
