#ifndef QUEUE_H
#define QUEUE_H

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

#endif
