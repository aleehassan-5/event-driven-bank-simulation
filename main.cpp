// Event-Driven Bank Simulation: menu and input.
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <vector>
#include "Bank.h"

using namespace std;

// Keeps asking until the user enters a number in the given range.
int readInt(const char* prompt, int low, int high) {
    int value;
    while (true) {
        cout << YELLOW << prompt << RESET;
        if (cin >> value && value >= low && value <= high) return value;
        if (cin.eof()) exit(0);
        cout << RED << "Please enter a number from " << low << " to " << high << "." << RESET << '\n';
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// Waits for the given milliseconds (used for animation).
void pause(int ms) {
    clock_t end = clock() + ms * CLOCKS_PER_SEC / 1000;
    while (clock() < end) {
    }
}

void loading(const char* text) {
    cout << GREEN << "\n" << text << " [" << flush;
    for (int i = 0; i < 20; i++) {
        cout << "#" << flush;
        pause(40);
    }
    cout << "] Done!\n" << RESET;
}

void showTitle() {
    cout << CYAN << "\n  ==========================================================\n" << flush;
    pause(80);
    cout << YELLOW << "               ____      _    _   _ _  __\n" << flush;
    pause(80);
    cout << YELLOW << "              | __ )    / \\  | \\ | | |/ /\n" << flush;
    pause(80);
    cout << YELLOW << "              |  _ \\   / _ \\ |  \\| | ' / \n" << flush;
    pause(80);
    cout << YELLOW << "              | |_) | / ___ \\| |\\  | . \\ \n" << flush;
    pause(80);
    cout << YELLOW << "              |____/ /_/   \\_\\_| \\_|_|\\_\\\n\n" << flush;
    pause(80);
    cout << GREEN << "              EVENT - DRIVEN  BANK  SIMULATION\n" << flush;
    pause(80);
    cout << MAGENTA << "          Priority Queue  |  Teller Queues  |  C++\n" << flush;
    pause(80);
    cout << CYAN << "  ==========================================================\n" << flush;
    pause(80);
    cout << RESET;
}

void showHeading(const char* text) {
    cout << MAGENTA << "\n--- " << text << " ---\n" << RESET;
}

vector<Request> randomCustomers(int count) {
    int maxGap = readInt("Max minutes between arrivals (0-60): ", 0, 60);
    int maxService = readInt("Max service time in minutes (1-60): ", 1, 60);
    vector<Request> list;
    int arrival = 0;
    for (int i = 0; i < count; i++) {
        arrival += rand() % (maxGap + 1);
        list.push_back({arrival, 1 + rand() % maxService});
    }
    return list;
}

vector<Request> manualCustomers(int count) {
    vector<Request> list;
    for (int i = 0; i < count; i++) {
        cout << BLUE << "Customer " << i + 1 << RESET << '\n';
        int arrival = readInt("  Arrival time (minute): ", 0, 100000);
        int service = readInt("  Service time (minutes): ", 1, 1000);
        list.push_back({arrival, service});
    }
    return list;
}

// Runs the same customers with different teller counts.
void compareTellers(const vector<Request>& list) {
    showHeading("Teller Comparison");
    cout << CYAN << "Tellers  Average wait (min)\n" << RESET;
    for (int t = 1; t <= 10; t++) {
        Bank bank(t, false);
        for (const Request& c : list) bank.addCustomer(c.arrival, c.service);
        bank.run();
        cout << setw(7) << t << setw(20) << fixed << setprecision(2)
             << bank.averageWait() << '\n';
    }
}

void runSimulation(int mode) {
    int tellerCount = readInt("Number of tellers (1-20): ", 1, 20);
    int customerCount = readInt("Number of customers (1-1000): ", 1, 1000);
    bool log = readInt("Show event log? (1 = yes, 0 = no): ", 0, 1) == 1;

    vector<Request> list;
    if (mode == 1) list = randomCustomers(customerCount);
    else list = manualCustomers(customerCount);

    loading("Simulating");
    Bank bank(tellerCount, log);
    for (const Request& c : list) bank.addCustomer(c.arrival, c.service);
    if (log) showHeading("Event Log");
    bank.run();
    bank.printReport();

    if (readInt("\nShow customer table? (1 = yes, 0 = no): ", 0, 1) == 1)
        bank.printCustomers();
    if (readInt("Compare 1 to 10 tellers? (1 = yes, 0 = no): ", 0, 1) == 1)
        compareTellers(list);
}

int main() {
    system("");   // turns on colors in the Windows terminal
    srand(static_cast<unsigned>(time(nullptr)));
    showTitle();
    while (true) {
        showHeading("Main Menu");
        cout << GREEN << "1. Random customers\n2. Enter customers manually\n"
             << RED << "3. Exit\n" << RESET;
        int mode = readInt("Choice: ", 1, 3);
        if (mode == 3) break;
        runSimulation(mode);
    }
    cout << GREEN << "Goodbye!\n" << RESET;
    return 0;
}
