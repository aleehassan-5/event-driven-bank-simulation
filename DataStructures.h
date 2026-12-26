// Waiting line (linked list queue) and event queue (priority queue).
#ifndef DATASTRUCTURES_H
#define DATASTRUCTURES_H

#include <vector>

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

enum EventType { DEPARTURE = 0, ARRIVAL = 1 };

struct Event {
    int time;
    EventType type;
    int customer;
    int teller;   // used only for departures
};

// Priority queue of events, kept simple: events are stored in a list and
// pop() searches for the earliest one.
// At the same time, departures come before arrivals.
class EventQueue {
    std::vector<Event> list;

    static bool before(const Event& a, const Event& b) {
        if (a.time != b.time) return a.time < b.time;
        if (a.type != b.type) return a.type < b.type;
        return a.customer < b.customer;
    }

public:
    bool isEmpty() const { return list.empty(); }

    void push(const Event& e) { list.push_back(e); }

    // Call only when the queue is not empty.
    Event pop() {
        int best = 0;
        for (int i = 1; i < static_cast<int>(list.size()); i++) {
            if (before(list[i], list[best])) best = i;
        }
        Event result = list[best];
        list.erase(list.begin() + best);
        return result;
    }
};

#endif
