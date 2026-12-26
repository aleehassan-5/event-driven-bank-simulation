// Event-Driven Bank Simulation: menu and input.
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include "Bank.h"

using namespace std;

// Runs the same customers with different teller counts.
void compareTellers(const vector<Customer>& list) {
    cout << CYAN << "\nTellers  Average wait (min)\n" << RESET;
    for (int t = 1; t <= 10; t++) {
        Bank bank(t, false);
        for (const Customer& c : list) bank.addCustomer(c.arrival, c.service);
        bank.run();
        cout << setw(7) << t << setw(20) << fixed << setprecision(2)
             << bank.averageWait() << '\n';
    }
}

// Keeps asking until the user enters a number in the given range.
int readInt(const char* prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) return value;
        if (cin.eof()) exit(0);
        cout << RED << "Please enter a number from " << low << " to " << high << "." << RESET << '\n';
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

int main() {
    system("");   // turns on colors in the Windows terminal
    cout << CYAN << "===== Event-Driven Bank Simulation =====\n" << RESET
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
