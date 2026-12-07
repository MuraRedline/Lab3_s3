#pragma once

#include "stack.h"
#include "queue.h"
#include "dlist.h"
#include "list.h"
#include "tree.h"
#include "array.h"
#include "hashtable.h"

// Узел списка именованных структур
class DataName {
private:
    friend class Snapshot;

    string name;
    char type = '\0';
    Stack stack;
    Queue queue;
    List list;
    DoubleList doubleList;
    Tree tree;
    SimpleArray* array = nullptr;
    HashTable* hash = nullptr;
    DataName* next = nullptr;

    DataName() = default;
    DataName(const DataName&) = delete;
    DataName& operator=(const DataName&) = delete;

    friend DataName* findData(DataName* data, char type, const string& name);
    friend DataName* addData(DataName*& data, char type, const string& name);
    friend void deleteData(DataName*& data);

public:
    Stack& getStack() { return stack; }
    Queue& getQueue() { return queue; }
    List& getList() { return list; }
    DoubleList& getDoubleList() { return doubleList; }
    Tree& getTree() { return tree; }
    SimpleArray& getArray() { return *array; }
    HashTable& getHash() { return *hash; }
};

// Функции работы с именами структур (DataName.cpp)
DataName* findData(DataName* data, char type, const string& name);
DataName* addData(DataName*& data, char type, const string& name);
void deleteData(DataName*& data);
