#pragma once

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// Стек
class Stack {
private:
    friend class Snapshot;

    // Узел стека
    struct StackNode {
        string value;
        StackNode* next;
    };

    StackNode* top = nullptr; // Указатель на вершину стека

public:
    Stack() = default;
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    // Функции для работы со стеком
    void push(const string& value, ofstream& outFile);
    void pop(ofstream& outFile);
    void printStack(ofstream& outFile) const;
};
