#include "Bank.h"
#include <iomanip>
#include <iostream>

using namespace std;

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
        cout << GREEN << "[t=" << time << "] Teller " << t + 1 << " starts customer " << c + 1 << RESET << '\n';
}

void Bank::handleArrival(const Event& e) {
    int t = shortestLine();
    if (showLog)
        cout << YELLOW << "[t=" << e.time << "] Customer " << e.customer + 1
             << " arrives, goes to teller " << t + 1 << RESET << '\n';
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
        cout << RED << "[t=" << e.time << "] Customer " << e.customer + 1 << " leaves" << RESET << '\n';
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
         << CYAN << "\n===== Simulation Report =====\n" << RESET
         << "Customers served      : " << customers.size() << '\n'
         << "Last customer left at : " << closing << " min\n"
         << "Average waiting time  : " << totalWait / n << " min\n"
         << "Maximum waiting time  : " << maxWait << " min\n"
         << "Customers who waited  : " << waited << '\n'
         << "Average service time  : " << totalService / n << " min\n\n"
         << CYAN << "Teller  Served  Busy(min)  Utilization  Longest line\n" << RESET;
    for (size_t i = 0; i < tellers.size(); i++) {
        const Teller& t = tellers[i];
        cout << setw(6) << i + 1 << setw(8) << t.served << setw(11) << t.busyTime
             << setw(12) << 100.0 * t.busyTime / closing << '%'
             << setw(14) << t.longestLine << '\n';
    }
}

void Bank::printCustomers() const {
    cout << CYAN << "\nCustomer  Arrival  Service  Start  Wait  Leave\n" << RESET;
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
