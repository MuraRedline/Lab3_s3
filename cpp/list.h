#pragma once

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class List {
private:
    friend class Snapshot;

    // Узел односвязного списка
    struct ListNode {
        string value;
        ListNode* next;
    };

    ListNode* head = nullptr;

public:
    List() = default;
    ~List();
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    // Функции для работы с односвязным списком
    void listInsertHead(const string& value, ofstream& outFile, const string& operation);
    void listInsertTail(const string& value, ofstream& outFile, const string& operation);
    void listInsertBefore(const string& target, const string& value, ofstream& outFile);
    void listInsertAfter(const string& target, const string& value, ofstream& outFile);
    void listDeleteBefore(const string& target, ofstream& outFile);
    void listDeleteAfter(const string& target, ofstream& outFile);
    void listDelete(const string& value, ofstream& outFile);
    void listDeleteHead(ofstream& outFile);
    void listDeleteEnd(ofstream& outFile);
    void listGet(const string& value, ofstream& outFile);
    void listPrint(ofstream& outFile, const string& operation);
};
