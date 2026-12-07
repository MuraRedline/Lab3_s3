#pragma once

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class DoubleList {
private:
    friend class Snapshot;

    // Узел двусвязного списка
    struct DoubleListNode {
        string value;
        DoubleListNode* next;
        DoubleListNode* prev;
    };

    DoubleListNode* head = nullptr;
    DoubleListNode* tail = nullptr;

public:
    DoubleList() = default;
    ~DoubleList();
    DoubleList(const DoubleList&) = delete;
    DoubleList& operator=(const DoubleList&) = delete;

    // Функции для работы с двусвязным списком
    void dlistInsertHead(const string& value, ofstream& outFile, const string& operation);
    void dlistInsertTail(const string& value, ofstream& outFile, const string& operation);
    void dlistInsertBefore(const string& target, const string& value, ofstream& outFile);
    void dlistInsertAfter(const string& target, const string& value, ofstream& outFile);
    void dlistDeleteBefore(const string& target, ofstream& outFile);
    void dlistDeleteAfter(const string& target, ofstream& outFile);
    void dlistDeleteHead(ofstream& outFile);
    void dlistDeleteEnd(ofstream& outFile);
    void dlistDelete(const string& value, ofstream& outFile);
    void dlistGet(const string& value, ofstream& outFile);
    void dlistPrint(ofstream& outFile, const string& operation);
};
