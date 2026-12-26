#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include "Bank.h"

using namespace std;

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

    if (mode == 1) {
        int maxGap = readInt("Max minutes between arrivals (0-60): ", 0, 60);
        int maxService = readInt("Max service time in minutes (1-60): ", 1, 60);
        srand(static_cast<unsigned>(time(nullptr)));
        int arrival = 0;
        for (int i = 0; i < customerCount; i++) {
            arrival += rand() % (maxGap + 1);
            bank.addCustomer(arrival, 1 + rand() % maxService);
        }
    } else {
        for (int i = 0; i < customerCount; i++) {
            cout << "Customer " << i + 1 << '\n';
            int arrival = readInt("  Arrival time (minute): ", 0, 100000);
            int service = readInt("  Service time (minutes): ", 1, 1000);
            bank.addCustomer(arrival, service);
        }
    }

    bank.run();
    bank.printReport();
    return 0;
}
