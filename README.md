# Event-Driven Bank Simulation

A C++ console program that simulates a bank with several tellers. Each teller has a separate line.

## Data structures
- **Priority queue (simple list, earliest event is searched):** holds arrival and departure events in time order.
- **Queues (linked list):** one waiting line per teller.

## OOP concepts
- **Encapsulation:** data is private and used through member functions.
- **Abstraction:** `Person` is an abstract class.
- **Inheritance:** `Customer` and `Teller` are derived from `Person`.
- **Polymorphism:** `display()` is virtual and overridden in both.

## How it works
1. All arrivals are placed in the event queue.
2. The earliest event is taken out and processed; time jumps straight to it.
3. An arriving customer joins the teller with the fewest people.
4. When service starts, a departure event is scheduled.
5. When a customer leaves, the next one in that line is served.

## Project files
| File | Contents |
|---|---|
| `main.cpp` | Menu and input |
| `Bank.h` | Classes, simulation logic and reports |
| `DataStructures.h` | Queue and priority queue |

## Build and run
    g++ -std=c++17 -o bank main.cpp
    ./bank

## Statistics reported
Average and maximum waiting time, customers who waited, average service time, and for each teller: customers served, utilization and longest line. It can also show a table of all customers and compare the average wait for 1 to 10 tellers.

## Example (manual mode, 1 teller)
Customers (arrival, service): (0, 5), (1, 3), (2, 2). Waiting times are 0, 4 and 6 minutes, so the average is 3.33.

## Complexity
Adding an event is O(1) and removing the earliest is O(n). Adding or removing from a line is O(1). Choosing a line is O(t) for t tellers.
