// Waiting line (linked list queue) and event queue (min-heap).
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

#endif
