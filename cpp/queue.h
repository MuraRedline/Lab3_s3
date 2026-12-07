#pragma once

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// Очередь
class Queue {
private:
    friend class Snapshot;

    // Узел очереди
    struct QueueNode {
        string value;
        QueueNode* next;
    };

    QueueNode* front = nullptr; // Указатель на первый элемент
    QueueNode* rear = nullptr;  // Указатель на последний элемент

public:
    Queue() = default;
    ~Queue();
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // Операции для очереди
    void enqueue(const string& value, ofstream& outFile);
    void dequeue(ofstream& outFile);
    void printQueue(ofstream& outFile) const;
};
